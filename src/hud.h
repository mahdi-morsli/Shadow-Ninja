#ifndef HUD_H
#define HUD_H

#include "BmpLib.h"

void hud_init(void);
void hud_afficher(void);
void hud_liberer(void);
void hud_afficher_fin_niveau(double temps_ms);
void hud_afficher_scores(void);
void hud_afficher_game_over(void);
void hud_afficher_menu(void);
void hud_afficher_tutoriel_choix(void);
void hud_afficher_tutoriel(void);

#endif
