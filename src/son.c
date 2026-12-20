#include "son.h"
#include <stdlib.h>
#include <stdio.h>
#include <signal.h>
#include <sys/types.h>
#include <unistd.h>

static pid_t pid_musique = -1;

static int cooldown_attaque    = 0;
static int cooldown_saut       = 0;
static int cooldown_collecte   = 0;
static int cooldown_mort       = 0;

static void jouer_son(const char *fichier)
{
    char cmd[256];
    snprintf(cmd, sizeof(cmd),
             "aplay -q \"%s\" >/dev/null 2>&1 &", fichier);
    system(cmd);
}

static void cleanup(void)
{
    if (pid_musique > 0) {
        kill(pid_musique, SIGKILL);
        pid_musique = -1;
    }
    system("pkill -f \"aplay -q\" >/dev/null 2>&1");
}

static void signal_handler(int sig)
{
    (void)sig;
    cleanup();
    _exit(0);
}

void son_init(void)
{
    atexit(cleanup);
    signal(SIGINT,  signal_handler);
    signal(SIGTERM, signal_handler);

    pid_musique = fork();
    if (pid_musique == 0) {
        while (1) {
            system("aplay -q \"sons/Dark Samurai Mystic Music.wav\" >/dev/null 2>&1");
        }
        _exit(0);
    }
}

void son_stop_musique(void)
{
    if (pid_musique > 0) {
        kill(pid_musique, SIGKILL);
        pid_musique = -1;
    }
    system("pkill -f \"aplay -q sons/Dark\" >/dev/null 2>&1");
}

void son_jouer_attaque(void)
{
    if (cooldown_attaque > 0) return;
    cooldown_attaque = 15;
    jouer_son("sons/attaque.wav");
}

void son_jouer_saut(void)
{
    if (cooldown_saut > 0) return;
    cooldown_saut = 20;
    jouer_son("sons/saut.wav");
}

void son_jouer_collecte(void)
{
    if (cooldown_collecte > 0) return;
    cooldown_collecte = 10;
    jouer_son("sons/collecte.wav");
}

void son_jouer_star(void)
{
    jouer_son("sons/star.wav");
}

void son_jouer_mort_ennemi(void)
{
    if (cooldown_mort > 0) return;
    cooldown_mort = 20;
    jouer_son("sons/mort_ennemi.wav");
}

void son_jouer_fin_niveau(void)
{
    son_stop_musique();
    jouer_son("sons/fin_niveau.wav");
}

void son_jouer_game_over(void)
{
    son_stop_musique();
    jouer_son("sons/game_over.wav");
}

void son_jouer_victoire(void)
{
    son_stop_musique();
    jouer_son("sons/victoire.wav");
}

void son_jouer_menu(void)
{
    jouer_son("sons/menu.wav");
}

void son_jouer_btn(void)
{
    jouer_son("sons/menu_btn.wav");
}

void son_update_cooldowns(void)
{
    if (cooldown_attaque  > 0) cooldown_attaque--;
    if (cooldown_saut     > 0) cooldown_saut--;
    if (cooldown_collecte > 0) cooldown_collecte--;
    if (cooldown_mort     > 0) cooldown_mort--;
}