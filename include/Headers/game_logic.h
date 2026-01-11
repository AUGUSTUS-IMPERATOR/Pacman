#ifndef GAME_LOGIC_H
#define GAME_LOGIC_H
// Inclut les bibliothèques nécessaires
#include <SDL.h>
#include <SDL_image.h>
#include <SDL_mixer.h>
#include <stdio.h>
#include <math.h>
// Constantes définissant les dimensions de la fenêtre de jeu, la taille du labyrinthe, la taille des tiles 
const int W = 725;
const int H = 680;

const int M_w = 28;
const int M_h = 31;
const int tile = 20;

const int T = 5;
const int I = 4;
const int G = 6;

// Variables suivant l'état du jeu, les scores et les vies de pacman
int pelletCount = 0;
int totalPelletCount = 294;

int pinkySpawned = 0;
int inkySpawned = 0;
int clydeSpawned = 0;

int pacmanLives = 3;

//Constante de frame delay
const int frdl = 100;

int score = 0;
const int PELLET_SCORE = 10;
const int POWER_PELLET_SCORE = 50;
const int FRIGHTENED_GHOST_SCORE = 200;
const int CHERRY_SCORE = 100;
const int STRAWBERRY_SCORE = 300;
const int ORANGE_SCORE = 500;
const int APPLE_SCORE = 700;
const int MELON_SCORE = 1000;

// Texture et rectangle pour l'écran de démarrage
SDL_Texture* startScreenTexture;
SDL_Rect startScreenRect = {0, 0, W, H};

// Flag indiquant si le jeu a commencé
int gameStarted = 0;

// Constantes de direction pour le mouvement
#define UP 0
#define DOWN 1
#define LEFT 2
#define RIGHT 3

SDL_Texture* pacmanLifeTexture;


int highScores[10];

SDL_Texture* themeTextures[4];
SDL_Texture* themePictureTexture = NULL;

// Enumération définissant différents états pour les Ghosts
enum GhostState {
    NORMAL,
    FRIGHTENED,
    EYES
};

// Structure définissant les propriétés d'un Ghost
typedef struct {
    SDL_Texture* textures[8];
    SDL_Texture* frightenedTextures[4];
    SDL_Texture* eyes[4];
    int state;
    int frightenedStartTime;
    int idleStartTime;
    int x, y;
    int direction;
} GHOSTS;

GHOSTS Blinky;
GHOSTS Pinky;
GHOSTS Inky;
GHOSTS Clyde;

// Enumération définissant différents états pour les fruits

enum FruitType {
    CHERRY,
    STRAWBERRY,
    ORANGE,
    APPLE,
    MELON
};

// Structure définissant les propriétés d'un fruit
typedef struct {
    SDL_Texture* texture;
    int x;
    int y;
    enum FruitType type;
} FRUIT;

FRUIT fruit;

// Arrays d'état initial du labyrinthe et d'état actuel du labyrinthe
int initialMazeState [31][28]= {
    {1,1,1,1, 1,1,1,1, 1,1,1,1, 1,1,1,1, 1,1,1,1, 1,1,1,1, 1,1,1,1},
    {1,I,0,0, 0,0,I,0, 0,0,0,0, I,1,1,I, 0,0,0,0, 0,I,0,0, 0,0,I,1},
    {1,0,1,1, 1,1,0,1, 1,1,1,1, 0,1,1,0, 1,1,1,1, 1,0,1,1, 1,1,0,1},
    {1,2,1,1, 1,1,0,1, 1,1,1,1, 0,1,1,0, 1,1,1,1, 1,0,1,1, 1,1,2,1},
    {1,0,1,1, 1,1,0,1, 1,1,1,1, 0,1,1,0, 1,1,1,1, 1,0,1,1, 1,1,0,1},
    {1,I,0,0, 0,0,I,0, 0,I,0,0, I,0,0,I, 0,0,I,0, 0,I,0,0, 0,0,I,1},
    {1,0,1,1, 1,1,0,1, 1,0,1,1, 1,1,1,1, 1,1,0,1, 1,0,1,1, 1,1,0,1},
    {1,0,1,1, 1,1,0,1, 1,0,1,1, 1,1,1,1, 1,1,0,1, 1,0,1,1, 1,1,0,1},
    {1,I,0,0, 0,0,I,1, 1,I,0,0, I,1,1,I, 0,0,I,1, 1,I,0,0, 0,0,I,1},
    {1,1,1,1, 1,1,0,1, 1,1,1,1, 0,1,1,0, 1,1,1,1, 1,0,1,1, 1,1,1,1},
    {3,3,3,3, 3,1,0,1, 1,1,1,1, 0,1,1,0, 1,1,1,1, 1,0,1,3, 3,3,3,3},
    {3,3,3,3, 3,1,0,1, 1,I,0,0, I,0,0,I, 0,0,I,1, 1,0,1,3, 3,3,3,3},
    {3,3,3,3, 3,1,0,1, 1,0,1,1, 1,1,G,1, 1,1,0,1, 1,0,1,3, 3,3,3,3},
    {1,1,1,1, 1,1,0,1, 1,0,1,1, 1,3,3,3, 1,1,0,1, 1,0,1,1, 1,1,1,1},
    {1,T,0,0, 0,0,I,0, 0,I,1,1, 1,3,3,3, 1,1,I,0, 0,I,0,0, 0,0,T,1},
    {1,1,1,1, 1,1,0,1, 1,0,1,1, 3,3,3,3, 1,1,0,1, 1,0,1,1, 1,1,1,1},
    {3,3,3,3, 3,1,0,1, 1,0,1,1, 1,1,1,1, 1,1,0,1, 1,0,1,3, 3,3,3,3},
    {3,3,3,3, 3,1,0,1, 1,I,0,0, 0,0,0,0, 0,0,I,1, 1,0,1,3, 3,3,3,3},
    {3,3,3,3, 3,1,0,1, 1,0,1,1, 1,1,1,1, 1,1,0,1, 1,0,1,3, 3,3,3,3},
    {1,1,1,1, 1,1,0,1, 1,0,1,1, 1,1,1,1, 1,1,0,1, 1,0,1,1, 1,1,1,1},
    {1,I,0,0, 0,0,I,0, 0,I,0,0, I,1,1,I, 0,0,I,0, 0,I,0,0, 0,0,I,1},
    {1,0,1,1, 1,1,0,1, 1,1,1,1, 0,1,1,0, 1,1,1,1, 1,0,1,1, 1,1,0,1},
    {1,2,1,1, 1,1,0,1, 1,1,1,1, 0,1,1,0, 1,1,1,1, 1,0,1,1, 1,1,2,1},
    {1,I,0,I, 1,1,I,0, 0,I,0,0, I,0,0,I, 0,0,I,0, 0,I,1,1, I,0,I,1},
    {1,1,1,0, 1,1,0,1, 1,0,1,1, 1,1,1,1, 1,1,0,1, 1,0,1,1, 0,1,1,1},
    {1,1,1,0, 1,1,0,1, 1,0,1,1, 1,1,1,1, 1,1,0,1, 1,0,1,1, 0,1,1,1},
    {1,I,0,I, 0,0,I,1, 1,I,0,0, I,1,1,I, 0,0,I,1, 1,I,0,0, I,0,I,1},
    {1,0,1,1, 1,1,1,1, 1,1,1,1, 0,1,1,0, 1,1,1,1, 1,1,1,1, 1,1,0,1},
    {1,0,1,1, 1,1,1,1, 1,1,1,1, 0,1,1,0, 1,1,1,1, 1,1,1,1, 1,1,0,1},
    {1,I,0,0, 0,0,0,0, 0,0,0,0, I,0,0,I, 0,0,0,0, 0,0,0,0, 0,0,I,1},
    {1,1,1,1, 1,1,1,1, 1,1,1,1, 1,1,1,1, 1,1,1,1, 1,1,1,1, 1,1,1,1},
};

int maze[31][28]= {
    {1,1,1,1, 1,1,1,1, 1,1,1,1, 1,1,1,1, 1,1,1,1, 1,1,1,1, 1,1,1,1},
    {1,I,0,0, 0,0,I,0, 0,0,0,0, I,1,1,I, 0,0,0,0, 0,I,0,0, 0,0,I,1},
    {1,0,1,1, 1,1,0,1, 1,1,1,1, 0,1,1,0, 1,1,1,1, 1,0,1,1, 1,1,0,1},
    {1,2,1,1, 1,1,0,1, 1,1,1,1, 0,1,1,0, 1,1,1,1, 1,0,1,1, 1,1,2,1},
    {1,0,1,1, 1,1,0,1, 1,1,1,1, 0,1,1,0, 1,1,1,1, 1,0,1,1, 1,1,0,1},
    {1,I,0,0, 0,0,I,0, 0,I,0,0, I,0,0,I, 0,0,I,0, 0,I,0,0, 0,0,I,1},
    {1,0,1,1, 1,1,0,1, 1,0,1,1, 1,1,1,1, 1,1,0,1, 1,0,1,1, 1,1,0,1},
    {1,0,1,1, 1,1,0,1, 1,0,1,1, 1,1,1,1, 1,1,0,1, 1,0,1,1, 1,1,0,1},
    {1,I,0,0, 0,0,I,1, 1,I,0,0, I,1,1,I, 0,0,I,1, 1,I,0,0, 0,0,I,1},
    {1,1,1,1, 1,1,0,1, 1,1,1,1, 0,1,1,0, 1,1,1,1, 1,0,1,1, 1,1,1,1},
    {3,3,3,3, 3,1,0,1, 1,1,1,1, 0,1,1,0, 1,1,1,1, 1,0,1,3, 3,3,3,3},
    {3,3,3,3, 3,1,0,1, 1,I,0,0, I,0,0,I, 0,0,I,1, 1,0,1,3, 3,3,3,3},
    {3,3,3,3, 3,1,0,1, 1,0,1,1, 1,1,G,1, 1,1,0,1, 1,0,1,3, 3,3,3,3},
    {1,1,1,1, 1,1,0,1, 1,0,1,1, 3,3,3,3, 1,1,0,1, 1,0,1,1, 1,1,1,1},
    {1,T,0,0, 0,0,I,0, 0,I,1,1, 3,3,3,3, 1,1,I,0, 0,I,0,0, 0,0,T,1},
    {1,1,1,1, 1,1,0,1, 1,0,1,1, 3,3,3,3, 1,1,0,1, 1,0,1,1, 1,1,1,1},
    {3,3,3,3, 3,1,0,1, 1,0,1,1, 1,1,1,1, 1,1,0,1, 1,0,1,3, 3,3,3,3},
    {3,3,3,3, 3,1,0,1, 1,I,0,0, 0,0,0,0, 0,0,I,1, 1,0,1,3, 3,3,3,3},
    {3,3,3,3, 3,1,0,1, 1,0,1,1, 1,1,1,1, 1,1,0,1, 1,0,1,3, 3,3,3,3},
    {1,1,1,1, 1,1,0,1, 1,0,1,1, 1,1,1,1, 1,1,0,1, 1,0,1,1, 1,1,1,1},
    {1,I,0,0, 0,0,I,0, 0,I,0,0, I,1,1,I, 0,0,I,0, 0,I,0,0, 0,0,I,1},
    {1,0,1,1, 1,1,0,1, 1,1,1,1, 0,1,1,0, 1,1,1,1, 1,0,1,1, 1,1,0,1},
    {1,2,1,1, 1,1,0,1, 1,1,1,1, 0,1,1,0, 1,1,1,1, 1,0,1,1, 1,1,2,1},
    {1,I,0,I, 1,1,I,0, 0,I,0,0, I,0,0,I, 0,0,I,0, 0,I,1,1, I,0,I,1},
    {1,1,1,0, 1,1,0,1, 1,0,1,1, 1,1,1,1, 1,1,0,1, 1,0,1,1, 0,1,1,1},
    {1,1,1,0, 1,1,0,1, 1,0,1,1, 1,1,1,1, 1,1,0,1, 1,0,1,1, 0,1,1,1},
    {1,I,0,I, 0,0,I,1, 1,I,0,0, I,1,1,I, 0,0,I,1, 1,I,0,0, I,0,I,1},
    {1,0,1,1, 1,1,1,1, 1,1,1,1, 0,1,1,0, 1,1,1,1, 1,1,1,1, 1,1,0,1},
    {1,0,1,1, 1,1,1,1, 1,1,1,1, 0,1,1,0, 1,1,1,1, 1,1,1,1, 1,1,0,1},
    {1,I,0,0, 0,0,0,0, 0,0,0,0, I,0,0,I, 0,0,0,0, 0,0,0,0, 0,0,I,1},
    {1,1,1,1, 1,1,1,1, 1,1,1,1, 1,1,1,1, 1,1,1,1, 1,1,1,1, 1,1,1,1},
};

// Texture pour le render du labyrinthe
SDL_Texture* mazeTexture;

// Constantes pour identifier les Pellets et de Power Pellets
const int PELLET = 0;
const int POWER_PELLET = 2;

// Fonction pour dessiner des pellets 
void drawPellets(SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

    for (int y = 0; y < M_h; ++y) {
        for (int x = 0; x < M_w; ++x) {
            if (maze[y][x] == PELLET || maze[y][x] == T || maze[y][x] == I) {
                SDL_Rect pelletRect = {x * tile + tile / 2 - 2, y * tile + tile / 2 - 2, 4, 4};
                SDL_RenderFillRect(renderer, &pelletRect);
            } else if (maze[y][x] == POWER_PELLET) {
                int centerX = x * tile + tile / 2;
                int centerY = y * tile + tile / 2;
                for (int i = centerX - 8; i <= centerX + 8; ++i) {
                    for (int j = centerY - 8; j <= centerY + 8; ++j) {
                        if ((i - centerX) * (i - centerX) + (j - centerY) * (j - centerY) <= 8 * 8) {
                            SDL_RenderDrawPoint(renderer, i, j);
                        }
                    }
                }
            }
        }
    }
}

// Fonction pour vérifier si une position donnée contient un pellet
int isPellet(int x, int y) {
    return maze[y][x] == PELLET || maze[y][x] == I || maze[y][x] == T;
}
// Fonction pour vérifier si une position donnée contient un Power pellet
int isPowerPellet(int x, int y) {
    return maze[y][x] == POWER_PELLET;
}
// Fonction pour gérer la consommation d'un pellet 
void eatPellet(int x, int y) {
    maze[y][x] = 3;
    pelletCount++;
    score += PELLET_SCORE;
}
// Fonction pour gérer la consommation d'un Power pellet 
void eatPowerPellet(int x, int y) {
    maze[y][x] = 3;
    Blinky.state = FRIGHTENED;
    Pinky.state = FRIGHTENED;
    Inky.state = FRIGHTENED;
    Clyde.state = FRIGHTENED;

    Blinky.frightenedStartTime = SDL_GetTicks();
    Pinky.frightenedStartTime = SDL_GetTicks();
    Inky.frightenedStartTime = SDL_GetTicks();
    Clyde.frightenedStartTime = SDL_GetTicks();
    
    score += POWER_PELLET_SCORE;
}

// Fonction pour initialiser Fruit
void initFruit(SDL_Renderer* renderer) {
    int currentFruitType = 0;
    fruit.type = (enum FruitType)currentFruitType;
    currentFruitType = (currentFruitType + 1) % 5;

    fruit.x = 14 * tile;
    fruit.y = 5 * tile;

    const char* fruitFilenames[] = {
        "cherry.png",
        "strawberry.png",
        "orange.png",
        "apple.png",
        "melon.png"
    };
    // Charger la texture du type de fruit actuel
    fruit.texture = IMG_LoadTexture(renderer, fruitFilenames[fruit.type]);
}

// Fonction pour vérifier si Pac-Man est entré en collision avec le fruit et mettre à jour le score 
void checkFruitCollision(SDL_Rect* pacmanRect) {
    SDL_Rect fruitRect = {fruit.x, fruit.y, 30, 30};

    if (SDL_HasIntersection(pacmanRect, &fruitRect)) {
        switch (fruit.type) {
            case CHERRY:
                score += CHERRY_SCORE;
                break;
            case STRAWBERRY:
                score += STRAWBERRY_SCORE;
                break;
            case ORANGE:
                score += ORANGE_SCORE;
                break;
            case APPLE:
                score += APPLE_SCORE;
                break;
            case MELON:
                score += MELON_SCORE;
                break;
        }
        fruit.type = -1;
    }
}
// Fonction pour vérifier si une position donnée est dans les limites du labyrinthe
int iswall(int x, int y) {
    if (x >= 0 && x < M_w && y >= 0 && y < M_h) {
        return maze[y][x];
    } else {
        return 1;
    }
}
// Fonction pour render le labyrinthe sur le moteur de rendu
void MAZE(SDL_Renderer* renderer) {
    SDL_Rect mazeRect = {0, 0, 28 * tile, 31 * tile};
    SDL_RenderCopy(renderer, mazeTexture, NULL, &mazeRect);
    drawPellets(renderer);
    if (fruit.type != -1) {
        SDL_Rect fruitRect = {fruit.x, fruit.y, 30, 30};
        SDL_RenderCopy(renderer, fruit.texture, NULL, &fruitRect);
    }
}
// Fonction pour charger l'image du labyrinthe depuis un fichier et créer une texture
int loadMazeImage(SDL_Renderer* renderer) {
    SDL_Surface* mazeSurface = IMG_Load("maze1.png");
    mazeTexture = SDL_CreateTextureFromSurface(renderer, mazeSurface);
    SDL_FreeSurface(mazeSurface);
    return 1;
}

// Fonction pour initialiser les Ghosts avec leurs textures et positions de départ selon le choix de dossier par l'utilisateur
void initGhosts(SDL_Renderer* renderer, int selectedFolder) {
    // Tableau de noms de dossiers pour différents types de Ghosts
    const char* ghostFolders[] = {"ghosts/normal", "ghosts/moroccan", "ghosts/evil", "ghosts/turtle"};
    
    // Tableau de directions pour Blinky
    const char* blinkyDirections[] = {"u", "d", "l", "r"};
    
    
    for (int i = 0; i < 8; ++i) {
        char filename[50];
        sprintf(filename, "%s/blinky_%s%d.png", ghostFolders[selectedFolder - 1], blinkyDirections[i / 2], (i % 2) + 1);
        Blinky.textures[i] = IMG_LoadTexture(renderer, filename);
    }
    
    // Initialiser Blinky
    Blinky.x = 9 * tile;
    Blinky.y = 14 * tile;
    Blinky.direction = RIGHT;
    
    //meme pour les autres ghosts
    for (int i = 0; i < 8; ++i) {
        char filename[50];
        sprintf(filename, "%s/pinky_%s%d.png", ghostFolders[selectedFolder - 1], blinkyDirections[i / 2], (i % 2) + 1);
        Pinky.textures[i] = IMG_LoadTexture(renderer, filename);
    }
    Pinky.x = 12 * tile;
    Pinky.y = 14 * tile;
    Pinky.direction = RIGHT;

    for (int i = 0; i < 8; ++i) {
        char filename[50];
        sprintf(filename, "%s/inky_%s%d.png", ghostFolders[selectedFolder - 1], blinkyDirections[i / 2], (i % 2) + 1);
        Inky.textures[i] = IMG_LoadTexture(renderer, filename);
    }
    Inky.x = 13 * tile;
    Inky.y = 14 * tile;
    Inky.direction = RIGHT;

    for (int i = 0; i < 8; ++i) {
        char filename[50];
        sprintf(filename, "%s/clyde_%s%d.png", ghostFolders[selectedFolder - 1], blinkyDirections[i / 2], (i % 2) + 1);
        Clyde.textures[i] = IMG_LoadTexture(renderer, filename);
    }
    Clyde.x = 14 * tile;
    Clyde.y = 15 * tile;
    Clyde.direction = RIGHT;

    //Initialiser les textures FRIGHTENED et EYES pour tous les fantômes
    for (int i = 0; i < 4; ++i) {
        char frightenedFilename[50];
        sprintf(frightenedFilename, "%s/frightened_%d.png", ghostFolders[selectedFolder - 1], i + 1);
        Blinky.frightenedTextures[i] = IMG_LoadTexture(renderer, frightenedFilename);
        Pinky.frightenedTextures[i] = IMG_LoadTexture(renderer, frightenedFilename);
        Inky.frightenedTextures[i] = IMG_LoadTexture(renderer, frightenedFilename);
        Clyde.frightenedTextures[i] = IMG_LoadTexture(renderer, frightenedFilename);
    }
    for (int i = 0; i < 4; ++i) {
        char eyesFilename[50];
        sprintf(eyesFilename, "%s/eyes_%c.png", ghostFolders[selectedFolder - 1], "udlr"[i]);
        Blinky.eyes[i] = IMG_LoadTexture(renderer, eyesFilename);
        Pinky.eyes[i] = IMG_LoadTexture(renderer, eyesFilename);
        Inky.eyes[i] = IMG_LoadTexture(renderer, eyesFilename);
        Clyde.eyes[i] = IMG_LoadTexture(renderer, eyesFilename);
    }
}

// Fonction pour render un Ghost
void drawGhost(GHOSTS* Ghost, SDL_Renderer* renderer) {
    int frameIndex = (SDL_GetTicks() / 200) % 2;
    int direct = Ghost->direction * 2;

    SDL_Rect ghostRect = {Ghost->x, Ghost->y, 35, 35};

    if (Ghost->state == FRIGHTENED) {
        int frightenedFrameIndex = (SDL_GetTicks() / 200) % 4;
        SDL_Texture* frightenedTexture = Ghost->frightenedTextures[frightenedFrameIndex];
        SDL_RenderCopy(renderer, frightenedTexture, NULL, &ghostRect);
    } else if (Ghost->state == EYES) {
        int eyeIndex = Ghost->direction;
        SDL_Texture* eyeTexture = Ghost->eyes[eyeIndex];
        SDL_RenderCopy(renderer, eyeTexture, NULL, &ghostRect);
    } else {
        SDL_Texture* currentTexture = Ghost->textures[direct + frameIndex];
        SDL_RenderCopy(renderer, currentTexture, NULL, &ghostRect);
    }
}

// Fonction pour déplacer un Ghost en fonction de sa direction actuelle
void moveGhost(GHOSTS* Ghost, int lastDirection) {
    int new_x = Ghost->x;
    int new_y = Ghost->y;
    const int ghost_speed = 20;
    if (Ghost->direction == (lastDirection + 2) % 4) {
        Ghost->direction = rand() % 4;
    }

    switch (Ghost->direction) {
        case UP:
            new_y -= ghost_speed;
            break;
        case DOWN:
            new_y += ghost_speed;
            break;
        case LEFT:
            new_x -= ghost_speed;
            break;
        case RIGHT:
            new_x += ghost_speed;
            break;
    }

    if (new_x >= 0 && new_x < W && new_y >= 0 && new_y < H) {
        if (maze[new_y / tile][new_x / tile] != 1) {
            Ghost->x = new_x;
            Ghost->y = new_y;
        } else {
            Ghost->direction = rand() % 4;
        }
    } else {
        Ghost->direction = rand() % 4;
    }
}

// Mettre à jour la position de Blinky en fonction de la position de Pac-Man
void updateBlinkyPosition(GHOSTS* Ghost, SDL_Rect* pacmanRect) {
    int targetX = pacmanRect->x;
    int targetY = pacmanRect->y;
    // Détermine la direction en fonction des positions relatives de Pac-Man et Blinky
    if (targetY < Ghost->y) {
        Ghost->direction = UP;
    } else if (targetY > Ghost->y) {
        Ghost->direction = DOWN;
    }
    if (targetX < Ghost->x) {
        Ghost->direction = LEFT;
    } else if (targetX > Ghost->x) {
        Ghost->direction = RIGHT;
    }
    // Déplace Blinky dans la direction déterminée
    moveGhost(Ghost, LEFT);
}

// Mettre à jour la position de Pinky en fonction de la position et de la direction de Pac-Man
void updatePinkyPosition(GHOSTS* Ghost, SDL_Rect* pacmanRect, int pacmanDirection) {
    int targetX = pacmanRect->x;
    int targetY = pacmanRect->y;
    // Ajuste la position cible en fonction de la direction de Pac-Man
    if (pacmanDirection == UP) {
        targetY -= 4 * tile;
    } else if (pacmanDirection == DOWN) {
        targetY  += 4 * tile;
    } else if (pacmanDirection == LEFT) {
        targetX -= 4 * tile;
    } else if (pacmanDirection == RIGHT) {
        targetX += 4 * tile;
    }
    // Détermine la direction en fonction de la position cible ajustée
    if (targetX < Ghost->x) {
        Ghost->direction = LEFT;
    } else if (targetX > Ghost->x) {
        Ghost->direction = RIGHT;
    } else if (targetY < Ghost->y) {
        Ghost->direction = UP;
    } else if (targetY > Ghost->y) {
        Ghost->direction = DOWN;
    }
    // Déplace Pinky dans la direction déterminée
    moveGhost(Ghost, DOWN);
}

// Mettre à jour la position d'Inky en fonction de la position de Pac-Man et de la position de Blinky
void updateInkyPosition(GHOSTS* Ghost, SDL_Rect* pacmanRect, GHOSTS* Blinky) {
    int targetX = 2 * pacmanRect->x - Blinky->x;
    int targetY = 2 * pacmanRect->y - Blinky->y;
    // Détermine la direction en fonction de la position cible ajustée
    if (targetX < Ghost->x) {
        Ghost->direction = LEFT;
    } else if (targetX > Ghost->x) {
        Ghost->direction = RIGHT;
    } else if (targetY < Ghost->y) {
        Ghost->direction = UP;
    } else if (targetY > Ghost->y) {
        Ghost->direction = DOWN;
    }
    // Déplace Inky dans la direction déterminée
    moveGhost(Ghost, DOWN);
}

// Mettre à jour la position de Clyde en fonction de la position de Pac-Man
void updateClydePosition(GHOSTS* Ghost, SDL_Rect* pacmanRect) {
    int distance = sqrt(pow((pacmanRect->x - Ghost->x) / tile, 2) + pow((pacmanRect->y - Ghost->y) / tile, 2));
    
    // Détermine la direction en fonction de la distance de Pac-Man
    if (distance > 20) {
        if (pacmanRect->x / tile < Ghost->x) {
            Ghost->direction = LEFT;
        } else if (pacmanRect->x / tile > Ghost->x) {
            Ghost->direction = RIGHT;
        } else if (pacmanRect->y / tile < Ghost->y) {
            Ghost->direction = UP;
        } else if (pacmanRect->y / tile > Ghost->y) {
            Ghost->direction = DOWN;
        }
    } else {
        Ghost->direction = RIGHT;
    }
    
    // Move Clyde in the determined direction
    moveGhost(Ghost, DOWN);
}

// Mise à jour de la position d'un Ghost en fonction
void updateGhostPosition(GHOSTS* Ghost, SDL_Rect* pacmanRect, int pacmanDirection) {
    int currentTileX = Ghost->x / tile;
    int currentTileY = Ghost->y / tile;

    // transforme un Ghost FRIGHTENED en Ghost NORMAL après 6 secondes
    if (Ghost->state == FRIGHTENED && (SDL_GetTicks() - Ghost->frightenedStartTime) > 6000) {
        Ghost->state = NORMAL;
    }

    int lastDirection = Ghost->direction;
    int new_x = Ghost->x;
    int new_y = Ghost->y;

    // Faites apparaître Pinky, Inky et Clyde à l'extérieur de la "Ghost House" lorsque certains nombres de pellets sont atteints
    if (pinkySpawned == 0 && (pelletCount >= 15)) {
        Pinky.x = 10 * tile;
        Pinky.y = 12 * tile;
        pinkySpawned = 1;
        moveGhost(&Pinky, DOWN);
    }

    if (inkySpawned == 0 && (pelletCount >= 30)) {
        Inky.x = 10 * tile;
        Inky.y = 12 * tile;
        inkySpawned = 1;
        moveGhost(&Inky, DOWN);
    }

    if (clydeSpawned == 0 && (pelletCount >= 74)) {
        Clyde.x = 10 * tile;
        Clyde.y = 12 * tile;
        clydeSpawned = 1;
        moveGhost(&Clyde, DOWN);
    }

    // Gère les états EFFRAYÉ et YEUX séparément
    if (Ghost->state == FRIGHTENED) {
        // Déplacez FIGHTENED Ghost au hasard
        if (new_x >= 0 && new_x < W && new_y >= 0 && new_y < H) {
            if (maze[new_y / tile][new_x / tile] != 1) {
                Ghost->x = new_x;
                Ghost->y = new_y;
            } else {
                Ghost->direction = rand() % 4;
            }
        } else {
            Ghost->direction = rand() % 4;
        }
    } else if (Ghost->state == EYES){
        // Déplace EYES Ghost vers son point de Spawn
        if (currentTileX == 13 && currentTileY == 12) {
            Ghost->state = NORMAL;
            Ghost->x = 13 * tile;
            Ghost->y = 12 * tile;
            Ghost->direction = UP; 
            Ghost->frightenedStartTime = 0;
            Ghost->idleStartTime = 0;
        } else {
            int targetX = 13 * tile;
            int targetY = 12 * tile;

            int deltaX = targetX - Ghost->x;
            int deltaY = targetY - Ghost->y;

            double distance = sqrt(deltaX * deltaX + deltaY * deltaY);

            double dirX = deltaX / distance;
            double dirY = deltaY / distance;
            double speed = 10;

            if (distance <= speed) {
                Ghost->x = targetX;
                Ghost->y = targetY;
            } else {
                Ghost->x += (int)(speed * dirX);
                Ghost->y += (int)(speed * dirY);
            }
        }
    }

    //Tunnel effect
    if (currentTileX == 1 && currentTileY == 14) {
        Ghost->x = 26 * tile;
    }

    else if (currentTileX == 26 && currentTileY == 14) {
        Ghost->x = 1 * tile;
    }
    if (maze[currentTileY][currentTileX] == G) {
        Ghost->state = NORMAL;
        Ghost->frightenedStartTime = SDL_GetTicks();
        Ghost->idleStartTime = SDL_GetTicks();
        if (Ghost->idleStartTime > 2000)
        {
            Ghost->x = 9 * tile;
            Ghost->y = 12 * tile;
        }
        
    } else {
        if (Ghost->state == NORMAL && Ghost->idleStartTime > 0) {
            if (SDL_GetTicks() - Ghost->idleStartTime >= 2000) {
                Ghost->idleStartTime = 0;
            }
        }//si le Ghost est normal
        if (maze[currentTileY][currentTileX] == I) {
            if (Ghost == &Blinky) {
                updateBlinkyPosition(Ghost, pacmanRect);
            } else if (Ghost == &Pinky) {
                updatePinkyPosition(Ghost, pacmanRect, pacmanDirection);
            } else if (Ghost == &Inky) {
                updateInkyPosition(Ghost, pacmanRect, &Blinky);
            } else if (Ghost == &Clyde) {
                updateClydePosition(Ghost, pacmanRect);
            }
        }
        moveGhost(Ghost, lastDirection);
    }
}
// verifier de collision entre Pac-Man et un Ghost
int checkCollision(SDL_Rect* pacmanRect, GHOSTS* Ghost) {
    SDL_Rect ghostRect = {Ghost->x, Ghost->y, 40, 40};
    //Si le Ghost est dans une etat FRIGHTENED en le change en etat EYES
    if (SDL_HasIntersection(pacmanRect, &ghostRect)) {
        if (Ghost->state == FRIGHTENED) {
            Ghost->state = EYES;
        }
        return 1;
    }

    return 0;
}

// Charge les textures de mort de Pac-Man
SDL_Texture* pacDeath[12];
int loadPacDeathTextures(SDL_Renderer* renderer) {
    for (int i = 0; i < 12; ++i) {
        char filename[50];
        sprintf(filename, "pacdeath_%d.png", i + 1);
        pacDeath[i] = IMG_LoadTexture(renderer, filename);
    }
    return 0;
}

// Réinitialise l'état du jeu
void resetGame(SDL_Rect* pacrect, GHOSTS* Ghosts, SDL_Renderer* renderer, int selectedFolder) {
    pelletCount = 0;
    pinkySpawned = 0;
    inkySpawned = 0;
    clydeSpawned = 0;

    // Définir la position initiale de Pac-Man
    pacrect->x = 13 * tile;
    pacrect->y = 24 * tile;

    // Initialiser les Ghosts
    initGhosts(renderer, selectedFolder);

    // Réinitialise l'état du labyrinthe en le remplissant depuis InitialMazeState
    for (int y = 0; y < M_h; ++y) {
        for (int x = 0; x < M_w; ++x) {
            maze[y][x] = initialMazeState[y][x];
        }
    }
    SDL_Delay(1000);

    // Initialize fruit
    initFruit(renderer);
}

#endif // GAME_LOGIC_H
