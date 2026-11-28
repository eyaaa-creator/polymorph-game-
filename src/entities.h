#ifndef ENTITIES_H
#define ENTITIES_H

#include "raylib.h"
#include <stdint.h>
#include <stdbool.h>

#define MAX_ITEMS 5

typedef struct {
    Vector2 pos;
    float radius;
    float speed;
    float energy;
    float max_energy;
    uint8_t signature;      // Signature binaire actuelle (ex: 0x01, 0x02, 0x04...)
    bool is_mutating;       // Vrai pendant l'animation de mutation
    float mutation_timer;
} Player;

typedef struct {
    Vector2 pos;
    float radius;
    uint8_t mask;           // Masque XOR appliqué lors du ramassage
    float energy_bonus;     // Énergie restaurée
    bool active;
} NeutralItem;

typedef struct {
    NeutralItem items[MAX_ITEMS];
    int count;
} EntityManager;

void init_player(Player *player);
void update_player(Player *player, float dt);
void draw_player(const Player *player);

// Gestion des objets neutres (capsules d'énergie / masques de mutation)
void init_items(EntityManager *em);
void update_items(EntityManager *em, Player *player);
void draw_items(const EntityManager *em);

#endif