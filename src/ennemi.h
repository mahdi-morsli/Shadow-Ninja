#ifndef ENNEMI_H
#define ENNEMI_H

#include "animation.h"
#include "jeu.h"
#include <stdbool.h>

/* ===== TYPE D'ENNEMI ===== */
typedef enum {
    TYPE_ENNEMI1,   /* Yellow Ninja - rapide */
    TYPE_ENNEMI2    /* Dark Ninja - fort */
} TypeEnnemi;

/* ===== ETAT ENNEMI ===== */
typedef enum {
    ENNEMI_IDLE,
    ENNEMI_PATROUILLE,
    ENNEMI_POURSUITE,
    ENNEMI_ATTAQUE,
    ENNEMI_HIT,
    ENNEMI_MORT
} EtatEnnemi;

/* ===== STRUCTURE ENNEMI ===== */
typedef struct {
    float      x, y;
    float      vx, vy;
    bool       regarde_droite;
    bool       au_sol;

    int        vie;
    int        vie_max;
    bool       vivant;
    TypeEnnemi type;
    EtatEnnemi etat;

    /* Patrouille */
    float      x_patrol_min;
    float      x_patrol_max;

    /* IA */
    int        timer_attaque;   /* cooldown attaque */
    int        frames_hit;      /* frames de stun */
    int        frames_mort;     /* reste visible 0.5 s apres mort */
    int        timer_projectile;/* cooldown shuriken ennemi rouge */

    /* Animations ennemi1 */
    Animation *anim_idle;
    Animation *anim_marche;
    Animation *anim_attaque;
    Animation *anim_mort;
    Animation *anim_hit;
    Animation *anim_courante;
} Ennemi;

/* ===== TABLEAU D'ENNEMIS ===== */
extern Ennemi g_ennemis[MAX_ENNEMIS];
extern int    g_nb_ennemis;

/* ===== FONCTIONS ===== */
void ennemis_init(int num_niveau);
void ennemis_update(void);
void ennemis_afficher(void);
void ennemis_liberer(void);
void ennemi_prendre_degats(Ennemi *e, int degats);

#endif
