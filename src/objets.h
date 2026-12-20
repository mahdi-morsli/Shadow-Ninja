#ifndef OBJETS_H
#define OBJETS_H

#include "BmpLib.h"
#include "jeu.h"
#include <stdbool.h>

/* ===== TYPE D'OBJET ===== */
typedef enum {
    OBJET_SHURIKEN,   /* piece a collecter */
    OBJET_STAR        /* powerup */
} TypeObjet;

/* ===== STRUCTURE OBJET ===== */
typedef struct {
    float            x, y;
    TypeObjet        type;
    bool             actif;
    DonneesImageRGB *image;
    /* Animation flottante */
    float            offset_y;
    float            phase;
} Objet;

extern Objet g_objets[MAX_OBJETS];
extern int   g_nb_objets;

/* Effet powerup actif */
extern int   g_frames_powerup;  /* frames restantes du powerup */

/* ===== PROJECTILES SHURIKEN ===== */
typedef struct {
    float x, y;
    float vx;
    bool  actif;
    bool  ennemi;     /* false = joueur, true = ennemi */
    int   degats;
} Projectile;

extern Projectile g_projectiles[MAX_PROJECTILES];

void projectiles_reset(void);
void projectile_lancer_joueur(void);
void projectile_lancer_ennemi(float x, float y, bool vers_droite);


/* ===== FONCTIONS ===== */
void objets_init(int num_niveau);
void objets_update(void);
void objets_afficher(void);
void objets_liberer(void);

#endif
