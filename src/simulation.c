#include "simulation.h"
#include "raylib.h"

void InitSimulation(SimulationGrid *grid) {
    for (int r = 0; r < GRID_ROWS; r++) {
        for (int c = 0; c < GRID_COLS; c++) {
            // Murs sur les bordures de la carte
            if (r == 0 || r == GRID_ROWS - 1 || c == 0 || c == GRID_COLS - 1) {
                grid->cells[r][c] = CELL_WALL;
            } else {
                grid->cells[r][c] = CELL_EMPTY;
            }
            grid->heat[r][c] = 0.0f;
        }
    }

    // Quelques murs intérieurs pour créer des couloirs
    for (int r = 3; r <= 8; r++) grid->cells[r][5] = CELL_WALL;
    for (int c = 8; c <= 14; c++) grid->cells[5][c] = CELL_WALL;
    for (int r = 8; r <= 12; r++) grid->cells[r][12] = CELL_WALL;

    // Case de sortie en bas à droite
    grid->cells[GRID_ROWS - 2][GRID_COLS - 2] = CELL_EXIT;
}

void UpdateSimulation(SimulationGrid *grid, float dt) {
    float nextHeat[GRID_ROWS][GRID_COLS] = {0};
    float diffusionRate = 1.5f * dt;
    float decayRate = 0.35f * dt; // La chaleur se dissipe progressivement

    for (int r = 1; r < GRID_ROWS - 1; r++) {
        for (int c = 1; c < GRID_COLS - 1; c++) {
            if (grid->cells[r][c] == CELL_WALL) {
                nextHeat[r][c] = 0.0f;
                continue;
            }

            // Moyenne des 4 cases voisines pour la diffusion
            float neighbors = (grid->heat[r - 1][c] + grid->heat[r + 1][c] +
                               grid->heat[r][c - 1] + grid->heat[r][c + 1]) * 0.25f;

            float val = grid->heat[r][c] + (neighbors - grid->heat[r][c]) * diffusionRate;
            val -= decayRate;

            if (val < 0.0f) val = 0.0f;
            if (val > 1.0f) val = 1.0f;
            nextHeat[r][c] = val;
        }
    }

    // Copier le nouvel état dans la grille principale
    for (int r = 1; r < GRID_ROWS - 1; r++) {
        for (int c = 1; c < GRID_COLS - 1; c++) {
            grid->heat[r][c] = nextHeat[r][c];
        }
    }
}

void DrawSimulation(const SimulationGrid *grid) {
    for (int r = 0; r < GRID_ROWS; r++) {
        for (int c = 0; c < GRID_COLS; c++) {
            int x = c * TILE_SIZE;
            int y = r * TILE_SIZE;

            if (grid->cells[r][c] == CELL_WALL) {
                DrawRectangle(x, y, TILE_SIZE, TILE_SIZE, DARKGRAY);
            } else if (grid->cells[r][c] == CELL_EXIT) {
                DrawRectangle(x, y, TILE_SIZE, TILE_SIZE, LIME);
            } else {
                // Sol sombre + léger quadrillage
                DrawRectangle(x, y, TILE_SIZE, TILE_SIZE, (Color){20, 24, 30, 255});
                DrawRectangleLines(x, y, TILE_SIZE, TILE_SIZE, (Color){35, 40, 50, 255});

                // Affichage de la chaleur en rouge transparent si > 0
                if (grid->heat[r][c] > 0.01f) {
                    unsigned char alpha = (unsigned char)(grid->heat[r][c] * 180);
                    DrawRectangle(x, y, TILE_SIZE, TILE_SIZE, (Color){230, 41, 55, alpha});
                }
            }
        }
    }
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