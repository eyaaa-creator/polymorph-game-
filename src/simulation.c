#include "simulation.h"
#include "raylib.h"
#include <stdlib.h>

// Déplace la case de sortie vers une case vide valide de la grille
static void RelocateExit(SimulationGrid *grid) {
    // Effacer l'ancienne sortie
    if (grid->exit_row > 0 && grid->exit_col > 0) {
        grid->cells[grid->exit_row][grid->exit_col] = CELL_EMPTY;
    }

    // Choisir une nouvelle case vide éloignée du coin de départ (1..3, 1..3)
    int r, c;
    int attempts = 0;
    do {
        r = 1 + rand() % (GRID_ROWS - 2);
        c = 1 + rand() % (GRID_COLS - 2);
        attempts++;
    } while ((grid->cells[r][c] != CELL_EMPTY || (r < 4 && c < 4)) && attempts < 100);

    grid->exit_row = r;
    grid->exit_col = c;
    grid->cells[r][c] = CELL_EXIT;
    grid->exit_timer = EXIT_MOVE_INTERVAL;
}

void InitSimulation(SimulationGrid *grid) {
    for (int r = 0; r < GRID_ROWS; r++) {
        for (int c = 0; c < GRID_COLS; c++) {
            if (r == 0 || r == GRID_ROWS - 1 || c == 0 || c == GRID_COLS - 1) {
                grid->cells[r][c] = CELL_WALL;
            } else {
                grid->cells[r][c] = CELL_EMPTY;
            }
            grid->heat[r][c] = 0.0f;
        }
    }

    // Murs architecturaux intérieurs
    for (int r = 3; r <= 8; r++) grid->cells[r][5] = CELL_WALL;
    for (int c = 8; c <= 14; c++) grid->cells[5][c] = CELL_WALL;
    for (int r = 8; r <= 12; r++) grid->cells[r][12] = CELL_WALL;

    grid->exit_row = -1;
    grid->exit_col = -1;
    RelocateExit(grid); // Place la première sortie et démarre le timer
}

void UpdateSimulation(SimulationGrid *grid, float dt) {
    // 1. Compte à rebours avant déplacement de la sortie
    grid->exit_timer -= dt;
    if (grid->exit_timer <= 0.0f) {
        RelocateExit(grid);
    }

    // 2. Diffusion et dissipation de la chaleur
    float nextHeat[GRID_ROWS][GRID_COLS] = {0};
    float diffusionRate = 1.5f * dt;
    float decayRate = 0.35f * dt;

    for (int r = 1; r < GRID_ROWS - 1; r++) {
        for (int c = 1; c < GRID_COLS - 1; c++) {
            if (grid->cells[r][c] == CELL_WALL) {
                nextHeat[r][c] = 0.0f;
                continue;
            }

            float neighbors = (grid->heat[r - 1][c] + grid->heat[r + 1][c] +
                               grid->heat[r][c - 1] + grid->heat[r][c + 1]) * 0.25f;

            float val = grid->heat[r][c] + (neighbors - grid->heat[r][c]) * diffusionRate;
            val -= decayRate;

            if (val < 0.0f) val = 0.0f;
            if (val > 1.0f) val = 1.0f;
            nextHeat[r][c] = val;
        }
    }

    for (int r = 1; r < GRID_ROWS - 1; r++) {
        for (int c = 1; c < GRID_COLS - 1; c++) {
            grid->heat[r][c] = nextHeat[r][c];
        }
    }
}

void DrawSimulation(const SimulationGrid *grid) {
    float rot = (float)GetTime() * 50.0f;

    for (int r = 0; r < GRID_ROWS; r++) {
        for (int c = 0; c < GRID_COLS; c++) {
            int x = c * TILE_SIZE;
            int y = r * TILE_SIZE;
            Vector2 center = { x + TILE_SIZE * 0.5f, y + TILE_SIZE * 0.5f };

            if (grid->cells[r][c] == CELL_WALL) {
                // Mur style circuit / architecture néon
                DrawRectangle(x, y, TILE_SIZE, TILE_SIZE, (Color){ 28, 34, 46, 255 });
                DrawRectangleLines(x, y, TILE_SIZE, TILE_SIZE, (Color){ 65, 95, 130, 255 });
                DrawLine(x + 6, y + 6, x + TILE_SIZE - 6, y + TILE_SIZE - 6, (Color){ 45, 60, 80, 255 });
            } else if (grid->cells[r][c] == CELL_EXIT) {
                // Portail de sortie hexagonal rotatif
                DrawRectangle(x, y, TILE_SIZE, TILE_SIZE, Fade(LIME, 0.15f));
                DrawPolyLinesEx(center, 6, TILE_SIZE * 0.44f, rot, 2.5f, LIME);
                DrawPolyLinesEx(center, 6, TILE_SIZE * 0.24f, -rot, 2.0f, WHITE);
            } else {
                DrawRectangle(x, y, TILE_SIZE, TILE_SIZE, (Color){ 16, 20, 28, 255 });
                DrawRectangleLines(x, y, TILE_SIZE, TILE_SIZE, (Color){ 26, 32, 44, 255 });

                if (grid->heat[r][c] > 0.02f) {
                    float radius = grid->heat[r][c] * (TILE_SIZE * 0.45f);
                    DrawPoly(center, 4, radius, 0.0f, Fade(RED, 0.55f));
                }
            }
        }
    }

    // Affichage du compte à rebours de déplacement de la sortie en haut au centre
    Color timer_color = (grid->exit_timer <= 5.0f) ? ORANGE : LIME;
    DrawText(TextFormat("Sortie instable : %.1fs", grid->exit_timer), SCREEN_WIDTH / 2 - 95, 20, 20, timer_color);
}

void AddHeat(SimulationGrid *grid, float worldX, float worldY, float amount) {
    int c = (int)(worldX / TILE_SIZE);
    int r = (int)(worldY / TILE_SIZE);

    if (r >= 0 && r < GRID_ROWS && c >= 0 && c < GRID_COLS && grid->cells[r][c] != CELL_WALL) {
        grid->heat[r][c] += amount;
        if (grid->heat[r][c] > 1.0f) grid->heat[r][c] = 1.0f;
    }
}

bool IsWall(const SimulationGrid *grid, float worldX, float worldY) {
    int c = (int)(worldX / TILE_SIZE);
    int r = (int)(worldY / TILE_SIZE);
    if (r < 0 || r >= GRID_ROWS || c < 0 || c >= GRID_COLS) return true;
    return grid->cells[r][c] == CELL_WALL;
}

bool IsExit(const SimulationGrid *grid, float worldX, float worldY) {
    int c = (int)(worldX / TILE_SIZE);
    int r = (int)(worldY / TILE_SIZE);
    if (r < 0 || r >= GRID_ROWS || c < 0 || c >= GRID_COLS) return false;
    return grid->cells[r][c] == CELL_EXIT;
}