#include "objets.h"
#include "joueur.h"
#include "niveau.h"
#include "ennemi.h"
#include "GfxLib.h"
#include "animation.h"
#include "son.h"
#include <math.h>
#include <string.h>

Objet g_objets[MAX_OBJETS];
int   g_nb_objets = 0;
int   g_frames_powerup = 0;
Projectile g_projectiles[MAX_PROJECTILES];

static DonneesImageRGB *img_shuriken = NULL;
static DonneesImageRGB *img_star     = NULL;

static void charger_images(void)
{
    if (!img_shuriken)
        img_shuriken = lisBMPRGB("images/objets/shuriken.bmp");
    if (!img_star)
        img_star = lisBMPRGB("images/objets/star_powerup.bmp");
}

static void ajouter_objet(float x, float y, TypeObjet type)
{
    if (g_nb_objets >= MAX_OBJETS) return;
    Objet *o = &g_objets[g_nb_objets++];
    o->x     = x;
    o->y     = y;
    o->type  = type;
    o->actif = true;
    o->phase = (float)g_nb_objets * 0.5f;
    o->image = (type == OBJET_SHURIKEN) ? img_shuriken : img_star;
}

void objets_init(int num_niveau)
{
    objets_liberer();
    g_nb_objets    = 0;
    g_frames_powerup = 0;
    projectiles_reset();
    charger_images();

    switch (num_niveau) {
        case 0:
            ajouter_objet(250,  380, OBJET_SHURIKEN);
            ajouter_objet(470,  300, OBJET_SHURIKEN);
            ajouter_objet(720,  240, OBJET_SHURIKEN);
            ajouter_objet(970,  330, OBJET_SHURIKEN);
            ajouter_objet(1220, 260, OBJET_SHURIKEN);
            ajouter_objet(600,  200, OBJET_STAR);
            ajouter_objet(1750, 240, OBJET_SHURIKEN);
            ajouter_objet(2100, 310, OBJET_SHURIKEN);
            ajouter_objet(2500, 260, OBJET_STAR);
            break;
        case 1:
            ajouter_objet(170,  400, OBJET_SHURIKEN);
            ajouter_objet(400,  320, OBJET_SHURIKEN);
            ajouter_objet(620,  240, OBJET_SHURIKEN);
            ajouter_objet(820,  180, OBJET_SHURIKEN);
            ajouter_objet(1070, 260, OBJET_SHURIKEN);
            ajouter_objet(1300, 340, OBJET_SHURIKEN);
            ajouter_objet(900,  100, OBJET_STAR);
            ajouter_objet(1950, 250, OBJET_SHURIKEN);
            ajouter_objet(2350, 330, OBJET_SHURIKEN);
            ajouter_objet(2700, 260, OBJET_STAR);
            break;
        case 2:
            ajouter_objet(120,  430, OBJET_SHURIKEN);
            ajouter_objet(300,  360, OBJET_SHURIKEN);
            ajouter_objet(470,  280, OBJET_SHURIKEN);
            ajouter_objet(640,  200, OBJET_SHURIKEN);
            ajouter_objet(820,  140, OBJET_SHURIKEN);
            ajouter_objet(1020, 220, OBJET_SHURIKEN);
            ajouter_objet(1200, 300, OBJET_SHURIKEN);
            ajouter_objet(1100, 80,  OBJET_STAR);
            ajouter_objet(2050, 250, OBJET_SHURIKEN);
            ajouter_objet(2450, 330, OBJET_SHURIKEN);
            ajouter_objet(2850, 420, OBJET_SHURIKEN);
            ajouter_objet(3150, 300, OBJET_STAR);
            break;
    }
}


/* ===== PROJECTILES / ATTAQUE LONGUE DISTANCE ===== */
void projectiles_reset(void)
{
    for (int i = 0; i < MAX_PROJECTILES; i++)
        g_projectiles[i].actif = false;
}

static void projectile_lancer(float x, float y, float vx, bool ennemi, int degats)
{
    for (int i = 0; i < MAX_PROJECTILES; i++) {
        if (!g_projectiles[i].actif) {
            g_projectiles[i].x = x;
            g_projectiles[i].y = y;
            g_projectiles[i].vx = vx;
            g_projectiles[i].ennemi = ennemi;
            g_projectiles[i].degats = degats;
            g_projectiles[i].actif = true;
            return;
        }
    }
}

void projectile_lancer_joueur(void)
{
    if (!g_joueur.vivant) return;

    /* V consomme 1 shuriken collecte. */
    if (g_joueur.pieces <= 0) return;
    g_joueur.pieces--;

    float dir = g_joueur.regarde_droite ? 1.0f : -1.0f;
    projectile_lancer(g_joueur.x + JOUEUR_LARGEUR/2,
                      g_joueur.y + JOUEUR_HAUTEUR*0.58f,
                      dir * 13.5f, false, 1);
}

void projectile_lancer_ennemi(float x, float y, bool vers_droite)
{
    float dir = vers_droite ? 1.0f : -1.0f;
    projectile_lancer(x + ENNEMI_LARGEUR/2,
                      y + ENNEMI_HAUTEUR*0.55f,
                      dir * 8.5f, true, 1);
}

static void projectiles_update(void)
{
    for (int i = 0; i < MAX_PROJECTILES; i++) {
        Projectile *p = &g_projectiles[i];
        if (!p->actif) continue;

        p->x += p->vx;

        if (p->x < -80 || p->x > g_niveau.plateformes[0].largeur + 80) {
            p->actif = false;
            continue;
        }

        if (p->ennemi) {
            if (collision_rect(p->x, p->y, 28, 14,
                               g_joueur.x, g_joueur.y, JOUEUR_LARGEUR, JOUEUR_HAUTEUR)) {
                joueur_prendre_degats(p->degats);
                p->actif = false;
            }
        } else {
            for (int e = 0; e < g_nb_ennemis; e++) {
                Ennemi *en = &g_ennemis[e];
                if (!en->vivant) continue;
                if (collision_rect(p->x, p->y, 28, 14,
                                   en->x, en->y, ENNEMI_LARGEUR, ENNEMI_HAUTEUR)) {
                    ennemi_prendre_degats(en, 1);
                    p->actif = false;
                    break;
                }
            }
        }
    }
}

static void projectiles_afficher(void)
{
    for (int i = 0; i < MAX_PROJECTILES; i++) {
        Projectile *p = &g_projectiles[i];
        if (!p->actif) continue;

        int sx = (int)(p->x - g_joueur.camera_x);
        int sy = (int)p->y;
        if (sx < -50 || sx > LARGEUR_FENETRE + 50) continue;

        if (img_shuriken) {
            image_afficher_transparente(img_shuriken, sx, sy);
        } else {
            couleurCourante(p->ennemi ? 255 : 230, p->ennemi ? 60 : 230, p->ennemi ? 60 : 230);
            ligne(sx, sy, sx + 26, sy + 8);
            ligne(sx + 26, sy, sx, sy + 8);
        }
    }
}


void objets_update(void)
{
    if (g_frames_powerup > 0) g_frames_powerup--;
    projectiles_update();

    for (int i = 0; i < g_nb_objets; i++) {
        Objet *o = &g_objets[i];
        if (!o->actif) continue;

        /* Animation flottante */
        o->phase   += 0.05f;
        o->offset_y = sinf(o->phase) * 5.0f;

        /* Collision avec joueur */
        if (collision_rect(g_joueur.x, g_joueur.y,
                           JOUEUR_LARGEUR, JOUEUR_HAUTEUR,
                           o->x, o->y + o->offset_y,
                           OBJET_LARGEUR, OBJET_HAUTEUR)) {
            o->actif = false;

            if (o->type == OBJET_SHURIKEN) {
                son_jouer_collecte();
                g_joueur.pieces++;
                g_jeu.score += 10;
                /* Bonus tous les SEUIL_BONUS shurikens : +100 HP */
                if (g_joueur.pieces % SEUIL_BONUS == 0) {
                    if (g_joueur.vie < JOUEUR_VIE_MAX) {
                        g_joueur.vie += 100;
                        if (g_joueur.vie > JOUEUR_VIE_MAX)
                            g_joueur.vie = JOUEUR_VIE_MAX;
                    }
                }
            } else if (o->type == OBJET_STAR) {
                /* Star : heal 200 HP */
                son_jouer_star();
                g_joueur.vie += JOUEUR_HP_HEAL_STAR;
                if (g_joueur.vie > JOUEUR_VIE_MAX) {
                    /* Si deja a 1000/1000, gagner une vie supplementaire */
                    /* (represente par un bonus d invincibilite prolonge) */
                    g_joueur.vie = JOUEUR_VIE_MAX;
                    g_frames_powerup = 300;  /* 5s powerup */
                } else {
                    g_frames_powerup = 180;
                    g_joueur.frames_invincible = 90;
                }
                g_joueur.pieces++;
                g_jeu.score += 50;
            }
        }
    }
}

void objets_afficher(void)
{
    projectiles_afficher();
    for (int i = 0; i < g_nb_objets; i++) {
        Objet *o = &g_objets[i];
        if (!o->actif || !o->image) continue;

        int px = (int)(o->x - g_joueur.camera_x);
        int py = (int)(o->y + o->offset_y);

        if (px < -OBJET_LARGEUR || px > LARGEUR_FENETRE) continue;

        image_afficher_transparente(o->image, px, py);
    }
}

void objets_liberer(void)
{
    /* Les images sont partagees - on les libere une seule fois */
    if (img_shuriken) { libereDonneesImageRGB(&img_shuriken); img_shuriken = NULL; }
    if (img_star)     { libereDonneesImageRGB(&img_star);     img_star     = NULL; }
    g_nb_objets = 0;
} //jdid