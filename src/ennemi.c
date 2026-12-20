#include "ennemi.h"
#include "joueur.h"
#include "niveau.h"
#include "objets.h"
#include "GfxLib.h"
#include "son.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

Ennemi g_ennemis[MAX_ENNEMIS];
int    g_nb_ennemis = 0;

/* ===== INIT ===== */
static void ennemi_charger_anims(Ennemi *e)
{
    if (e->type == TYPE_ENNEMI1) {
        e->anim_idle    = animation_charger("images/ennemi1/idle/",    4, true);
        e->anim_marche  = animation_charger("images/ennemi1/marche/",  3, true);
        e->anim_attaque = animation_charger("images/ennemi1/attaque/", 2, false);
        e->anim_mort    = animation_charger("images/ennemi1/mort/",    3, false);
        e->anim_hit     = animation_charger("images/ennemi1/hit/",     3, false);
    } else {
        e->anim_idle    = animation_charger("images/ennemi2/idle/",    4, true);
        e->anim_marche  = animation_charger("images/ennemi2/move/",    3, true);
        e->anim_attaque = animation_charger("images/ennemi2/attack1/", 2, false);
        e->anim_mort    = animation_charger("images/ennemi2/hurt/",    3, false);
        e->anim_hit     = animation_charger("images/ennemi2/hurt/",    3, false);
    }
    e->anim_courante = e->anim_idle;
}

static void ajouter_ennemi(float x, TypeEnnemi type, float patrol_min, float patrol_max)
{
    if (g_nb_ennemis >= MAX_ENNEMIS) return;
    Ennemi *e = &g_ennemis[g_nb_ennemis++];
    memset(e, 0, sizeof(Ennemi));

    e->x              = x;
    e->y              = SOL_Y;
    e->type           = type;
    e->vivant         = true;
    e->regarde_droite = false;
    e->au_sol         = true;
    e->x_patrol_min   = patrol_min;
    e->x_patrol_max   = patrol_max;
    e->etat           = ENNEMI_PATROUILLE;
    e->vie_max        = (type == TYPE_ENNEMI1) ? 3 : 5;
    e->vie            = e->vie_max;
    e->timer_attaque  = 0;
    e->timer_projectile = 90;
    e->vx             = (type == TYPE_ENNEMI1) ? 2.0f : 1.5f;

    ennemi_charger_anims(e);
}

void ennemis_init(int num_niveau)
{
    /* Liberer anciens ennemis */
    ennemis_liberer();
    g_nb_ennemis = 0;

    /* Difficulte croissante selon le niveau */
    float vitesse_bonus = num_niveau * 0.5f;

    switch (num_niveau) {
        case 0:
            ajouter_ennemi(400,  TYPE_ENNEMI1, 300,  600);
            ajouter_ennemi(800,  TYPE_ENNEMI1, 700,  1000);
            ajouter_ennemi(1200, TYPE_ENNEMI2, 1100, 1400);
            ajouter_ennemi(1650, TYPE_ENNEMI1, 1550, 1900);
            ajouter_ennemi(2100, TYPE_ENNEMI2, 2000, 2350);
            break;
        case 1:
            ajouter_ennemi(350,  TYPE_ENNEMI1, 250,  550);
            ajouter_ennemi(700,  TYPE_ENNEMI2, 600,  900);
            ajouter_ennemi(1100, TYPE_ENNEMI1, 1000, 1300);
            ajouter_ennemi(1500, TYPE_ENNEMI2, 1400, 1700);
            ajouter_ennemi(1950, TYPE_ENNEMI1, 1850, 2150);
            ajouter_ennemi(2350, TYPE_ENNEMI2, 2250, 2600);
            break;
        case 2:
            ajouter_ennemi(300,  TYPE_ENNEMI1, 200,  500);
            ajouter_ennemi(600,  TYPE_ENNEMI2, 500,  800);
            ajouter_ennemi(950,  TYPE_ENNEMI1, 850,  1150);
            ajouter_ennemi(1300, TYPE_ENNEMI2, 1200, 1500);
            ajouter_ennemi(1700, TYPE_ENNEMI2, 1600, 1900);
            ajouter_ennemi(2150, TYPE_ENNEMI1, 2050, 2350);
            ajouter_ennemi(2550, TYPE_ENNEMI2, 2450, 2800);
            break;
    }

    /* Appliquer bonus de vitesse */
    for (int i = 0; i < g_nb_ennemis; i++) {
        g_ennemis[i].vx += vitesse_bonus;
    }
}

/* ===== IA ===== */
static void ennemi_ia(Ennemi *e)
{
    if (!e->vivant) return;
    if (e->frames_hit > 0) { e->frames_hit--; return; }
    if (e->timer_attaque > 0) e->timer_attaque--;
    if (e->timer_projectile > 0) e->timer_projectile--;

    float dx = g_joueur.x - e->x;
    float dy = g_joueur.y - e->y;
    float dist   = fabsf(dx);
    float dist_v = fabsf(dy);

    if (e->type == TYPE_ENNEMI2 && dist < 520.0f && e->timer_projectile == 0) {
        projectile_lancer_ennemi(e->x, e->y, dx > 0);
        e->timer_projectile = 120;
    }

    if (dist < DIST_DETECTION) {
        /* Poursuite */
        e->etat = ENNEMI_POURSUITE;
        float vitesse = (e->type == TYPE_ENNEMI1) ? 2.5f : 1.8f;

        /* L'ennemi n'attaque que si le joueur est a sa hauteur (pas au-dessus) */
        if (dist < DIST_ATTAQUE && dist_v < ENNEMI_HAUTEUR * 0.75f) {
            /* Attaque */
            if (e->timer_attaque == 0) {
                e->etat = ENNEMI_ATTAQUE;
                e->timer_attaque = 60;
                animation_reset(e->anim_attaque);
                e->anim_courante = e->anim_attaque;
                /* Infliger degats */
                joueur_prendre_degats(1);
            }
        } else if (dist < DIST_ATTAQUE) {
            /* Joueur directement au-dessus : continuer la patrouille */
            float vp = (e->type == TYPE_ENNEMI1) ? 1.5f : 1.0f;
            if (e->regarde_droite) {
                e->x += vp;
                if (e->x >= e->x_patrol_max) e->regarde_droite = false;
            } else {
                e->x -= vp;
                if (e->x <= e->x_patrol_min) e->regarde_droite = true;
            }
            e->etat = ENNEMI_PATROUILLE;
            e->anim_courante = e->anim_marche;
        } else {
            /* Se deplacer vers le joueur */
            if (dx > 0) {
                e->x += vitesse;
                e->regarde_droite = true;
            } else {
                e->x -= vitesse;
                e->regarde_droite = false;
            }
            if (e->etat != ENNEMI_ATTAQUE)
                e->anim_courante = e->anim_marche;
        }
    } else {
        /* Patrouille */
        e->etat = ENNEMI_PATROUILLE;
        float vitesse = (e->type == TYPE_ENNEMI1) ? 1.5f : 1.0f;
        if (e->regarde_droite) {
            e->x += vitesse;
            if (e->x >= e->x_patrol_max) e->regarde_droite = false;
        } else {
            e->x -= vitesse;
            if (e->x <= e->x_patrol_min) e->regarde_droite = true;
        }
        e->anim_courante = e->anim_marche;
    }

    /* Fin animation attaque */
    if (e->etat == ENNEMI_ATTAQUE && e->anim_courante->terminee) {
        e->etat = ENNEMI_IDLE;
        e->anim_courante = e->anim_idle;
    }

    /* Saut ennemi2 */
    if (e->type == TYPE_ENNEMI2 && e->au_sol) {
        if (dy < -100 && fabsf(dx) < 200) {
            e->vy = FORCE_SAUT * 0.8f;
            e->au_sol = false;
        }
    }
}

void ennemis_update(void)
{
    for (int i = 0; i < g_nb_ennemis; i++) {
        Ennemi *e = &g_ennemis[i];
        if (!e->vivant) {
            /* Ennemi mort : reste visible 2 secondes puis disparait */
            if (e->frames_mort > 0) {
                e->frames_mort--;
                animation_update(e->anim_courante);
            }
            continue;
        }

        /* IA horizontale */
        ennemi_ia(e);

        /* Gravite avec origine en bas a gauche */
        float old_y = e->y;
        e->vy += GRAVITE;
        if (e->vy < -18.0f) e->vy = -18.0f;
        if (e->vy >  18.0f) e->vy =  18.0f;
        e->y += e->vy;

        bool sur_sol = false;
        if (e->vy <= 0.0f) {
            for (int j = 0; j < g_niveau.nb_plateformes; j++) {
                Plateforme *p = &g_niveau.plateformes[j];
                if (!p->active || p->mortelle) continue;
                float top = p->y + p->hauteur;
                bool chevauche_x = (e->x + ENNEMI_LARGEUR > p->x) &&
                                   (e->x < p->x + p->largeur);
                if (chevauche_x && old_y >= top && e->y <= top) {
                    e->y = top;
                    e->vy = 0.0f;
                    sur_sol = true;
                    break;
                }
            }
        }
        e->au_sol = sur_sol;

        if (e->y < 35) {
            e->y = SOL_Y;
            e->vy = 0;
        }

        /* Collision avec attaque joueur */
        float ax, ay, al, ah;
        if (joueur_hitbox_attaque(&ax, &ay, &al, &ah)) {
            if (collision_rect(ax, ay, al, ah,
                               e->x, e->y, ENNEMI_LARGEUR, ENNEMI_HAUTEUR)) {
                ennemi_prendre_degats(e, 1);
            }
        }

        /* Collision saut sur ennemi (stomp) */
        if (g_joueur.vy < 0 &&
            collision_rect(g_joueur.x, g_joueur.y,
                           JOUEUR_LARGEUR, 10,
                           e->x, e->y + ENNEMI_HAUTEUR - 15, ENNEMI_LARGEUR, 15)) {
            ennemi_prendre_degats(e, 2);
            g_joueur.vy = FORCE_SAUT * 0.5f;
        }

        animation_update(e->anim_courante);
    }
}

void ennemis_afficher(void)
{
    for (int i = 0; i < g_nb_ennemis; i++) {
        Ennemi *e = &g_ennemis[i];
        if (!e->anim_courante) continue;
        if (!e->vivant && e->frames_mort <= 0) continue;

        /* Sprite ennemi V5 : canevas 170px, hitbox 90px -> centrage visuel. */
        int px = (int)(e->x - g_joueur.camera_x - 30);
        int py = (int)e->y;

        /* Ne pas afficher hors ecran */
        if (px < -ENNEMI_LARGEUR || px > LARGEUR_FENETRE) continue;

        if (e->regarde_droite) animation_afficher(e->anim_courante, px, py);
        else                  animation_afficher_miroir(e->anim_courante, px, py);

        /* Barre de vie */
        if (e->vivant) {
            int barre_w = 70;
            int barre_x = px + 25;
            int barre_y = py + ENNEMI_HAUTEUR + 4;
            couleurCourante(150, 0, 0);
            rectangle(barre_x, barre_y, barre_x + barre_w, barre_y + 6);
            couleurCourante(0, 200, 0);
            int vie_w = (barre_w * e->vie) / e->vie_max;
            rectangle(barre_x, barre_y, barre_x + vie_w, barre_y + 6);
        }
    }
}

void ennemis_liberer(void)
{
    for (int i = 0; i < g_nb_ennemis; i++) {
        Ennemi *e = &g_ennemis[i];
        animation_liberer(&e->anim_idle);
        animation_liberer(&e->anim_marche);
        animation_liberer(&e->anim_attaque);
        animation_liberer(&e->anim_mort);
        if (e->anim_hit != e->anim_mort)
            animation_liberer(&e->anim_hit);
    }
}

void ennemi_prendre_degats(Ennemi *e, int degats)
{
    if (!e->vivant) return;
    e->vie -= degats;
    e->frames_hit = 15;
    if (e->vie <= 0) {
        e->vie    = 0;
        e->vivant = false;
        e->etat   = ENNEMI_MORT;
        e->frames_mort = 120;  /* 2 secondes a 60 FPS */
        animation_reset(e->anim_mort);
        e->anim_courante = e->anim_mort;
        g_jeu.score += 100;
    } else {
        animation_reset(e->anim_hit);
        e->anim_courante = e->anim_hit;
    }
}
