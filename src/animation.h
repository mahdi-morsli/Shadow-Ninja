#ifndef ANIMATION_H
#define ANIMATION_H

#include "BmpLib.h"
#include "GfxLib.h"
#include <stdbool.h>

#define MAX_FRAMES_ANIM 70

/* ===== STRUCTURE ANIMATION ===== */
typedef struct {
    DonneesImageRGB *frames[MAX_FRAMES_ANIM];
    int              nb_frames;
    int              frame_courante;
    int              compteur;       /* compteur de ticks */
    int              vitesse;        /* ticks entre chaque frame */
    bool             boucle;
    bool             terminee;
} Animation;

/* Charger une animation depuis un dossier */
/* dossier = "images/joueur/idle_droite/" */
Animation* animation_charger(const char *dossier, int vitesse, bool boucle);

/* Mettre a jour l'animation (incrementer frame) */
void animation_update(Animation *anim);

/* Afficher la frame courante */
void animation_afficher(Animation *anim, int x, int y);
void animation_afficher_miroir(Animation *anim, int x, int y);
void image_afficher_transparente(DonneesImageRGB *img, int x, int y);

/* Liberer la memoire */
void animation_liberer(Animation **anim);

/* Remettre a zero */
void animation_reset(Animation *anim);

#endif
