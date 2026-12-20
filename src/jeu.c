#include "jeu.h"
#include "joueur.h"
#include "ennemi.h"
#include "niveau.h"
#include "objets.h"
#include "hud.h"
#include "GfxLib.h"
#include "son.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

Jeu g_jeu;
static bool g_plein_ecran = true;  /* demarre en plein ecran */

/* -------------------------------------------------------
   Texte affiche sur l'ecran de pause - modifiable ici
   ------------------------------------------------------- */
#define PAUSE_MESSAGE "- PAUSE -"

void jeu_init(void)
{
    memset(&g_jeu, 0, sizeof(Jeu));
    g_jeu.etat          = ETAT_MENU;
    g_jeu.niveau_actuel = 0;
    g_jeu.score         = 0;

    hud_init();
    /* Demarrage audio */
    son_init();
}

void jeu_reset_niveau(void)
{
    niveau_liberer();
    ennemis_liberer();
    objets_liberer();

    niveau_init(g_jeu.niveau_actuel);
    joueur_init();
    ennemis_init(g_jeu.niveau_actuel);
    objets_init(g_jeu.niveau_actuel);

    g_jeu.temps_debut = g_jeu.temps_actuel;
    if (g_jeu.niveau_actuel == 0)
        g_jeu.temps_debut_total = g_jeu.temps_actuel;
    g_jeu.en_cours = true;
}

void jeu_update(void)
{
    son_update_cooldowns();

    switch (g_jeu.etat) {
        case ETAT_JEU:
            joueur_update();
            ennemis_update();
            objets_update();
            niveau_update(g_joueur.camera_x);

            /* Verifier mort joueur */
            if (!g_joueur.vivant) {
                son_jouer_game_over();
                g_jeu.etat = ETAT_GAME_OVER;
            }

            /* Fin du niveau : tous les ennemis sont morts. */
            {
                bool tous_morts = (g_nb_ennemis > 0);
                for (int i = 0; i < g_nb_ennemis; i++) {
                    if (g_ennemis[i].vivant) {
                        tous_morts = false;
                        break;
                    }
                }
                if (tous_morts) {
                    if (g_jeu.niveau_actuel >= NB_NIVEAUX - 1) {
                        /* Dernier niveau : sauvegarder le temps total des 3 niveaux */
                        double temps_total = g_jeu.temps_actuel - g_jeu.temps_debut_total;
                        jeu_sauvegarder_score(temps_total);
                        son_jouer_victoire();
                    } else {
                        son_jouer_fin_niveau();
                    }
                    g_jeu.etat = ETAT_FIN_NIVEAU;
                }
            }
            break;

        default:
            break;
    }
}

void jeu_afficher(void)
{
    if (g_jeu.etat != ETAT_PAUSE)
        effaceFenetre(0, 0, 10);

    switch (g_jeu.etat) {
        case ETAT_MENU:
            hud_afficher_menu();
            break;

        case ETAT_TUTORIEL_CHOIX:
            hud_afficher_tutoriel_choix();
            break;

        case ETAT_TUTORIEL:
            hud_afficher_tutoriel();
            break;

        case ETAT_JEU:
            niveau_afficher();
            objets_afficher();
            ennemis_afficher();
            joueur_afficher();
            hud_afficher();
            break;

        case ETAT_FIN_NIVEAU: {
            niveau_afficher();
            joueur_afficher();
            double temps_total = g_jeu.temps_actuel - g_jeu.temps_debut_total;
            hud_afficher_fin_niveau(temps_total);
            break;
        }

        case ETAT_GAME_OVER:
            niveau_afficher();
            joueur_afficher();
            hud_afficher_game_over();
            break;

        case ETAT_SCORES:
            hud_afficher_scores();
            break;

        case ETAT_PAUSE: {
            /* Redessiner le jeu en-dessous */
            niveau_afficher();
            objets_afficher();
            ennemis_afficher();
            joueur_afficher();
            hud_afficher();

            /* Voile sombre : 1 point noir sur 2 (stipple ~50%) */
            couleurCourante(0, 0, 20);
            for (int py = 0; py < HAUTEUR_FENETRE; py += 2)
                for (int px = (py / 2) % 2; px < LARGEUR_FENETRE; px += 2)
                    point(px, py);

            /* Panneau central */
            couleurCourante(180, 180, 255);
            rectangle(LARGEUR_FENETRE/2 - 200, HAUTEUR_FENETRE/2 - 80,
                      LARGEUR_FENETRE/2 + 200, HAUTEUR_FENETRE/2 + 80);
            couleurCourante(20, 20, 40);
            rectangle(LARGEUR_FENETRE/2 - 197, HAUTEUR_FENETRE/2 - 77,
                      LARGEUR_FENETRE/2 + 197, HAUTEUR_FENETRE/2 + 77);

            /* Message principal - modifiable via PAUSE_MESSAGE */
            couleurCourante(255, 255, 255);
            afficheChaine(PAUSE_MESSAGE, 22, LARGEUR_FENETRE/2 - 100, HAUTEUR_FENETRE/2 + 15);

            /* Sous-titre */
            couleurCourante(160, 160, 200);
            afficheChaine("ECHAP pour reprendre", 14, LARGEUR_FENETRE/2 - 140, HAUTEUR_FENETRE/2 - 35);
            break;
        }

        default:
            break;
    }
}

void jeu_gerer_clavier(char touche)
{
    switch (g_jeu.etat) {
        case ETAT_MENU:
            if (touche == '\r' || touche == '\n') {
                son_jouer_btn();
                son_jouer_menu();
                g_jeu.etat = ETAT_TUTORIEL_CHOIX;
            } else if (touche == 's' || touche == 'S') {
                son_jouer_btn();
                g_jeu.etat = ETAT_SCORES;
            } else if (touche == 27) { /* ECHAP */
                son_jouer_btn();
                termineBoucleEvenements();
            }
            break;

        case ETAT_TUTORIEL_CHOIX:
            if (touche == 'o' || touche == 'O' || touche == 'y' || touche == 'Y') {
                g_jeu.etat = ETAT_TUTORIEL;
            } else if (touche == 'n' || touche == 'N' || touche == 27 || touche == '\r' || touche == '\n') {
                g_jeu.niveau_actuel = 0;
                g_jeu.score = 0;
                jeu_reset_niveau();
                g_jeu.etat = ETAT_JEU;
            }
            break;

        case ETAT_TUTORIEL:
            if (touche == '\r' || touche == '\n' || touche == 27) {
                g_jeu.niveau_actuel = 0;
                g_jeu.score = 0;
                jeu_reset_niveau();
                g_jeu.etat = ETAT_JEU;
            }
            break;

        case ETAT_JEU:
            if (touche == 'x' || touche == 'X')
                joueur_attaquer();
            else if (touche == 'v' || touche == 'V')
                projectile_lancer_joueur();
            else if (touche == ' ')
                joueur_sauter();
            else if (touche == 'd' || touche == 'D') {
                g_joueur.touche_droite = true;
                g_joueur.touche_gauche = false;
                g_joueur.frames_touche_droite = 36;
                g_joueur.frames_touche_gauche = 0;
            } else if (touche == 'q' || touche == 'Q' || touche == 'a' || touche == 'A') {
                g_joueur.touche_gauche = true;
                g_joueur.touche_droite = false;
                g_joueur.frames_touche_gauche = 36;
                g_joueur.frames_touche_droite = 0;
            } else if (touche == 27) {
                g_jeu.etat = ETAT_PAUSE;
            }
            /* Course avec shift */
            g_joueur.touche_course = toucheShiftAppuyee();
            break;

        case ETAT_FIN_NIVEAU:
            if (touche == '\r' || touche == '\n') {
                son_jouer_btn();
                jeu_niveau_suivant();
            }
            break;

        case ETAT_GAME_OVER:
            if (touche == '\r' || touche == '\n') {
                g_jeu.score = 0;
                jeu_reset_niveau();
                g_jeu.etat = ETAT_JEU;
            } else if (touche == 27) {
                g_jeu.etat = ETAT_MENU;
            }
            break;

        case ETAT_SCORES:
            if (touche == 27 || touche == '\r' || touche == '\n')
                g_jeu.etat = ETAT_MENU;
            break;

        case ETAT_PAUSE:
            if (touche == 27)
                g_jeu.etat = ETAT_JEU;
            break;

        default:
            break;
    }
}

void jeu_gerer_clavier_special(int touche)
{
    /* F11 : plein ecran / retour fenetre. */
    if (touche == ToucheF11) {
        if (!g_plein_ecran) {
            modePleinEcran();
            g_plein_ecran = true;
        } else {
            redimensionneFenetre(LARGEUR_FENETRE, HAUTEUR_FENETRE);
            g_plein_ecran = false;
        }
        return;
    }

    if (g_jeu.etat != ETAT_JEU) return;

    switch (touche) {
        case ToucheFlecheDroite:
            g_joueur.touche_droite = true;
            g_joueur.touche_gauche = false;
            g_joueur.frames_touche_droite = 36;
            g_joueur.frames_touche_gauche = 0;
            break;
        case ToucheFlecheGauche:
            g_joueur.touche_gauche = true;
            g_joueur.touche_droite = false;
            g_joueur.frames_touche_gauche = 36;
            g_joueur.frames_touche_droite = 0;
            break;
        case ToucheFlecheHaut:
            joueur_sauter();
            break;
        case ToucheFlecheBas:
            g_joueur.touche_droite        = false;
            g_joueur.touche_gauche        = false;
            g_joueur.frames_touche_droite = 0;
            g_joueur.frames_touche_gauche = 0;
            g_joueur.vx                   = 0.0f;
            if (g_joueur.au_sol) g_joueur.etat = JOUEUR_IDLE;
            break;
        default:
            break;
    }
}

void jeu_gerer_souris(int x, int y)
{
    if (g_jeu.etat == ETAT_JEU) {
        int dx, dy;

        dx = x - 65; dy = y - 115;
        if (dx*dx + dy*dy <= 24*24) {
            g_joueur.touche_gauche = true;
            g_joueur.touche_droite = false;
            return;
        }

        dx = x - 125; dy = y - 115;
        if (dx*dx + dy*dy <= 24*24) {
            g_joueur.touche_droite = true;
            g_joueur.touche_gauche = false;
            return;
        }

        dx = x - 95; dy = y - 170;
        if (dx*dx + dy*dy <= 24*24) {
            joueur_sauter();
            return;
        }

        dx = x - (LARGEUR_FENETRE - 120); dy = y - 125;
        if (dx*dx + dy*dy <= 30*30) {
            joueur_attaquer();
            return;
        }

        dx = x - (LARGEUR_FENETRE - 185); dy = y - 125;
        if (dx*dx + dy*dy <= 26*26) {
            projectile_lancer_joueur();
            return;
        }

        return;
    }

    if (g_jeu.etat == ETAT_TUTORIEL_CHOIX) {
        if (x >= 430 && x <= 640 && y >= 275 && y <= 345) {
            g_jeu.etat = ETAT_TUTORIEL;
            return;
        }
        if (x >= 725 && x <= 935 && y >= 275 && y <= 345) {
            g_jeu.niveau_actuel = 0;
            g_jeu.score = 0;
            jeu_reset_niveau();
            g_jeu.etat = ETAT_JEU;
            return;
        }
    }

    if (g_jeu.etat == ETAT_TUTORIEL) {
        if (x >= 520 && x <= 850 && y >= 85 && y <= 150) {
            g_jeu.niveau_actuel = 0;
            g_jeu.score = 0;
            jeu_reset_niveau();
            g_jeu.etat = ETAT_JEU;
            return;
        }
    }

    if (g_jeu.etat != ETAT_MENU) return;

    /* Bouton JOUER */
    if (x >= 533 && x <= 833 && y >= 440 && y <= 495) {
        g_jeu.etat = ETAT_TUTORIEL_CHOIX;
        return;
    }

    /* Bouton SCORES */
    if (x >= 533 && x <= 833 && y >= 370 && y <= 425) {
        g_jeu.etat = ETAT_SCORES;
        return;
    }

    /* Bouton QUITTER */
    if (x >= 533 && x <= 833 && y >= 300 && y <= 355) {
        termineBoucleEvenements();
        return;
    }
}

void jeu_niveau_suivant(void)
{
    g_jeu.niveau_actuel++;
    if (g_jeu.niveau_actuel >= NB_NIVEAUX) {
        g_jeu.etat = ETAT_SCORES;
    } else {
        jeu_reset_niveau();
        g_jeu.etat = ETAT_JEU;
    }
}