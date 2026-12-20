#include "hud.h"
#include "jeu.h"
#include "joueur.h"
#include "objets.h"
#include "niveau.h"
#include "GfxLib.h"
#include <stdio.h>
#include <string.h>
#include <math.h>

static DonneesImageRGB *img_coeur = NULL;
static DonneesImageRGB *img_menu_bg = NULL;
static DonneesImageRGB *img_narratrice = NULL;

#define MAX_SCORES 10
static float scores[MAX_SCORES];
static int   nb_scores = 0;

static DonneesImageRGB *img_vie_cercle = NULL;
static DonneesImageRGB *img_logo_ninja = NULL;

void hud_init(void)
{
    img_coeur      = lisBMPRGB("images/objets/coeur.bmp");
    img_menu_bg    = lisBMPRGB("images/menu_background.bmp");
    img_narratrice = lisBMPRGB("images/narratrice/blue_girl_still_front.bmp");
    img_vie_cercle = lisBMPRGB("images/objets/vie_cercle.bmp");
    img_logo_ninja = lisBMPRGB("images/objets/logo_ninja.bmp");
    FILE *f = fopen("scores.txt", "r");
    if (f) {
        nb_scores = 0;
        float tmp;
        while (nb_scores < MAX_SCORES && fscanf(f, "%f", &tmp) == 1)
            if (tmp > 0.0f) scores[nb_scores++] = tmp;
        fclose(f);
    } else {
        FILE *fc = fopen("scores.txt", "w");
        if (fc) fclose(fc);
    }
}

static void disque_ui(int cx, int cy, int r, int rr, int gg, int bb)
{
    couleurCourante(rr, gg, bb);
    for (int y = -r; y <= r; y++) {
        int dx = (int)sqrt((double)(r*r - y*y));
        ligne(cx - dx, cy + y, cx + dx, cy + y);
    }
}

static void contour_cercle_ui(int cx, int cy, int r)
{
    couleurCourante(15, 15, 15);
    for (int a = 0; a < 360; a += 4) {
        double a1 = a * 3.14159265 / 180.0;
        double a2 = (a + 4) * 3.14159265 / 180.0;
        ligne(cx + cos(a1) * r, cy + sin(a1) * r,
              cx + cos(a2) * r, cy + sin(a2) * r);
    }
}

static void bouton_rond_ui(int cx, int cy, int r, const char *texte)
{
    disque_ui(cx + 4, cy - 4, r, 0, 0, 0);
    disque_ui(cx, cy, r, 70, 85, 85);
    disque_ui(cx, cy, r - 5, 120, 135, 130);
    contour_cercle_ui(cx, cy, r);

    couleurCourante(10, 25, 25);
    afficheChaine(texte, 17, cx - 13, cy - 8);
}

static void dessiner_boutons_jeu(void)
{
    int fw = LARGEUR_FENETRE;

    bouton_rond_ui(65, 115, 24, "Q");
    bouton_rond_ui(125, 115, 24, "D");
    bouton_rond_ui(95, 170, 24, "SP");

    couleurCourante(230, 230, 230);
    afficheChaine("MOVE", 8, 77, 78);

    bouton_rond_ui(fw - 190, 125, 24, "V");
    bouton_rond_ui(fw - 120, 125, 30, "X");

    couleurCourante(230, 230, 230);
    afficheChaine("V: SHURIKEN  X: ATTAQUE", 8, fw - 230, 80);
}

static void image_afficher_transparent(DonneesImageRGB *img, int px, int py)
{
    if (!img) return;
    int w = img->largeurImage;
    int h = img->hauteurImage;
    unsigned char tr = img->donneesRGB[0];
    unsigned char tg = img->donneesRGB[1];
    unsigned char tb = img->donneesRGB[2];
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            int src = (y * w + x) * 3;
            unsigned char r = img->donneesRGB[src];
            unsigned char g = img->donneesRGB[src + 1];
            unsigned char b = img->donneesRGB[src + 2];
            if (r == tr && g == tg && b == tb) continue;
            couleurCourante(r, g, b);
            point(px + x, py + y);
        }
    }
}

static void image_afficher_flip_h(DonneesImageRGB *img, int px, int py)
{
    if (!img) return;
    int w = img->largeurImage;
    int h = img->hauteurImage;
    unsigned char tr = img->donneesRGB[0];
    unsigned char tg = img->donneesRGB[1];
    unsigned char tb = img->donneesRGB[2];

    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            int src = (y * w + (w - 1 - x)) * 3;
            unsigned char r = img->donneesRGB[src];
            unsigned char g = img->donneesRGB[src + 1];
            unsigned char b = img->donneesRGB[src + 2];
            if (r == tr && g == tg && b == tb) continue;
            couleurCourante(r, g, b);
            point(px + x, py + y);
        }
    }
}

/* Flip horizontal + suppression fond blanc avec tolerance.
   Le BMP vie_cercle a un fond blanc legerement variable (244-254)
   du a l'antialiasing, donc on ignore tous les pixels quasi-blancs. */
static void image_afficher_flip_h_sans_fond(DonneesImageRGB *img, int px, int py)
{
    if (!img) return;
    int w = img->largeurImage;
    int h = img->hauteurImage;

    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            int src = (y * w + (w - 1 - x)) * 3;
            unsigned char r = img->donneesRGB[src];
            unsigned char g = img->donneesRGB[src + 1];
            unsigned char b = img->donneesRGB[src + 2];
            /* Ignorer les pixels blancs/quasi-blancs (fond du BMP) */
            if (r > 220 && g > 220 && b > 220) continue;
            couleurCourante(r, g, b);
            point(px + x, py + y);
        }
    }
}

/* ===== BARRE DE VIE STYLE SHADOW FIGHT ===== */
static void dessiner_barre_vie(void)
{
    int fw = LARGEUR_FENETRE;
    int fh = HAUTEUR_FENETRE;

    int cx = 55, cy = fh - 75;

    if (img_vie_cercle) {
        image_afficher_flip_h_sans_fond(img_vie_cercle, cx - 45, cy - 45);
    } else {
        couleurCourante(20, 20, 20);
        for (int y = -38; y <= 38; y++) {
            int dx = (int)sqrt((double)(38*38 - y*y));
            ligne(cx - dx, cy + y, cx + dx, cy + y);
        }
        couleurCourante(80, 180, 160);
        for (int y = -34; y <= 34; y++) {
            int dx = (int)sqrt((double)(34*34 - y*y));
            ligne(cx - dx, cy + y, cx + dx, cy + y);
        }
    }

    int bar_x = cx + 45;
    int bar_y = fh - 90;
    int bar_w = 250;
    int bar_h = 14;

    couleurCourante(80, 0, 0);
    rectangle(bar_x, bar_y, bar_x + bar_w, bar_y + bar_h);

    int hp_pct = g_joueur.vie * bar_w / JOUEUR_VIE_MAX;
    if (hp_pct < 0) hp_pct = 0;
    if (hp_pct > bar_w) hp_pct = bar_w;

    if (g_joueur.vie > 600)      couleurCourante(50, 220, 50);
    else if (g_joueur.vie > 300) couleurCourante(255, 180, 0);
    else                          couleurCourante(220, 30, 30);

    rectangle(bar_x, bar_y, bar_x + hp_pct, bar_y + bar_h);

    couleurCourante(200, 200, 200);
    ligne(bar_x, bar_y, bar_x + bar_w, bar_y);
    ligne(bar_x, bar_y + bar_h, bar_x + bar_w, bar_y + bar_h);
    ligne(bar_x, bar_y, bar_x, bar_y + bar_h);
    ligne(bar_x + bar_w, bar_y, bar_x + bar_w, bar_y + bar_h);

    couleurCourante(30, 30, 30);
    for (int v = 1; v < 5; v++) {
        int lx = bar_x + v * bar_w / 5;
        ligne(lx, bar_y, lx, bar_y + bar_h);
    }

    char buf_hp[32];
    snprintf(buf_hp, sizeof(buf_hp), "%d/%d", g_joueur.vie, JOUEUR_VIE_MAX);
    couleurCourante(255, 255, 255);
    afficheChaine(buf_hp, 11, bar_x + bar_w / 2 - 25, bar_y + 1);

    couleurCourante(255, 240, 180);
    afficheChaine("SHADOW", 13, bar_x, bar_y + bar_h + 5);

    int vies = (g_joueur.vie + 199) / 200;
    if (vies > 5) vies = 5;
    for (int i = 0; i < 5; i++) {
        int hx = bar_x + i * 22 + 11;
        int hy = bar_y + bar_h + 22;
        if (i < vies) {
            couleurCourante(220, 20, 20);
            rectangle(hx - 4, hy - 4,  hx,     hy);
            rectangle(hx,     hy - 4,  hx + 4, hy);
            rectangle(hx - 5, hy - 2,  hx - 1, hy + 2);
            rectangle(hx + 1, hy - 2,  hx + 5, hy + 2);
            rectangle(hx - 3, hy,      hx + 3, hy - 4);
            rectangle(hx - 3, hy,      hx + 3, hy + 4);
            rectangle(hx - 1, hy + 4,  hx + 1, hy + 7);
            couleurCourante(255, 100, 100);
            rectangle(hx - 3, hy - 3,  hx - 1, hy - 1);
        } else {
            couleurCourante(70, 70, 70);
            rectangle(hx - 4, hy - 4,  hx,     hy);
            rectangle(hx,     hy - 4,  hx + 4, hy);
            rectangle(hx - 5, hy - 2,  hx - 1, hy + 2);
            rectangle(hx + 1, hy - 2,  hx + 5, hy + 2);
            rectangle(hx - 3, hy,      hx + 3, hy - 4);
            rectangle(hx - 3, hy,      hx + 3, hy + 4);
            rectangle(hx - 1, hy + 4,  hx + 1, hy + 7);
        }
    }

    if (g_frames_powerup > 0 && (g_frames_powerup % 10 < 5)) {
        couleurCourante(0, 255, 150);
        epaisseurDeTrait(2);
        ligne(bar_x - 2, bar_y - 2, bar_x + bar_w + 2, bar_y - 2);
        ligne(bar_x - 2, bar_y + bar_h + 2, bar_x + bar_w + 2, bar_y + bar_h + 2);
        epaisseurDeTrait(1);
        afficheChaine("HEAL!", 14, bar_x + 80, bar_y - 20);
    }
}

void hud_afficher(void)
{
    int fw = LARGEUR_FENETRE;
    int fh = HAUTEUR_FENETRE;

    couleurCourante(0, 0, 0);
    rectangle(0, 0, fw, 42);
    couleurCourante(12, 12, 20);
    rectangle(0, 0, fw, 40);

    couleurCourante(160, 160, 200);
    afficheChaine(g_niveau.nom, 12, fw/2 - 220, 14);

    double temps_s = (g_jeu.temps_actuel - g_jeu.temps_debut_total);
    if (temps_s < 0) temps_s = 0;
    char buf_temps[32];
    int t_min = (int)temps_s / 60;
    int t_sec = (int)temps_s % 60;
    snprintf(buf_temps, sizeof(buf_temps), "%02d:%02d", t_min, t_sec);

    /* Fond pour le timer central - agrandi */
    couleurCourante(0, 0, 0);
    rectangle(fw/2 - 80, 2, fw/2 + 80, 52);
    couleurCourante(20, 20, 45);
    rectangle(fw/2 - 78, 4, fw/2 + 78, 50);

    /* Timer en grand au centre */
    couleurCourante(255, 220, 60);
    afficheChaine(buf_temps, 30, fw/2 - 72, 10);

    char buf_score[32];
    snprintf(buf_score, sizeof(buf_score), "SCORE : %d", g_jeu.score);
    couleurCourante(255, 200, 0);
    afficheChaine(buf_score, 12, fw/2 + 180, 13);

    char buf_pieces[32];
    snprintf(buf_pieces, sizeof(buf_pieces), "x%d", g_joueur.pieces);
    couleurCourante(200, 200, 0);
    afficheChaine("*", 18, 310, 10);
    afficheChaine(buf_pieces, 14, 335, 13);

    dessiner_barre_vie();
    dessiner_boutons_jeu();
}

void hud_afficher_fin_niveau(double temps_ms)
{
    int x1 = LARGEUR_FENETRE/2 - 260;
    int x2 = LARGEUR_FENETRE/2 + 260;
    int y1 = HAUTEUR_FENETRE/2 - 150;
    int y2 = HAUTEUR_FENETRE/2 + 150;

    couleurCourante(0, 0, 0);
    rectangle(x1 - 5, y1 - 5, x2 + 5, y2 + 5);
    couleurCourante(10, 15, 35);
    rectangle(x1, y1, x2, y2);

    couleurCourante(255, 215, 0);
    afficheChaine("NIVEAU TERMINE !", 26, x1 + 120, y2 - 65);

    char buf[64];
    snprintf(buf, sizeof(buf), "Temps : %.1f s", temps_ms);
    couleurCourante(220, 220, 255);
    afficheChaine(buf, 16, x1 + 170, y2 - 125);

    snprintf(buf, sizeof(buf), "Score : %d", g_jeu.score);
    afficheChaine(buf, 16, x1 + 170, y2 - 165);

    snprintf(buf, sizeof(buf), "Objets : %d", g_joueur.pieces);
    afficheChaine(buf, 16, x1 + 170, y2 - 205);

    couleurCourante(100, 255, 100);
    afficheChaine("ENTREE : niveau suivant", 13, x1 + 155, y1 + 45);
}

void hud_afficher_scores(void)
{
    int x1 = LARGEUR_FENETRE/2 - 300;
    int x2 = LARGEUR_FENETRE/2 + 300;
    int y1 = 90;
    int y2 = HAUTEUR_FENETRE - 90;

    couleurCourante(0, 0, 0);
    rectangle(x1 - 5, y1 - 5, x2 + 5, y2 + 5);
    couleurCourante(10, 10, 40);
    rectangle(x1, y1, x2, y2);

    couleurCourante(255, 215, 0);
    afficheChaine("MEILLEURS TEMPS", 24, x1 + 120, y2 - 60);

    for (int i = 0; i < nb_scores && i < MAX_SCORES; i++) {
        char buf[64];
        snprintf(buf, sizeof(buf), "%d.  %.1f s", i + 1, scores[i]);
        couleurCourante(220, 220, 255);
        afficheChaine(buf, 15, x1 + 230, y2 - 115 - i * 35);
    }

    couleurCourante(100, 255, 100);
    afficheChaine("ENTREE - Menu    ECHAP - Menu", 13, x1 + 100, y1 + 45);
}

void hud_afficher_game_over(void)
{
    int x1 = LARGEUR_FENETRE/2 - 260;
    int x2 = LARGEUR_FENETRE/2 + 260;
    int y1 = HAUTEUR_FENETRE/2 - 110;
    int y2 = HAUTEUR_FENETRE/2 + 110;

    couleurCourante(0, 0, 0);
    rectangle(x1 - 5, y1 - 5, x2 + 5, y2 + 5);
    couleurCourante(40, 0, 0);
    rectangle(x1, y1, x2, y2);

    couleurCourante(255, 60, 60);
    afficheChaine("GAME OVER", 45, x1 + 60, y2 - 80);

    couleurCourante(230, 230, 230);
    afficheChaine("ENTREE : recommencer  ECHAP : menu", 14, x1 + 10, y1 + 55);
}

static void bouton_menu(int x1, int y1, int x2, int y2, const char *texte)
{
    couleurCourante(25, 25, 25);
    rectangle(x1 + 4, y1 - 4, x2 + 4, y2 - 4);

    couleurCourante(85, 85, 90);
    rectangle(x1, y1, x2, y2);
    couleurCourante(150, 150, 155);
    rectangle(x1 + 3, y1 + 3, x2 - 3, y2 - 3);
    couleurCourante(55, 55, 60);
    rectangle(x1 + 6, y1 + 6, x2 - 6, y2 - 6);

    couleurCourante(255, 255, 255);
    int bw = x2 - x1;
    int tx = x1 + (bw - (int)tailleChaine(texte, 18)) / 2;
    afficheChaine(texte, 18, tx, y1 + 18);
}

void hud_afficher_menu(void)
{
    if (img_menu_bg) {
        int fw = LARGEUR_FENETRE;
        int fh = HAUTEUR_FENETRE;
        int bw = img_menu_bg->largeurImage;
        int bh = img_menu_bg->hauteurImage;
        for (int yy = 0; yy < fh; yy += bh)
            for (int xx = 0; xx < fw; xx += bw)
                ecrisImage(xx, yy, bw, bh, img_menu_bg->donneesRGB);
    } else {
        couleurCourante(0, 0, 20);
        rectangle(0, 0, LARGEUR_FENETRE, HAUTEUR_FENETRE);
    }

    couleurCourante(0, 0, 0);
    rectangle(453, 210, 913, 660);

    couleurCourante(255, 230, 120);
    afficheChaine("SHADOW NINJA", 34, 485, 605);
    couleurCourante(230, 230, 230);
    afficheChaine("Projet Platformer", 25, 480, 550);

    bouton_menu(533, 440, 833, 495, "JOUER");
    bouton_menu(533, 370, 833, 425, "SCORES");
    bouton_menu(533, 300, 833, 355, "QUITTER");

    couleurCourante(230, 270, 230);
    afficheChaine("ENTREE:Jouer  S:Scores  ECHAP:Quitter  F11:Plein ecran", 18, 120, 130);
    couleurCourante(180, 220, 180);
    afficheChaine("Q/D:bouger  Espace:saut  X:attaque  V:shuriken", 18, 120, 100);
}

void hud_afficher_tutoriel_choix(void)
{
    if (img_menu_bg) {
        int fw = LARGEUR_FENETRE;
        int fh = HAUTEUR_FENETRE;
        int bw = img_menu_bg->largeurImage;
        int bh = img_menu_bg->hauteurImage;
        for (int yy = 0; yy < fh; yy += bh)
            for (int xx = 0; xx < fw; xx += bw)
                ecrisImage(xx, yy, bw, bh, img_menu_bg->donneesRGB);
    } else {
        couleurCourante(0, 0, 20);
        rectangle(0, 0, LARGEUR_FENETRE, HAUTEUR_FENETRE);
    }

    couleurCourante(0, 0, 0);
    rectangle(350, 215, 1016, 560);
    couleurCourante(10, 15, 35);
    rectangle(360, 225, 1006, 550);

    couleurCourante(255, 230, 120);
    afficheChaine("BESOIN D'UN TUTORIEL ?", 28, 375, 485);

    couleurCourante(230, 230, 230);
    afficheChaine("La narratrice peut t'expliquer les controles,", 13, 405, 420);
    afficheChaine("les shurikens, les ennemis et l'objectif du niveau", 13, 355, 390);
    
    couleurCourante(40, 120, 70);
    rectangle(430, 275, 640, 345);
    couleurCourante(255, 255, 255);
    afficheChaine("OUI", 28, 505, 298);

    couleurCourante(120, 45, 45);
    rectangle(725, 275, 935, 345);
    couleurCourante(255, 255, 255);
    afficheChaine("NON", 28, 800, 298);

    couleurCourante(180, 150, 180);
    afficheChaine("Clavier : O = oui, N = non", 22, 400, 240);
}

void hud_afficher_tutoriel(void)
{
    if (img_menu_bg) {
        int fw = LARGEUR_FENETRE;
        int fh = HAUTEUR_FENETRE;
        int bw = img_menu_bg->largeurImage;
        int bh = img_menu_bg->hauteurImage;
        for (int yy = 0; yy < fh; yy += bh)
            for (int xx = 0; xx < fw; xx += bw)
                ecrisImage(xx, yy, bw, bh, img_menu_bg->donneesRGB);
    } else {
        couleurCourante(0, 0, 20);
        rectangle(0, 0, LARGEUR_FENETRE, HAUTEUR_FENETRE);
    }

    couleurCourante(0, 0, 0);
    rectangle(120, 80, 1245, 690);
    couleurCourante(8, 12, 30);
    rectangle(130, 90, 1235, 680);

    if (img_narratrice) {
        image_afficher_transparent(img_narratrice, 145, 140);
    } else {
        couleurCourante(90, 130, 255);
        rectangle(190, 235, 310, 520);
    }

    couleurCourante(255, 230, 120);
    afficheChaine("NARRATRICE - MODE TUTORIEL", 28, 430, 635);

    couleurCourante(230, 230, 255);
    afficheChaine("Bienvenue dans Shadow Ninja !", 22, 445, 578);
    afficheChaine("Objectif : traverse le niveau,", 18, 445, 545);
    afficheChaine("collecte shurikens et elimine les ennemis.", 18, 445, 515);

    couleurCourante(120, 210, 255);
    afficheChaine("CONTROLES", 24, 445, 468);

    couleurCourante(235, 235, 235);
    afficheChaine("Q / Fleche gauche  :  se deplacer a gauche", 16, 455, 432);
    afficheChaine("D / Fleche droite  :  se deplacer a droite", 16, 455, 400);
    afficheChaine("Espace / SP        :  sauter  /  double saut", 16, 455, 368);
    afficheChaine("X                  :  attaque au corps a corps", 16, 455, 336);
    afficheChaine("V                  :  lancer un shuriken", 16, 455, 304);

    couleurCourante(255, 170, 100);
    afficheChaine("Attention : les ennemis rouges tirent des shurikens !", 13, 445, 262);
    afficheChaine("Astuce : 2 shurikens ~ une attaque normale.", 13, 445, 232);

    couleurCourante(40, 120, 70);
    rectangle(460, 88, 940, 162);
    couleurCourante(255, 255, 255);
    afficheChaine("COMMENCER L'AVENTURE", 20, 490, 110);

    couleurCourante(180, 180, 180);
    afficheChaine("Appuie sur ENTREE pour commencer", 16, 480, 60);
}

void hud_liberer(void)
{
    if (img_coeur)      libereDonneesImageRGB(&img_coeur);
    if (img_menu_bg)    libereDonneesImageRGB(&img_menu_bg);
    if (img_narratrice) libereDonneesImageRGB(&img_narratrice);
    if (img_vie_cercle) libereDonneesImageRGB(&img_vie_cercle);
    if (img_logo_ninja) libereDonneesImageRGB(&img_logo_ninja);
}

void jeu_sauvegarder_score(double temps_ms)
{
    if (temps_ms <= 0.0) return;

    if (nb_scores < MAX_SCORES) {
        scores[nb_scores++] = temps_ms;
    } else if (temps_ms < scores[MAX_SCORES - 1]) {
        scores[MAX_SCORES - 1] = temps_ms;
    } else return;

    for (int i = 0; i < nb_scores - 1; i++)
        for (int j = i + 1; j < nb_scores; j++)
            if (scores[j] < scores[i]) {
                float tmp = scores[i];
                scores[i] = scores[j];
                scores[j] = tmp;
            }

    FILE *f = fopen("scores.txt", "w");
    if (f) {
        for (int i = 0; i < nb_scores; i++)
            fprintf(f, "%.3f\n", scores[i]);
        fclose(f);
    }
}