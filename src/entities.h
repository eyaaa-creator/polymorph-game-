#ifndef ENTITIES_H
#define ENTITIES_H

#include "raylib.h"
#include <stdint.h>
#include <stdbool.h>

#define MAX_ITEMS 8

// Formes géométriques de déguisement du joueur
typedef enum {
    SHAPE_CIRCLE = 0,   // Noyau (départ)
    SHAPE_TRIANGLE,     // Prisme (3 côtés)
    SHAPE_DIAMOND,      // Cristal (4 côtés)
    SHAPE_HEXAGON       // Monolithe (6 côtés)
} PlayerShape;

// Deux catégories d'objets sur la carte
typedef enum {
    ITEM_SIGNATURE,     // Change uniquement la signature binaire (XOR)
    ITEM_DISGUISE       // Change uniquement la forme géométrique (déguisement)
} ItemType;

typedef struct {
    Vector2 pos;
    float radius;
    float speed;
    float energy;
    float max_energy;
    uint8_t signature;      // Identité binaire (surveillée par la liste noire)
    PlayerShape shape;      // Apparence géométrique actuelle
    bool is_mutating;
    float mutation_timer;
} Player;

typedef struct {
    Vector2 pos;
    float radius;
    ItemType type;          // ITEM_SIGNATURE ou ITEM_DISGUISE
    uint8_t mask;           // Utilisé si type == ITEM_SIGNATURE
    PlayerShape target_shape; // Utilisé si type == ITEM_DISGUISE
    float energy_bonus;
    bool active;
    float respawn_timer;    // Permet aux artefacts de réapparaître après quelques secondes
} NeutralItem;

typedef struct {
    NeutralItem items[MAX_ITEMS];
    int count;
} EntityManager;

void init_player(Player *player);
void update_player(Player *player, float dt);
void draw_player(const Player *player);

void init_items(EntityManager *em);
void update_items(EntityManager *em, Player *player, float dt);
void draw_items(const EntityManager *em);

#endif