#include "joueur.h"
#include "niveau.h"
#include "GfxLib.h"
#include "son.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Joueur g_joueur;

static float monde_largeur(void)
{
    if (g_niveau.nb_plateformes > 0)
        return g_niveau.plateformes[0].largeur;
    return 2000.0f;
}

void joueur_init(void)
{
    memset(&g_joueur, 0, sizeof(Joueur));
    g_joueur.x              = 100.0f;
    g_joueur.y              = SOL_Y;
    g_joueur.vie            = JOUEUR_VIE_MAX;  /* 1000 HP */
    g_joueur.vivant         = true;
    g_joueur.regarde_droite = true;
    g_joueur.etat           = JOUEUR_IDLE;
    g_joueur.nb_sauts       = 0;
    g_joueur.au_sol         = true;

    g_joueur.anim_idle_d    = animation_charger("images/joueur/idle_droite/",   6, true);
    g_joueur.anim_idle_g    = animation_charger("images/joueur/idle_gauche/",   6, true);
    g_joueur.anim_marche_d  = animation_charger("images/joueur/marche_droite/", 4, true);
    g_joueur.anim_marche_g  = animation_charger("images/joueur/marche_gauche/", 4, true);
    g_joueur.anim_run_d     = animation_charger("images/joueur/run_droite/",    3, true);
    g_joueur.anim_run_g     = animation_charger("images/joueur/run_gauche/",    3, true);
    g_joueur.anim_saut_d    = animation_charger("images/joueur/saut_droite/",   3, false);
    g_joueur.anim_saut_g    = animation_charger("images/joueur/saut_gauche/",   3, false);
    g_joueur.anim_attaque_d = animation_charger("images/joueur/attaque_droite/",1, false);
    g_joueur.anim_attaque_g = animation_charger("images/joueur/attaque_gauche/",1, false);
    g_joueur.anim_mort_d    = animation_charger("images/joueur/mort_droite/",   3, false);
    g_joueur.anim_mort_g    = animation_charger("images/joueur/mort_gauche/",   3, false);

    g_joueur.anim_courante = g_joueur.anim_idle_d;
}

static void joueur_choisir_animation(void)
{
    Animation *nouvelle = g_joueur.anim_courante;

    if (!g_joueur.vivant) {
        nouvelle = g_joueur.regarde_droite ? g_joueur.anim_mort_d : g_joueur.anim_mort_g;
    } else if (g_joueur.etat == JOUEUR_ATTAQUE) {
        nouvelle = g_joueur.regarde_droite ? g_joueur.anim_attaque_d : g_joueur.anim_attaque_g;
    } else if (!g_joueur.au_sol) {
        nouvelle = g_joueur.regarde_droite ? g_joueur.anim_saut_d : g_joueur.anim_saut_g;
    } else if (g_joueur.etat == JOUEUR_COURSE) {
        nouvelle = g_joueur.regarde_droite ? g_joueur.anim_run_d : g_joueur.anim_run_g;
    } else if (g_joueur.etat == JOUEUR_MARCHE) {
        nouvelle = g_joueur.regarde_droite ? g_joueur.anim_marche_d : g_joueur.anim_marche_g;
    } else {
        nouvelle = g_joueur.regarde_droite ? g_joueur.anim_idle_d : g_joueur.anim_idle_g;
    }

    if (nouvelle && nouvelle != g_joueur.anim_courante) {
        animation_reset(nouvelle);
        g_joueur.anim_courante = nouvelle;
    }
}

void joueur_update(void)
{
    if (!g_joueur.vivant) {
        animation_update(g_joueur.anim_courante);
        return;
    }

    /* Relachement automatique des touches apres quelques frames sans event */
    if (g_joueur.frames_touche_droite > 0) {
        g_joueur.frames_touche_droite--;
        if (g_joueur.frames_touche_droite == 0) g_joueur.touche_droite = false;
    }
    if (g_joueur.frames_touche_gauche > 0) {
        g_joueur.frames_touche_gauche--;
        if (g_joueur.frames_touche_gauche == 0) g_joueur.touche_gauche = false;
    }

    /* Touche bas : arret immediat du joueur */
    if (g_joueur.touche_bas) {
        g_joueur.touche_droite        = false;
        g_joueur.touche_gauche        = false;
        g_joueur.frames_touche_droite = 0;
        g_joueur.frames_touche_gauche = 0;
        g_joueur.vx                   = 0.0f;
        if (g_joueur.au_sol) g_joueur.etat = JOUEUR_IDLE;
    }

    if (g_joueur.frames_invincible > 0) {
        g_joueur.frames_invincible--;
        g_joueur.clignotant = (g_joueur.frames_invincible % 6 < 3);
    } else {
        g_joueur.clignotant = false;
    }

    if (g_joueur.etat == JOUEUR_ATTAQUE &&
        g_joueur.anim_courante && g_joueur.anim_courante->terminee) {
        g_joueur.etat = JOUEUR_IDLE;
    }

    float vitesse = g_joueur.touche_course ? VITESSE_COURSE : VITESSE_JOUEUR;
    if (!g_joueur.touche_bas) {
        if (g_joueur.touche_droite) {
            g_joueur.vx = vitesse;
            g_joueur.regarde_droite = true;
            if (g_joueur.au_sol && g_joueur.etat != JOUEUR_ATTAQUE)
                g_joueur.etat = g_joueur.touche_course ? JOUEUR_COURSE : JOUEUR_MARCHE;
        } else if (g_joueur.touche_gauche) {
            g_joueur.vx = -vitesse;
            g_joueur.regarde_droite = false;
            if (g_joueur.au_sol && g_joueur.etat != JOUEUR_ATTAQUE)
                g_joueur.etat = g_joueur.touche_course ? JOUEUR_COURSE : JOUEUR_MARCHE;
        } else {
            /* En l'air sans touche : conserver la velocite horizontale pour
               permettre le controle en saut. Au sol : arreter. */
            if (g_joueur.au_sol && g_joueur.etat != JOUEUR_ATTAQUE) {
                g_joueur.vx = 0.0f;
                g_joueur.etat = JOUEUR_IDLE;
            }
        }
    }

    float old_y = g_joueur.y;

    /* Deplacement horizontal dans les coordonnees du monde */
    g_joueur.x += g_joueur.vx;
    if (g_joueur.x < 0) g_joueur.x = 0;
    float max_x = monde_largeur() - JOUEUR_LARGEUR;
    if (g_joueur.x > max_x) g_joueur.x = max_x;

    /* Physique : GfxLib a l'origine en bas a gauche. Gravite = vers le bas. */
    g_joueur.vy += GRAVITE;
    if (g_joueur.vy < -18.0f) g_joueur.vy = -18.0f;
    if (g_joueur.vy >  18.0f) g_joueur.vy =  18.0f;
    g_joueur.y += g_joueur.vy;

    bool sur_sol = false;
    if (g_joueur.vy <= 0.0f) { /* chute */
        for (int i = 0; i < g_niveau.nb_plateformes; i++) {
            Plateforme *p = &g_niveau.plateformes[i];
            if (!p->active || p->mortelle) continue;
            float top = p->y + p->hauteur;
            bool chevauche_x = (g_joueur.x + JOUEUR_LARGEUR > p->x) &&
                               (g_joueur.x < p->x + p->largeur);
            if (chevauche_x && old_y >= top && g_joueur.y <= top) {
                g_joueur.y = top;
                g_joueur.vy = 0.0f;
                sur_sol = true;
                g_joueur.nb_sauts = 0;
                break;
            }
        }
    }
    g_joueur.au_sol = sur_sol;

    /* Plafond de la fenetre : le joueur ne sort plus au-dessus du background. */
    if (g_joueur.y + JOUEUR_HAUTEUR > HAUTEUR_FENETRE - 5) {
        g_joueur.y = HAUTEUR_FENETRE - JOUEUR_HAUTEUR - 5;
        if (g_joueur.vy > 0) g_joueur.vy = 0;
    }

    /* Mort/reset si tombe sous le HUD. */
    if (g_joueur.y < 35)
        joueur_prendre_degats(g_joueur.vie);

    /* Camera : suit toujours le joueur, meme en chute libre */
    {
        float cible_x = g_joueur.x - LARGEUR_FENETRE / 2.7f;
        if (cible_x < 0) cible_x = 0;
        float max_cam = monde_largeur() - LARGEUR_FENETRE;
        if (max_cam < 0) max_cam = 0;
        if (cible_x > max_cam) cible_x = max_cam;
        g_joueur.camera_x += (cible_x - g_joueur.camera_x) * 0.12f;
    }

    joueur_choisir_animation();
    animation_update(g_joueur.anim_courante);
}

void joueur_afficher(void)
{
    if (g_joueur.clignotant) return;
    if (g_joueur.anim_courante) {
        /* Affichage centre : le canevas sprite (180 px) est plus large que la hitbox (90 px). */
        int px = (int)(g_joueur.x - g_joueur.camera_x - 31);
        int py = (int)g_joueur.y;
        animation_afficher(g_joueur.anim_courante, px, py);
    }
}

void joueur_liberer(void)
{
    animation_liberer(&g_joueur.anim_idle_d);
    animation_liberer(&g_joueur.anim_idle_g);
    animation_liberer(&g_joueur.anim_marche_d);
    animation_liberer(&g_joueur.anim_marche_g);
    animation_liberer(&g_joueur.anim_run_d);
    animation_liberer(&g_joueur.anim_run_g);
    animation_liberer(&g_joueur.anim_saut_d);
    animation_liberer(&g_joueur.anim_saut_g);
    animation_liberer(&g_joueur.anim_attaque_d);
    animation_liberer(&g_joueur.anim_attaque_g);
    animation_liberer(&g_joueur.anim_mort_d);
    animation_liberer(&g_joueur.anim_mort_g);
}

void joueur_prendre_degats(int degats)
{
    if (g_joueur.frames_invincible > 0) return;
    /* 1 degat = 100 HP (sur 1000) = 1 vie visuelle sur 5 */
    g_joueur.vie -= degats * 100;
    if (g_joueur.vie <= 0) {
        g_joueur.vie    = 0;
        g_joueur.vivant = false;
        g_joueur.etat   = JOUEUR_MORT;
    } else {
        g_joueur.frames_invincible = FRAMES_INVINCIBLE;
    }
}

void joueur_sauter(void)
{
    if (!g_joueur.vivant) return;
    if (g_joueur.au_sol) {
        son_jouer_saut();
        g_joueur.vy       = FORCE_SAUT;
        g_joueur.au_sol   = false;
        g_joueur.nb_sauts = 1;
        g_joueur.etat     = JOUEUR_SAUT;
    } else if (g_joueur.nb_sauts == 1) {
        g_joueur.vy = FORCE_DOUBLE_SAUT;
        g_joueur.nb_sauts = 2;
    }
}

void joueur_attaquer(void)
{
    if (!g_joueur.vivant) return;
    if (g_joueur.etat == JOUEUR_ATTAQUE) return;
    son_jouer_attaque();
    g_joueur.etat = JOUEUR_ATTAQUE;
    Animation *a = g_joueur.regarde_droite ?
                   g_joueur.anim_attaque_d : g_joueur.anim_attaque_g;
    animation_reset(a);
    g_joueur.anim_courante = a;
}

bool joueur_hitbox_attaque(float *ax, float *ay, float *al, float *ah)
{
    if (g_joueur.etat != JOUEUR_ATTAQUE) return false;
    *ah = JOUEUR_HAUTEUR * 0.6f;
    *al = 100.0f;  /* portee attaque augmentee */
    *ay = g_joueur.y + JOUEUR_HAUTEUR * 0.2f;
    if (g_joueur.regarde_droite)
        *ax = g_joueur.x + JOUEUR_LARGEUR;
    else
        *ax = g_joueur.x - *al;
    return true;
}