#include "GfxLib.h"
#include "ESLib.h"
#include "jeu.h"
#include "joueur.h"

/* ===================================================
   SHADOW NINJA - Projet CIN1/BIOST1 - 2026
   =================================================== */

void gestionEvenement(EvenementGfx evenement)
{
    switch (evenement)
    {
        case Initialisation:
            jeu_init();
            modePleinEcran();
            demandeTemporisation(1000 / 60); /* 60 FPS */
            break;

        case Temporisation:
            g_jeu.temps_actuel = tempsReel();
            jeu_update();
            rafraichisFenetre();
            break;

        case Affichage:
            jeu_afficher();
            break;

        case Redimensionnement:
            rafraichisFenetre();
            break;

        case Clavier: {
            char c = caractereClavier();
            jeu_gerer_clavier(c);
            /* Les flags touche_droite/gauche sont geres dans jeu_gerer_clavier */
            break;
        }

        case ClavierSpecial:
            jeu_gerer_clavier_special(toucheClavier());
            break;



        case BoutonSouris:
            if (etatBoutonSouris() == GaucheAppuye)
                jeu_gerer_souris(abscisseSouris(), ordonneeSouris());
            break;

        case Inactivite:
            /* Inactivite = plus aucune touche maintenue.
               On n'appelle PAS jeu_update() ici : Temporisation s'en charge a 60 fps.
               On ne remet pas touche_droite/gauche a false non plus : les frames_touche_*
               gerent l'expiration (seul Temporisation decremente le compteur). */
            g_jeu.temps_actuel = tempsReel();
            g_joueur.touche_course = false;
            rafraichisFenetre();
            break;

        default:
            break;
    }
}

int main(int argc, char **argv)
{
    initialiseGfx(argc, argv);
    prepareFenetreGraphique("Shadow Ninja", LARGEUR_FENETRE, HAUTEUR_FENETRE);
    lanceBoucleEvenements();
    return 0;
}
