#ifndef SON_H
#define SON_H

/*
 * son.h - Gestionnaire audio non-bloquant pour Shadow Ninja
 * Utilise aplay en arriere-plan (fork non-bloquant).
 * Les effets sonores courts sont joues instantanement.
 * La musique de fond tourne en boucle dans un processus separe.
 */

void son_init(void);           /* Demarre la musique de fond */
void son_jouer_attaque(void);  /* Coup d'attaque ninja */
void son_jouer_saut(void);     /* Saut */
void son_jouer_collecte(void); /* Ramasser un shuriken */
void son_jouer_star(void);     /* Ramasser une star (heal) */
void son_jouer_mort_ennemi(void); /* Ennemi tué */
void son_jouer_fin_niveau(void);  /* Niveau terminé */
void son_jouer_game_over(void);   /* Game Over */
void son_jouer_victoire(void);    /* Victoire finale */
void son_jouer_menu(void);        /* Validation menu */
void son_jouer_btn(void);          /* Clic bouton menu */
void son_update_cooldowns(void);   /* A appeler chaque frame */
void son_stop_musique(void);      /* Stopper la musique */

#endif
