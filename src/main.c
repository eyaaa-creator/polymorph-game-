#include "raylib.h"
#include "simulation.h"
#include "entities.h"
#include "ai.h"
#include <stdlib.h>
#include <time.h>

int main(void) {
    srand((unsigned int)time(NULL)); // Initialise l'aléatoire pour la sortie mobile

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Polymorph");
    SetTargetFPS(30); // Réduit la charge CPU/GPU pour éviter de faire chauffer le PC

    // 1. Initialisation (avant la boucle)
    Player player;
    init_player(&player);

    EntityManager items;
    init_items(&items);

    AIManager ai;
    init_ai(&ai);

    SimulationGrid grid;
    InitSimulation(&grid);

    bool game_over = false;
    bool victory = false;

    // 2. Boucle principale du jeu
    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        // Mise à jour de la logique
        if (!game_over && !victory) {
            UpdateSimulation(&grid, dt);

            // Déplacement du joueur avec gestion des collisions contre les murs
            Vector2 old_pos = player.pos;
            update_player(&player, dt);

            float r = player.radius;
            bool hit_wall = IsWall(&grid, player.pos.x - r, player.pos.y) ||
                            IsWall(&grid, player.pos.x + r, player.pos.y) ||
                            IsWall(&grid, player.pos.x, player.pos.y - r) ||
                            IsWall(&grid, player.pos.x, player.pos.y + r);
            if (hit_wall) {
                player.pos = old_pos;
            }

            // Ramassage des artefacts (signature ou déguisement) et émission de chaleur
            update_items(&items, &player, dt);
            if (player.is_mutating) {
                AddHeat(&grid, player.pos.x, player.pos.y, 0.4f * dt);
            }

            // Mise à jour des gardes (patrouilles, cônes radar et suivi de la chaleur)
            update_ai(&ai, &player, grid.heat, dt, &game_over);

            // Vérification de la victoire (case sortie atteinte)
            if (IsExit(&grid, player.pos.x, player.pos.y)) {
                victory = true;
            }

            // Défaite si la barre d'énergie tombe à zéro
            if (player.energy <= 0.0f) {
                game_over = true;
            }
        } else if (IsKeyPressed(KEY_R)) {
            // Réinitialisation complète de la partie avec la touche R
            init_player(&player);
            init_items(&items);
            init_ai(&ai);
            InitSimulation(&grid);
            game_over = false;
            victory = false;
        }

        // 3. Affichage graphique (toujours entre BeginDrawing et EndDrawing)
        BeginDrawing();
        ClearBackground((Color){ 15, 18, 25, 255 });

        DrawSimulation(&grid);
        draw_ai(&ai);
        draw_items(&items);
        draw_player(&player);

        // Barre d'énergie (HUD)
        DrawRectangle(20, 20, 200, 20, DARKGRAY);
        DrawRectangle(20, 20, (int)(200 * (player.energy / player.max_energy)), 20, GREEN);
        DrawRectangleLines(20, 20, 200, 20, WHITE);

        if (game_over) {
            const char *msg = (player.energy <= 0.0f)
                ? "ENERGIE EPUISEE ! GAME OVER"
                : "CAPTURE ! GAME OVER";
            DrawText(msg, SCREEN_WIDTH / 2 - 220, SCREEN_HEIGHT / 2 - 20, 32, RED);
            DrawText("Appuie sur R pour rejouer", SCREEN_WIDTH / 2 - 135, SCREEN_HEIGHT / 2 + 25, 20, WHITE);
        } else if (victory) {
            DrawText("SORTIE ATTEINTE ! VICTOIRE", SCREEN_WIDTH / 2 - 230, SCREEN_HEIGHT / 2 - 20, 32, LIME);
            DrawText("Appuie sur R pour rejouer", SCREEN_WIDTH / 2 - 135, SCREEN_HEIGHT / 2 + 25, 20, WHITE);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}