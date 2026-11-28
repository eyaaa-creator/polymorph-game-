#include "entities.h"
#include <math.h>

void init_player(Player *player) {
    player->pos = (Vector2){ 100.0f, 100.0f };
    player->radius = 12.0f;
    player->speed = 180.0f;
    player->max_energy = 100.0f;
    player->energy = 100.0f;
    player->signature = 0x01; // Signature de départ
    player->is_mutating = false;
    player->mutation_timer = 0.0f;
}

void update_player(Player *player, float dt) {
    // 1. Déplacement au clavier (Flèches ou ZQSD / WASD)
    Vector2 dir = { 0.0f, 0.0f };
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) dir.x += 1.0f;
    if (IsKeyDown(KEY_LEFT)  || IsKeyDown(KEY_A) || IsKeyDown(KEY_Q)) dir.x -= 1.0f;
    if (IsKeyDown(KEY_DOWN)  || IsKeyDown(KEY_S)) dir.y += 1.0f;
    if (IsKeyDown(KEY_UP)    || IsKeyDown(KEY_W) || IsKeyDown(KEY_Z)) dir.y -= 1.0f;

    // Normalisation pour ne pas aller plus vite en diagonale
    float len = sqrtf(dir.x * dir.x + dir.y * dir.y);
    if (len > 0.0f) {
        dir.x /= len;
        dir.y /= len;
        player->pos.x += dir.x * player->speed * dt;
        player->pos.y += dir.y * player->speed * dt;

        // Consommation légère d'énergie lors du déplacement
        player->energy -= 2.5f * dt;
    } else {
        // Consommation passive très faible à l'arrêt
        player->energy -= 0.5f * dt;
    }

    // 2. Mutation manuelle avec la touche ESPACE (opérateur bitwise XOR)
    if (IsKeyPressed(KEY_SPACE) && player->energy >= 10.0f) {
        // Alterne entre les masques 0x03 et 0x05 pour changer la signature
        uint8_t xor_mask = (player->signature & 0x01) ? 0x03 : 0x05;
        player->signature ^= xor_mask;
        player->energy -= 10.0f; // Coût énergétique d'une mutation
        player->is_mutating = true;
        player->mutation_timer = 0.35f;
    }

    if (player->is_mutating) {
        player->mutation_timer -= dt;
        if (player->mutation_timer <= 0.0f) {
            player->is_mutating = false;
        }
    }

    if (player->energy < 0.0f) player->energy = 0.0f;
}

void draw_player(const Player *player) {
    // Couleur dynamique selon la signature binaire actuelle
    Color body_color = SKYBLUE;
    if (player->signature == 0x02) body_color = PURPLE;
    else if (player->signature == 0x04) body_color = ORANGE;
    else if (player->signature > 0x04) body_color = GOLD;

    // Halo visuel lors d'une mutation
    if (player->is_mutating) {
        DrawCircleLines((int)player->pos.x, (int)player->pos.y, player->radius + 8.0f, WHITE);
    }

    DrawCircleV(player->pos, player->radius, body_color);
    DrawCircleLines((int)player->pos.x, (int)player->pos.y, player->radius, WHITE);

    // Affichage de la signature actuelle en bas à gauche
    DrawText(TextFormat("Signature : 0x%02X  [ESPACE : Muter]", player->signature), 20, 560, 18, body_color);
}

void init_items(EntityManager *em) {
    em->count = 3;

    em->items[0] = (NeutralItem){ .pos = { 300.0f, 120.0f }, .radius = 8.0f, .mask = 0x02, .energy_bonus = 25.0f, .active = true };
    em->items[1] = (NeutralItem){ .pos = { 620.0f, 280.0f }, .radius = 8.0f, .mask = 0x04, .energy_bonus = 25.0f, .active = true };
    em->items[2] = (NeutralItem){ .pos = { 340.0f, 480.0f }, .radius = 8.0f, .mask = 0x06, .energy_bonus = 30.0f, .active = true };
}

void update_items(EntityManager *em, Player *player) {
    for (int i = 0; i < em->count; i++) {
        NeutralItem *item = &em->items[i];
        if (item->active && CheckCollisionCircles(player->pos, player->radius, item->pos, item->radius)) {
            player->signature ^= item->mask; // Mutation gratuite par objet neutre
            player->energy += item->energy_bonus;
            if (player->energy > player->max_energy) {
                player->energy = player->max_energy;
            }
            item->active = false;
        }
    }
}

void draw_items(const EntityManager *em) {
    for (int i = 0; i < em->count; i++) {
        if (em->items[i].active) {
            DrawCircleV(em->items[i].pos, em->items[i].radius, YELLOW);
            DrawCircleLines((int)em->items[i].pos.x, (int)em->items[i].pos.y, em->items[i].radius + 3.0f, GOLD);
        }
    }
}