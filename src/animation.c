#include "animation.h"
#include "BmpLib.h"
#include "GfxLib.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static bool pixel_transparent(unsigned char r, unsigned char g, unsigned char b)
{
    /* Magenta = couleur de transparence des sprites.
       Noir presque pur = ancien fond noir autour de plusieurs assets. */
    if (r > 200 && g < 60 && b > 200) return true;
    if (r < 8 && g < 8 && b < 8) return true;
    return false;
}

/* Redimensionnement special des sprites du joueur.
   Certaines animations mesuraient 80x80 et d'autres 165x165 : le ninja
   changeait donc de taille en idle / marche / saut. On recadre la silhouette
   visible puis on remet chaque frame dans le meme canevas. */
#define JOUEUR_SPRITE_W 120
#define JOUEUR_SPRITE_H 140
#define JOUEUR_VISIBLE_H 115

/* V5 : ennemis agrandis et stabilises.
   Ils gardent presque la meme presence que le ninja sans devenir trop lourds a dessiner. */
#define ENNEMI_SPRITE_W 125
#define ENNEMI_SPRITE_H 145
#define ENNEMI_VISIBLE_H 118

static bool chemin_joueur(const char *dossier)
{
    return dossier && strstr(dossier, "images/joueur/") != NULL;
}

static bool chemin_ennemi(const char *dossier)
{
    return dossier && strstr(dossier, "images/ennemi") != NULL;
}

static DonneesImageRGB* creer_image_noire(int w, int h)
{
    DonneesImageRGB *out = malloc(sizeof(DonneesImageRGB));
    if (!out) return NULL;
    out->largeurImage = w;
    out->hauteurImage = h;
    out->donneesRGB = calloc((size_t)w * (size_t)h * 3u, 1u);
    if (!out->donneesRGB) { free(out); return NULL; }
    return out;
}

static DonneesImageRGB* normaliser_sprite_joueur(DonneesImageRGB *src)
{
    if (!src || !src->donneesRGB) return src;

    int sw = src->largeurImage;
    int sh = src->hauteurImage;
    int minx = sw, miny = sh, maxx = -1, maxy = -1;

    for (int y = 0; y < sh; y++) {
        for (int x = 0; x < sw; x++) {
            int idx = (y * sw + x) * 3;
            unsigned char b = src->donneesRGB[idx];
            unsigned char g = src->donneesRGB[idx + 1];
            unsigned char r = src->donneesRGB[idx + 2];
            if (!pixel_transparent(r, g, b)) {
                if (x < minx) minx = x;
                if (x > maxx) maxx = x;
                if (y < miny) miny = y;
                if (y > maxy) maxy = y;
            }
        }
    }

    if (maxx < minx || maxy < miny) return src;

    int bw = maxx - minx + 1;
    int bh = maxy - miny + 1;
    float scale = (float)JOUEUR_VISIBLE_H / (float)bh;
    int dw = (int)(bw * scale + 0.5f);
    int dh = JOUEUR_VISIBLE_H;
    if (dw > JOUEUR_SPRITE_W - 8) {
        scale = (float)(JOUEUR_SPRITE_W - 8) / (float)bw;
        dw = JOUEUR_SPRITE_W - 8;
        dh = (int)(bh * scale + 0.5f);
    }

    DonneesImageRGB *out = creer_image_noire(JOUEUR_SPRITE_W, JOUEUR_SPRITE_H);
    if (!out) return src;

    int offx = (JOUEUR_SPRITE_W - dw) / 2;
    int offy = 0; /* pieds alignes sur y du joueur */

    for (int y = 0; y < dh; y++) {
        int sy = miny + (int)((float)y / scale);
        if (sy < miny) sy = miny;
        if (sy > maxy) sy = maxy;
        for (int x = 0; x < dw; x++) {
            int sx = minx + (int)((float)x / scale);
            if (sx < minx) sx = minx;
            if (sx > maxx) sx = maxx;
            int sidx = (sy * sw + sx) * 3;
            unsigned char b = src->donneesRGB[sidx];
            unsigned char g = src->donneesRGB[sidx + 1];
            unsigned char r = src->donneesRGB[sidx + 2];
            if (pixel_transparent(r, g, b)) continue;
            int dx = offx + x;
            int dy = offy + y;
            if (dx < 0 || dx >= JOUEUR_SPRITE_W || dy < 0 || dy >= JOUEUR_SPRITE_H) continue;
            int didx = (dy * JOUEUR_SPRITE_W + dx) * 3;
            out->donneesRGB[didx]     = b;
            out->donneesRGB[didx + 1] = g;
            out->donneesRGB[didx + 2] = r;
        }
    }

    libereDonneesImageRGB(&src);
    return out;
}


static DonneesImageRGB* normaliser_sprite_ennemi(DonneesImageRGB *src)
{
    if (!src || !src->donneesRGB) return src;

    int sw = src->largeurImage;
    int sh = src->hauteurImage;
    int minx = sw, miny = sh, maxx = -1, maxy = -1;

    for (int y = 0; y < sh; y++) {
        for (int x = 0; x < sw; x++) {
            int idx = (y * sw + x) * 3;
            unsigned char b = src->donneesRGB[idx];
            unsigned char g = src->donneesRGB[idx + 1];
            unsigned char r = src->donneesRGB[idx + 2];
            if (!pixel_transparent(r, g, b)) {
                if (x < minx) minx = x;
                if (x > maxx) maxx = x;
                if (y < miny) miny = y;
                if (y > maxy) maxy = y;
            }
        }
    }

    if (maxx < minx || maxy < miny) return src;

    int bw = maxx - minx + 1;
    int bh = maxy - miny + 1;
    float scale = (float)ENNEMI_VISIBLE_H / (float)bh;
    int dw = (int)(bw * scale + 0.5f);
    int dh = ENNEMI_VISIBLE_H;

    if (dw > ENNEMI_SPRITE_W - 8) {
        scale = (float)(ENNEMI_SPRITE_W - 8) / (float)bw;
        dw = ENNEMI_SPRITE_W - 8;
        dh = (int)(bh * scale + 0.5f);
    }

    DonneesImageRGB *out = creer_image_noire(ENNEMI_SPRITE_W, ENNEMI_SPRITE_H);
    if (!out) return src;

    int offx = (ENNEMI_SPRITE_W - dw) / 2;
    int offy = 0; /* pieds alignes sur y de l'ennemi */

    for (int y = 0; y < dh; y++) {
        int sy = miny + (int)((float)y / scale);
        if (sy < miny) sy = miny;
        if (sy > maxy) sy = maxy;
        for (int x = 0; x < dw; x++) {
            int sx = minx + (int)((float)x / scale);
            if (sx < minx) sx = minx;
            if (sx > maxx) sx = maxx;
            int sidx = (sy * sw + sx) * 3;
            unsigned char b = src->donneesRGB[sidx];
            unsigned char g = src->donneesRGB[sidx + 1];
            unsigned char r = src->donneesRGB[sidx + 2];
            if (pixel_transparent(r, g, b)) continue;
            int dx = offx + x;
            int dy = offy + y;
            if (dx < 0 || dx >= ENNEMI_SPRITE_W || dy < 0 || dy >= ENNEMI_SPRITE_H) continue;
            int didx = (dy * ENNEMI_SPRITE_W + dx) * 3;
            out->donneesRGB[didx]     = b;
            out->donneesRGB[didx + 1] = g;
            out->donneesRGB[didx + 2] = r;
        }
    }

    libereDonneesImageRGB(&src);
    return out;
}


Animation* animation_charger(const char *dossier, int vitesse, bool boucle)
{
    Animation *anim = malloc(sizeof(Animation));
    if (!anim) return NULL;

    memset(anim, 0, sizeof(Animation));
    anim->vitesse = vitesse;
    anim->boucle  = boucle;

    char chemin[256];
    int i = 0;
    while (i < MAX_FRAMES_ANIM) {
        snprintf(chemin, sizeof(chemin), "%sframe_%02d.bmp", dossier, i);
        DonneesImageRGB *img = lisBMPRGB(chemin);
        if (!img) break;
        if (chemin_joueur(dossier)) img = normaliser_sprite_joueur(img);
        else if (chemin_ennemi(dossier)) img = normaliser_sprite_ennemi(img);
        anim->frames[i] = img;
        i++;
    }
    anim->nb_frames = i;

    if (anim->nb_frames == 0) {
        free(anim);
        return NULL;
    }
    return anim;
}

void animation_update(Animation *anim)
{
    if (!anim || anim->terminee) return;

    anim->compteur++;
    if (anim->compteur >= anim->vitesse) {
        anim->compteur = 0;
        anim->frame_courante++;
        if (anim->frame_courante >= anim->nb_frames) {
            if (anim->boucle) {
                anim->frame_courante = 0;
            } else {
                anim->frame_courante = anim->nb_frames - 1;
                anim->terminee = true;
            }
        }
    }
}

void image_afficher_transparente(DonneesImageRGB *img, int x, int y)
{
    if (!img) return;
    int w = img->largeurImage;
    int h = img->hauteurImage;

    epaisseurDeTrait(1);
    for (int py = 0; py < h; py++) {
        for (int px = 0; px < w; px++) {
            int idx = (py * w + px) * 3;
            unsigned char b = img->donneesRGB[idx];
            unsigned char g = img->donneesRGB[idx + 1];
            unsigned char r = img->donneesRGB[idx + 2];
            if (pixel_transparent(r, g, b)) continue;
            couleurCourante(r, g, b);
            point(x + px, y + py);
        }
    }
}

void animation_afficher(Animation *anim, int x, int y)
{
    if (!anim || !anim->frames[anim->frame_courante]) return;
    image_afficher_transparente(anim->frames[anim->frame_courante], x, y);
}


void animation_afficher_miroir(Animation *anim, int x, int y)
{
    if (!anim || !anim->frames[anim->frame_courante]) return;

    DonneesImageRGB *img = anim->frames[anim->frame_courante];
    int w = img->largeurImage;
    int h = img->hauteurImage;

    epaisseurDeTrait(1);
    for (int py = 0; py < h; py++) {
        for (int px = 0; px < w; px++) {
            int idx = (py * w + px) * 3;
            unsigned char b = img->donneesRGB[idx];
            unsigned char g = img->donneesRGB[idx + 1];
            unsigned char r = img->donneesRGB[idx + 2];
            if (pixel_transparent(r, g, b)) continue;
            couleurCourante(r, g, b);
            point(x + (w - 1 - px), y + py);
        }
    }
}

void animation_liberer(Animation **anim)
{
    if (!anim || !*anim) return;
    for (int i = 0; i < (*anim)->nb_frames; i++) {
        libereDonneesImageRGB(&(*anim)->frames[i]);
    }
    free(*anim);
    *anim = NULL;
}

void animation_reset(Animation *anim)
{
    if (!anim) return;
    anim->frame_courante = 0;
    anim->compteur       = 0;
    anim->terminee       = false;
}
