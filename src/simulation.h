#ifndef SIMULATION_H
#define SIMULATION_H

#include <stdbool.h>

#define GRID_COLS 20
#define GRID_ROWS 15
#define TILE_SIZE 40
#define CELL_SIZE TILE_SIZE

#define SCREEN_WIDTH  800
#define SCREEN_HEIGHT 600
#define ROWS GRID_ROWS
#define COLS GRID_COLS

// Types de cases
#define CELL_EMPTY 0
#define CELL_WALL  1
#define CELL_EXIT  2

// Intervalle de déplacement de la sortie (en secondes)
#define EXIT_MOVE_INTERVAL 20.0f

typedef struct {
    int cells[GRID_ROWS][GRID_COLS];
    float heat[GRID_ROWS][GRID_COLS]; // Valeur entre 0.0 (calme) et 1.0 (alerte max)
    int exit_row;                     // Ligne actuelle de la case sortie
    int exit_col;                     // Colonne actuelle de la case sortie
    float exit_timer;                 // Compte à rebours avant le prochain déplacement
} SimulationGrid;

void InitSimulation(SimulationGrid *grid);
void UpdateSimulation(SimulationGrid *grid, float dt);
void DrawSimulation(const SimulationGrid *grid);

// Fonctions utilitaires pour le joueur et l'IA
void AddHeat(SimulationGrid *grid, float worldX, float worldY, float amount);
bool IsWall(const SimulationGrid *grid, float worldX, float worldY);
bool IsExit(const SimulationGrid *grid, float worldX, float worldY);

#endif