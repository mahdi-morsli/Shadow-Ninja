CC     = gcc
CFLAGS = -Wall -Wextra -Wno-unused-parameter -Wno-unused-result -O2
LDFLAGS = -lm -lglut -lGL -lX11

GFXLIB_DIR = gfxlib
SRC_DIR    = src

TARGET = ninja_warrior

# Objets GfxLib
GFXLIB_OBJ = GfxLib.o BmpLib.o ESLib.o ErreurLib.o OutilsLib.o \
             SocketLib.o ThreadLib.o VectorLib.o WavLib.o

# Objets du jeu
GAME_OBJ = main.o jeu.o joueur.o ennemi.o niveau.o objets.o hud.o animation.o son.o

all: $(TARGET)

# GfxLib.c inclut <glut.h> sans prefixe GL/
# On utilise -I$(GFXLIB_DIR) pour qu'il trouve gfxlib/glut.h (notre redirection)
GfxLib.o: $(GFXLIB_DIR)/GfxLib.c
	$(CC) $(CFLAGS) -I$(GFXLIB_DIR) -c $< -o $@

BmpLib.o: $(GFXLIB_DIR)/BmpLib.c
	$(CC) $(CFLAGS) -c $< -o $@

ESLib.o: $(GFXLIB_DIR)/ESLib.c
	$(CC) $(CFLAGS) -c $< -o $@

ErreurLib.o: $(GFXLIB_DIR)/ErreurLib.c
	$(CC) $(CFLAGS) -c $< -o $@

OutilsLib.o: $(GFXLIB_DIR)/OutilsLib.c
	$(CC) $(CFLAGS) -c $< -o $@

SocketLib.o: $(GFXLIB_DIR)/SocketLib.c
	$(CC) $(CFLAGS) -c $< -o $@

ThreadLib.o: $(GFXLIB_DIR)/ThreadLib.c
	$(CC) $(CFLAGS) -c $< -o $@

VectorLib.o: $(GFXLIB_DIR)/VectorLib.c
	$(CC) $(CFLAGS) -c $< -o $@

WavLib.o: $(GFXLIB_DIR)/WavLib.c
	$(CC) $(CFLAGS) -Wno-unused-result -c $< -o $@

# Compilation jeu
main.o: $(SRC_DIR)/main.c
	$(CC) $(CFLAGS) -I$(GFXLIB_DIR) -I$(SRC_DIR) -c $< -o $@

jeu.o: $(SRC_DIR)/jeu.c
	$(CC) $(CFLAGS) -I$(GFXLIB_DIR) -I$(SRC_DIR) -c $< -o $@

joueur.o: $(SRC_DIR)/joueur.c
	$(CC) $(CFLAGS) -I$(GFXLIB_DIR) -I$(SRC_DIR) -c $< -o $@

ennemi.o: $(SRC_DIR)/ennemi.c
	$(CC) $(CFLAGS) -I$(GFXLIB_DIR) -I$(SRC_DIR) -c $< -o $@

niveau.o: $(SRC_DIR)/niveau.c
	$(CC) $(CFLAGS) -I$(GFXLIB_DIR) -I$(SRC_DIR) -c $< -o $@

objets.o: $(SRC_DIR)/objets.c
	$(CC) $(CFLAGS) -I$(GFXLIB_DIR) -I$(SRC_DIR) -c $< -o $@

hud.o: $(SRC_DIR)/hud.c
	$(CC) $(CFLAGS) -I$(GFXLIB_DIR) -I$(SRC_DIR) -c $< -o $@

animation.o: $(SRC_DIR)/animation.c
	$(CC) $(CFLAGS) -I$(GFXLIB_DIR) -I$(SRC_DIR) -c $< -o $@

son.o: $(SRC_DIR)/son.c
	$(CC) $(CFLAGS) -I$(GFXLIB_DIR) -I$(SRC_DIR) -c $< -o $@

# Linkage final
$(TARGET): $(GFXLIB_OBJ) $(GAME_OBJ)
	$(CC) $^ -o $@ $(LDFLAGS)

clean:
	rm -f *.o $(TARGET)

.PHONY: all clean
