#include "entities.h"
#include <math.h>

void init_player(Player *player) {
    player->pos = (Vector2){ 100.0f, 100.0f };
    player->radius = 13.0f;
    player->speed = 185.0f;
    player->max_energy = 100.0f;
    player->energy = 100.0f;
    player->signature = 0x01;
    player->shape = SHAPE_CIRCLE;
    player->is_mutating = false;
    player->mutation_timer = 0.0f;
}

void update_player(Player *player, float dt) {
    Vector2 dir = { 0.0f, 0.0f };
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) dir.x += 1.0f;
    if (IsKeyDown(KEY_LEFT)  || IsKeyDown(KEY_A) || IsKeyDown(KEY_Q)) dir.x -= 1.0f;
    if (IsKeyDown(KEY_DOWN)  || IsKeyDown(KEY_S)) dir.y += 1.0f;
    if (IsKeyDown(KEY_UP)    || IsKeyDown(KEY_W) || IsKeyDown(KEY_Z)) dir.y -= 1.0f;

    float len = sqrtf(dir.x * dir.x + dir.y * dir.y);
    if (len > 0.0f) {
        dir.x /= len;
        dir.y /= len;
        player->pos.x += dir.x * player->speed * dt;
        player->pos.y += dir.y * player->speed * dt;
        player->energy -= 2.0f * dt;
    } else {
        player->energy -= 0.4f * dt;
    }

    // Touche ESPACE : mutation d'urgence de la signature uniquement
    if (IsKeyPressed(KEY_SPACE) && player->energy >= 12.0f) {
        uint8_t xor_mask = (player->signature & 0x01) ? 0x03 : 0x05;
        player->signature ^= xor_mask;
        player->energy -= 12.0f;
        player->is_mutating = true;
        player->mutation_timer = 0.35f;
    }

    if (player->is_mutating) {
        player->mutation_timer -= dt;
        if (player->mutation_timer <= 0.0f) player->is_mutating = false;
    }

    if (player->energy < 0.0f) player->energy = 0.0f;
}

void draw_player(const Player *player) {
    int sides = 24;
    float rotation = 0.0f;
    const char *shape_label = "Noyau";
    Color shape_color = SKYBLUE;

    switch (player->shape) {
        case SHAPE_TRIANGLE:
            sides = 3;
            rotation = -90.0f;
            shape_label = "Prisme (Triangle)";
            shape_color = (Color){ 0, 230, 180, 255 };
            break;
        case SHAPE_DIAMOND:
            sides = 4;
            rotation = 0.0f;
            shape_label = "Cristal (Losange)";
            shape_color = (Color){ 255, 170, 40, 255 };
            break;
        case SHAPE_HEXAGON:
            sides = 6;
            rotation = 0.0f;
            shape_label = "Monolithe (Hexagone)";
            shape_color = (Color){ 195, 100, 255, 255 };
            break;
        default:
            break;
    }

    if (player->is_mutating) {
        float pulse = player->radius + (0.35f - player->mutation_timer) * 45.0f;
        DrawPolyLinesEx(player->pos, sides, pulse, rotation, 2.0f, WHITE);
    }

    DrawPoly(player->pos, sides, player->radius + 2.0f, rotation, Fade(shape_color, 0.35f));
    DrawPolyLinesEx(player->pos, sides, player->radius + 2.0f, rotation, 2.5f, shape_color);
    DrawPoly(player->pos, sides, 4.0f, rotation, WHITE);

    DrawText(TextFormat("Deguisement : %s  |  Signature : 0x%02X", shape_label, player->signature),
             20, 565, 18, shape_color);
}

void init_items(EntityManager *em) {
    em->count = 6;

    // 3 Artefacts de SIGNATURE (Losanges) -> changent la signature binaire
    em->items[0] = (NeutralItem){ .pos = { 160, 260 }, .radius = 10, .type = ITEM_SIGNATURE, .mask = 0x02, .energy_bonus = 15, .active = true };
    em->items[1] = (NeutralItem){ .pos = { 460, 140 }, .radius = 10, .type = ITEM_SIGNATURE, .mask = 0x04, .energy_bonus = 15, .active = true };
    em->items[2] = (NeutralItem){ .pos = { 660, 420 }, .radius = 10, .type = ITEM_SIGNATURE, .mask = 0x06, .energy_bonus = 15, .active = true };

    // 3 Artefacts de DEGUISEMENT (Formes géométriques) -> changent l'apparence du joueur
    em->items[3] = (NeutralItem){ .pos = { 300, 120 }, .radius = 11, .type = ITEM_DISGUISE, .target_shape = SHAPE_TRIANGLE, .energy_bonus = 20, .active = true };
    em->items[4] = (NeutralItem){ .pos = { 620, 260 }, .radius = 11, .type = ITEM_DISGUISE, .target_shape = SHAPE_DIAMOND,  .energy_bonus = 20, .active = true };
    em->items[5] = (NeutralItem){ .pos = { 340, 480 }, .radius = 11, .type = ITEM_DISGUISE, .target_shape = SHAPE_HEXAGON,  .energy_bonus = 20, .active = true };
}

void update_items(EntityManager *em, Player *player, float dt) {
    for (int i = 0; i < em->count; i++) {
        NeutralItem *item = &em->items[i];

        if (!item->active) {
            item->respawn_timer -= dt;
            if (item->respawn_timer <= 0.0f) item->active = true;
            continue;
        }

        if (CheckCollisionCircles(player->pos, player->radius, item->pos, item->radius)) {
            if (item->type == ITEM_SIGNATURE) {
                player->signature ^= item->mask; // Change uniquement la signature
                player->is_mutating = true;
                player->mutation_timer = 0.35f;
            } else {
                player->shape = item->target_shape; // Change uniquement le déguisement
            }

            player->energy += item->energy_bonus;
            if (player->energy > player->max_energy) player->energy = player->max_energy;

            item->active = false;
            item->respawn_timer = 10.0f; // Réapparaît après 10 secondes
        }
    }
}

void draw_items(const EntityManager *em) {
    float anim_angle = (float)GetTime() * 60.0f;

    for (int i = 0; i < em->count; i++) {
        const NeutralItem *item = &em->items[i];
        if (!item->active) continue;

        if (item->type == ITEM_SIGNATURE) {
            // Artefact de Signature : double losange lumineux
            DrawPolyLinesEx(item->pos, 4, item->radius + 3.0f, anim_angle, 2.0f, GOLD);
            DrawPoly(item->pos, 4, item->radius - 2.0f, -anim_angle, Fade(YELLOW, 0.6f));
        } else {
            // Artefact de Déguisement : affiche directement la forme géométrique à copier
            int sides = (item->target_shape == SHAPE_TRIANGLE) ? 3 :
                        (item->target_shape == SHAPE_DIAMOND)  ? 4 : 6;
            Color c = (item->target_shape == SHAPE_TRIANGLE) ? (Color){ 0, 230, 180, 255 } :
                      (item->target_shape == SHAPE_DIAMOND)  ? (Color){ 255, 170, 40, 255 } :
                                                               (Color){ 195, 100, 255, 255 };

            DrawPoly(item->pos, sides, item->radius, 0.0f, Fade(c, 0.35f));
            DrawPolyLinesEx(item->pos, sides, item->radius, 0.0f, 2.0f, c);
        }
    }
}