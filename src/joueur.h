#ifndef JOUEUR_H
#define JOUEUR_H

#include "animation.h"
#include "jeu.h"
#include <stdbool.h>

/* ===== ETATS DU JOUEUR ===== */
typedef enum {
    JOUEUR_IDLE,
    JOUEUR_MARCHE,
    JOUEUR_COURSE,
    JOUEUR_SAUT,
    JOUEUR_ATTAQUE,
    JOUEUR_MORT
} EtatJoueur;

/* ===== STRUCTURE JOUEUR ===== */
typedef struct {
    /* Position et physique */
    float x, y;
    float vx, vy;
    bool  au_sol;
    bool  regarde_droite;
    int   nb_sauts;       /* pour double saut */

    /* Stats */
    int   vie;
    int   pieces;
    bool  vivant;

    /* Invincibilite */
    int   frames_invincible;
    bool  clignotant;

    /* Etat */
    EtatJoueur etat;

    /* Inputs */
    bool touche_gauche;
    bool touche_droite;
    bool touche_saut;
    bool touche_attaque;
    bool touche_course;
    bool touche_bas;
    /* Compteurs : relachement auto des touches de deplacement */
    int  frames_touche_gauche;
    int  frames_touche_droite;

    /* Animations */
    Animation *anim_idle_d;
    Animation *anim_idle_g;
    Animation *anim_marche_d;
    Animation *anim_marche_g;
    Animation *anim_run_d;
    Animation *anim_run_g;
    Animation *anim_saut_d;
    Animation *anim_saut_g;
    Animation *anim_attaque_d;
    Animation *anim_attaque_g;
    Animation *anim_mort_d;
    Animation *anim_mort_g;
    Animation *anim_courante;

    /* Camera */
    float camera_x;
} Joueur;

extern Joueur g_joueur;

/* ===== FONCTIONS ===== */
void joueur_init(void);
void joueur_update(void);
void joueur_afficher(void);
void joueur_liberer(void);
void joueur_prendre_degats(int degats);
void joueur_sauter(void);
void joueur_attaquer(void);
bool joueur_hitbox_attaque(float *ax, float *ay, float *al, float *ah);

#endif