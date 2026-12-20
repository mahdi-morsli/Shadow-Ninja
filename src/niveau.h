#ifndef NIVEAU_H
#define NIVEAU_H

#include "BmpLib.h"
#include "jeu.h"
#include <stdbool.h>

/* ===== PLATEFORME ===== */
typedef struct {
    float x, y;
    float largeur, hauteur;
    bool  mortelle;   /* true = precipice */
    bool  active;
} Plateforme;

/* ===== STRUCTURE NIVEAU ===== */
typedef struct {
    Plateforme       plateformes[MAX_PLATEFORMES];
    int              nb_plateformes;
    DonneesImageRGB *background;
    char             nom[32];
    /* Parallaxe */
    float            offset_bg;
} Niveau;

/* ===== FONCTIONS ===== */
void niveau_init(int num_niveau);
void niveau_afficher(void);
void niveau_update(float camera_x);
void niveau_liberer(void);

/* Collision AABB */
bool collision_rect(float x1, float y1, float l1, float h1,
                    float x2, float y2, float l2, float h2);

/* Verifie si le joueur touche une plateforme par le dessus */
bool joueur_sur_plateforme(float jx, float jy, float jl, float jh,
                            Plateforme *p, float vy);

extern Niveau g_niveau;

#endif
