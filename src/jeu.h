#ifndef JEU_H
#define JEU_H

#include <stdbool.h>

/* ===== CONSTANTES ===== */
#define LARGEUR_FENETRE     1366
#define HAUTEUR_FENETRE     768
#define FPS                 60
#define MS_PAR_FRAME        (1000 / FPS)

/* Physique */
#define GRAVITE             -0.6f
#define VITESSE_JOUEUR      6.5f
#define VITESSE_COURSE      10.0f
#define FORCE_SAUT          16.0f
#define FORCE_DOUBLE_SAUT   10.5f

/* Joueur */
#define JOUEUR_LARGEUR      58
#define JOUEUR_HAUTEUR      115
#define JOUEUR_VIE_MAX      1000  /* HP max */
#define JOUEUR_HP_PAR_VIE   200   /* 1000/5 = 5 vies visuelles */
#define JOUEUR_HP_HEAL_STAR  200   /* la star heal 200 HP */
#define FRAMES_INVINCIBLE   45  /* 0.75s invincible apres degat */

/* Ennemis */
#define MAX_ENNEMIS         14
#define ENNEMI_LARGEUR      65
#define ENNEMI_HAUTEUR      118
#define DIST_DETECTION      280.0f
#define DIST_ATTAQUE        70.0f

/* Objets */
#define MAX_OBJETS          20
#define OBJET_LARGEUR       32
#define OBJET_HAUTEUR       32
#define SEUIL_BONUS         5
#define MAX_PROJECTILES     40

/* Plateformes */
#define MAX_PLATEFORMES     20
#define SOL_Y               75

/* Niveaux */
#define NB_NIVEAUX          3

/* ===== ÉTATS DU JEU ===== */
typedef enum {
    ETAT_MENU,
    ETAT_NARRATION,
    ETAT_TUTORIEL_CHOIX,
    ETAT_TUTORIEL,
    ETAT_JEU,
    ETAT_PAUSE,
    ETAT_FIN_NIVEAU,
    ETAT_GAME_OVER,
    ETAT_SCORES
} EtatJeu;

/* ===== ÉTAT GLOBAL ===== */
typedef struct {
    EtatJeu etat;
    int     niveau_actuel;   /* 0, 1, 2 */
    int     score;
    double  temps_debut;        /* temps debut du niveau actuel */
    double  temps_debut_total;  /* temps debut du niveau 0 (pour score total) */
    double  temps_actuel;       /* temps actuel en secondes */
    bool    en_cours;
} Jeu;

extern Jeu g_jeu;

/* ===== FONCTIONS ===== */
void jeu_init(void);
void jeu_update(void);
void jeu_afficher(void);
void jeu_gerer_clavier(char touche);
void jeu_gerer_clavier_special(int touche);
void jeu_gerer_souris(int x, int y);
void jeu_niveau_suivant(void);
void jeu_reset_niveau(void);
void jeu_sauvegarder_score(double temps_s);

#endif
