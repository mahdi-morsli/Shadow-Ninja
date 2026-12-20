#include "niveau.h"
#include "joueur.h"
#include "GfxLib.h"
#include <stdio.h>
#include <string.h>
#include <math.h>

Niveau g_niveau;

/* Coordonnees GfxLib : origine en bas a gauche.
   Le HUD occupe environ 40 px en bas ; le sol commence juste au-dessus. */
static void init_niveau_0(void)
{
    strcpy(g_niveau.nom, "Niveau 1");
    g_niveau.plateformes[0] = (Plateforme){0, 40, 2800, 35, false, true};
    g_niveau.plateformes[1] = (Plateforme){210, 150, 150, 18, false, true};
    g_niveau.plateformes[2] = (Plateforme){460, 230, 150, 18, false, true};
    g_niveau.plateformes[3] = (Plateforme){720, 300, 150, 18, false, true};
    g_niveau.plateformes[4] = (Plateforme){980, 215, 150, 18, false, true};
    g_niveau.plateformes[5] = (Plateforme){1220, 285, 190, 18, false, true};
    g_niveau.plateformes[6] = (Plateforme){1530, 160, 170, 18, false, true};
    g_niveau.plateformes[7] = (Plateforme){1900, 240, 170, 18, false, true};
    g_niveau.plateformes[8] = (Plateforme){2250, 320, 190, 18, false, true};
    g_niveau.plateformes[9] = (Plateforme){2550, 190, 160, 18, false, true};
    g_niveau.nb_plateformes = 10;
}

static void init_niveau_1(void)
{
    strcpy(g_niveau.nom, "Niveau 2");
    g_niveau.plateformes[0] = (Plateforme){0, 40, 3000, 35, false, true};
    g_niveau.plateformes[1] = (Plateforme){160, 140, 130, 18, false, true};
    g_niveau.plateformes[2] = (Plateforme){390, 220, 130, 18, false, true};
    g_niveau.plateformes[3] = (Plateforme){620, 300, 130, 18, false, true};
    g_niveau.plateformes[4] = (Plateforme){820, 360, 150, 18, false, true};
    g_niveau.plateformes[5] = (Plateforme){1070, 260, 130, 18, false, true};
    g_niveau.plateformes[6] = (Plateforme){1300, 180, 130, 18, false, true};
    g_niveau.plateformes[7] = (Plateforme){1510, 280, 200, 18, false, true};
    g_niveau.plateformes[8] = (Plateforme){1810, 145, 170, 18, false, true};
    g_niveau.plateformes[9] = (Plateforme){2150, 230, 170, 18, false, true};
    g_niveau.plateformes[10] = (Plateforme){2500, 310, 180, 18, false, true};
    g_niveau.plateformes[11] = (Plateforme){2820, 180, 150, 18, false, true};
    g_niveau.nb_plateformes = 12;
}

static void init_niveau_2(void)
{
    strcpy(g_niveau.nom, "Niveau 3");
    g_niveau.plateformes[0] = (Plateforme){0, 40, 3300, 35, false, true};
    g_niveau.plateformes[1] = (Plateforme){120, 125, 110, 18, false, true};
    g_niveau.plateformes[2] = (Plateforme){300, 200, 110, 18, false, true};
    g_niveau.plateformes[3] = (Plateforme){480, 280, 110, 18, false, true};
    g_niveau.plateformes[4] = (Plateforme){650, 360, 110, 18, false, true};
    g_niveau.plateformes[5] = (Plateforme){830, 430, 130, 18, false, true};
    g_niveau.plateformes[6] = (Plateforme){1030, 330, 110, 18, false, true};
    g_niveau.plateformes[7] = (Plateforme){1210, 250, 110, 18, false, true};
    g_niveau.plateformes[8] = (Plateforme){1390, 330, 110, 18, false, true};
    g_niveau.plateformes[9] = (Plateforme){1570, 430, 130, 18, false, true};
    g_niveau.plateformes[10] = (Plateforme){1750, 300, 150, 18, false, true};
    g_niveau.plateformes[11] = (Plateforme){2020, 160, 170, 18, false, true};
    g_niveau.plateformes[12] = (Plateforme){2350, 260, 160, 18, false, true};
    g_niveau.plateformes[13] = (Plateforme){2700, 350, 170, 18, false, true};
    g_niveau.plateformes[14] = (Plateforme){3050, 220, 180, 18, false, true};
    g_niveau.nb_plateformes = 15;
}

void niveau_init(int num_niveau)
{
    memset(&g_niveau, 0, sizeof(Niveau));

    char chemin[64];
    snprintf(chemin, sizeof(chemin), "images/background_niveau%d.bmp", num_niveau + 1);
    g_niveau.background = lisBMPRGB(chemin);

    switch (num_niveau) {
        case 0: init_niveau_0(); break;
        case 1: init_niveau_1(); break;
        case 2: init_niveau_2(); break;
        default: init_niveau_0(); break;
    }
}

void niveau_afficher(void)
{
    /* Background flexible : repete l'image pour couvrir la fenetre si elle est agrandie. */
    if (g_niveau.background) {
        int fw = LARGEUR_FENETRE;
        int fh = HAUTEUR_FENETRE;
        int bw = g_niveau.background->largeurImage;
        int bh = g_niveau.background->hauteurImage;
        for (int yy = 0; yy < fh; yy += bh) {
            for (int xx = 0; xx < fw; xx += bw) {
                ecrisImage(xx, yy, bw, bh, g_niveau.background->donneesRGB);
            }
        }
    }

    /* Plateformes en coordonnees monde -> ecran avec camera_x. */
    for (int i = 0; i < g_niveau.nb_plateformes; i++) {
        Plateforme *p = &g_niveau.plateformes[i];
        if (!p->active) continue;
        float sx = p->x - g_joueur.camera_x;
        if (sx + p->largeur < 0 || sx > LARGEUR_FENETRE) continue;

        if (i == 0) couleurCourante(3, 3, 6);
        else        couleurCourante(28, 28, 30);
        rectangle((int)sx, (int)p->y,
                  (int)(sx + p->largeur), (int)(p->y + p->hauteur));

        /* Leger liseré pour mieux voir les plateformes. */
        couleurCourante(55, 55, 60);
        rectangle((int)sx, (int)(p->y + p->hauteur - 2),
                  (int)(sx + p->largeur), (int)(p->y + p->hauteur));
    }
}

void niveau_update(float camera_x)
{
    g_niveau.offset_bg = camera_x;
}

void niveau_liberer(void)
{
    if (g_niveau.background)
        libereDonneesImageRGB(&g_niveau.background);
}

bool collision_rect(float x1, float y1, float l1, float h1,
                    float x2, float y2, float l2, float h2)
{
    return (x1 < x2 + l2 && x1 + l1 > x2 &&
            y1 < y2 + h2 && y1 + h1 > y2);
}

bool joueur_sur_plateforme(float jx, float jy, float jl, float jh,
                            Plateforme *p, float vy)
{
    (void)jh;
    if (vy > 0) return false;
    if (jx + jl <= p->x || jx >= p->x + p->largeur) return false;
    return (jy >= p->y + p->hauteur && jy + vy <= p->y + p->hauteur);
}
