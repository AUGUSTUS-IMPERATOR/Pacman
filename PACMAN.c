#include <SDL.h>
#include <SDL_image.h>
#include <SDL_ttf.h>
#include <SDL_mixer.h>
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#include "game_logic.h"
#include "score.h"

// Fonction pour afficher l'image du thème en fonction du dossier sélectionné
void displayThemePicture(SDL_Renderer* renderer, int selectedFolder) {
    char picturePath[50];
    const char* folderNames[] = {"normal", "moroccan", "evil", "turtle"};
    snprintf(picturePath, sizeof(picturePath), "pacman_%s.png", folderNames[selectedFolder - 1]);
    SDL_Surface* themePictureSurface = IMG_Load(picturePath);
    themePictureTexture = SDL_CreateTextureFromSurface(renderer, themePictureSurface);
    SDL_FreeSurface(themePictureSurface);

    SDL_RenderClear(renderer);
    
    SDL_Rect pictureRect = {0, 0, W, H - 30};
    SDL_RenderCopy(renderer, themePictureTexture, NULL, &pictureRect);
    TTF_Font* font = TTF_OpenFont("ARCADE.ttf", 18);
    SDL_Color textColor = {255, 255, 255};
    char enterText[] = "Click Enter";
    SDL_Surface* enterSurface = TTF_RenderText_Solid(font, enterText, textColor);
    SDL_Texture* enterTexture = SDL_CreateTextureFromSurface(renderer, enterSurface);
    SDL_Rect enterRect = {W / 2 - 60, H - 30, 120, 30};
    SDL_RenderCopy(renderer, enterTexture, NULL, &enterRect);

    SDL_RenderPresent(renderer);
    SDL_Delay(2000);
    SDL_DestroyTexture(themePictureTexture);
    SDL_DestroyTexture(enterTexture);
    TTF_CloseFont(font);
}
int main(int argc, char* args[]) {
    SDL_Window* window = SDL_CreateWindow("PACMAN", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, W, H, SDL_WINDOW_SHOWN);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    
    // Textures Pacman pour différentes directions: l pour left; r pour right; d pour down; u pour up
    SDL_Texture* pac_l[2];
    SDL_Texture* pac_r[2];
    SDL_Texture* pac_u[2];
    SDL_Texture* pac_d[2];
    
    // Textures Pacman pour chaque direction
    pac_l[0] = IMG_LoadTexture(renderer, "pac_l1.png");
    pac_l[1] = IMG_LoadTexture(renderer, "pac_l2.png");
    pac_r[0] = IMG_LoadTexture(renderer, "pac_r1.png");
    pac_r[1] = IMG_LoadTexture(renderer, "pac_r2.png");
    pac_u[0] = IMG_LoadTexture(renderer, "pac_u1.png");
    pac_u[1] = IMG_LoadTexture(renderer, "pac_u2.png");
    pac_d[0] = IMG_LoadTexture(renderer, "pac_d1.png");
    pac_d[1] = IMG_LoadTexture(renderer, "pac_d2.png");

    loadPacDeathTextures(renderer);
    SDL_Surface* pacmanLifeSurface = IMG_Load("pacman.png");
    pacmanLifeTexture = SDL_CreateTextureFromSurface(renderer, pacmanLifeSurface);
    SDL_FreeSurface(pacmanLifeSurface);

    // Charge les polices et configure les textures liees a la partition
    TTF_Init();
    TTF_Font* font;
    SDL_Texture* scoreTexture;
    font = TTF_OpenFont("DePixelBreitFett.ttf", 24);
    SDL_Color textColor = {255, 255, 255};
    SDL_Event e;

    // Initialiser les variables du jeu
    int quit = 0;
    int fr = 0;
    SDL_Rect pacRect = {13 * tile, 23 * tile, 28, 28};
    int speed = 20;
    int direc = 0;
    int frstr;

    SDL_Rect scoreRect = {28 * tile + 10, 10, 100, 30};
    SDL_Rect highScoreRect = {28 * tile + 10, 50, 150, 30};

    // Charge la texture de l'écran de démarrage et configure le dossier sélectionné
    startScreenTexture = IMG_LoadTexture(renderer, "Start_screen.png");
    int selectedFolder = 0;

    // Initialiser l'audio SDL et les sons du jeu
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
        printf("SDL_mixer could not initialize! SDL_mixer Error: %s\n", Mix_GetError());
        return 1;
    }

    Mix_Chunk* gameStartSound = Mix_LoadWAV("game_start.wav");
    Mix_Chunk* sirenSound = Mix_LoadWAV("siren.wav");
    Mix_Chunk* powerPelletSound = Mix_LoadWAV("power_pellet.wav");
    Mix_Chunk* deathSound = Mix_LoadWAV("death.wav");
    Mix_Chunk* eatGhostSound = Mix_LoadWAV("eat_ghost.wav");
    Mix_Chunk* pelletSound = Mix_LoadWAV("munch.wav");

    // Vérifiez si les sons ont été chargés avec succès
    if (!gameStartSound || !sirenSound || !powerPelletSound || !deathSound || !eatGhostSound) {
        printf(" %s\n", Mix_GetError());
        return 1;
    }

    loadHighScores();
    loadMazeImage(renderer);
    
    int lastSirenTime = 0;
    int sirenInterval = 1550;

    int pacmanLives = 3;
    while (!quit && pacmanLives > 0) {
        int currentTicks = SDL_GetTicks();
        // Vérifie si le jeu a démarré
        if (!gameStarted) {
            // Render start screen et menu
            SDL_RenderCopy(renderer, startScreenTexture, NULL, &startScreenRect);
            TTF_Font* menuFont = TTF_OpenFont("ARCO.ttf", 24);
            SDL_Color menuTextColor = {255, 255, 255};

            char menuText[4][50];
            strcpy(menuText[0], "1. Normal");
            strcpy(menuText[1], "2. Moroccan");
            strcpy(menuText[2], "3. Evil");
            strcpy(menuText[3], "4. Turtle");

            SDL_Rect menuRect = {0, H - 40, W, 30};

            int textWidth = W - 20;
            char concatenatedMenu[200];
            snprintf(concatenatedMenu, sizeof(concatenatedMenu), "%s   %s   %s   %s", menuText[0], menuText[1], menuText[2], menuText[3]);

            SDL_Surface* menuSurface = TTF_RenderText_Solid(menuFont, concatenatedMenu, menuTextColor);
            SDL_Texture* menuTexture = SDL_CreateTextureFromSurface(renderer, menuSurface);
            int adjustedWidth = textWidth < W ? textWidth : W;

            SDL_Rect menuTextRect = {W / 2 - adjustedWidth / 2, menuRect.y, adjustedWidth, menuRect.h}; 
            SDL_RenderCopy(renderer, menuTexture, NULL, &menuTextRect);
            SDL_DestroyTexture(menuTexture);
            SDL_FreeSurface(menuSurface);

            SDL_RenderPresent(renderer);

            // Traiter les events pour la sélection de menu
            while (SDL_PollEvent(&e) != 0) {
                if (e.type == SDL_QUIT) {
                    quit = 1;
                } else if (e.type == SDL_KEYDOWN) {
                    switch (e.key.keysym.sym) {
                        case SDLK_ESCAPE:
                            quit = 1;
                            break;
                        case SDLK_1:
                            selectedFolder = 1;
                            displayThemePicture(renderer,selectedFolder);
                            break;
                        case SDLK_2:
                            selectedFolder = 2;
                            displayThemePicture(renderer,selectedFolder);
                            break;
                        case SDLK_3:
                            selectedFolder = 3;
                            displayThemePicture(renderer,selectedFolder);
                            break;
                        case SDLK_4:
                            selectedFolder = 4;
                            displayThemePicture(renderer,selectedFolder);
                            break;
                        case SDLK_RETURN:
                            gameStarted = 1;
                            initGhosts(renderer, selectedFolder);
                            SDL_DestroyTexture(startScreenTexture);
                            SDL_RenderClear(renderer);
                            Mix_PlayChannel(-1, gameStartSound, 0);
                            break;
                    }
                }
            }

            SDL_Delay(100);
            continue;
        }

        frstr = SDL_GetTicks();

        // Joue le son de la sirène à intervalles réguliers
        if (currentTicks - lastSirenTime >= sirenInterval) {
            Mix_PlayChannel(-1, sirenSound, 0);
            lastSirenTime = currentTicks;
        }

        // Traiter les events pour l'input de l'utilisateur
        while (SDL_PollEvent(&e) != 0) {
            if (e.type == SDL_QUIT) {
                quit = 1;
            } else if (e.type == SDL_KEYDOWN) {
                switch (e.key.keysym.sym) {
                    case SDLK_ESCAPE:
                        quit = 1;
                    case SDLK_LEFT:
                        direc = 0;
                        break;
                    case SDLK_RIGHT:
                        direc = 1;
                        break;
                    case SDLK_UP:
                        direc = 2;
                        break;
                    case SDLK_DOWN:
                        direc = 3;
                        break;
                }
            }
        }
        // Déplacez Pac Man en fonction des input de l'utilisateur et vérifiez les collisions
        int X = pacRect.x;
        int Y = pacRect.y;

        switch (direc) {
            case 0:
                X -= speed;
                break;
            case 1:
                X += speed;
                break;
            case 2:
                Y -= speed;
                break;
            case 3:
                Y += speed;
                break;
        }
        // Vérifiez si la position suivante de Pacman (X, Y) est valide
        if (iswall(X / tile, Y / tile) == 0 || iswall(X / tile, Y / tile) == 2 || iswall(X / tile, Y / tile) == 0 || iswall(X / tile, Y / tile) == 3 || iswall(X / tile, Y / tile) == I || iswall(X / tile, Y / tile) == T){
            // Met à jour la position de Pacman s'il n'y a pas de collision avec des murs ou des objets
            pacRect.x = X;
            pacRect.y = Y;
            
            // Tunnel effect
            if (X / tile == 1 && Y / tile == 14) {
                pacRect.x = 26 * tile;
            } else if (X / tile == 26 && Y / tile == 14) {
                pacRect.x = 1 * tile;
            }
            // Vérifie les collisions avec les Ghosts
            if (checkCollision(&pacRect, &Blinky) || checkCollision(&pacRect, &Pinky) ||
                checkCollision(&pacRect, &Inky) || checkCollision(&pacRect, &Clyde)) {
                GHOSTS* collidedGhost = NULL;
                // Identifier le ghost entré en collision
                if (checkCollision(&pacRect, &Blinky)) {
                    collidedGhost = &Blinky;
                } else if (checkCollision(&pacRect, &Pinky)) {
                    collidedGhost = &Pinky;
                } else if (checkCollision(&pacRect, &Inky)) {
                    collidedGhost = &Inky;
                } else if (checkCollision(&pacRect, &Clyde)) {
                    collidedGhost = &Clyde;
                }
                // Gérer les effets des collisions selon l'etat du Ghost 
                if (collidedGhost != NULL) {
                    if (collidedGhost->state == FRIGHTENED || collidedGhost->state == EYES) {
                        // Pacman mange un Ghost dans l'etat FRIGHTENED, augmente le score et joue du son eatGhostSound
                        score += FRIGHTENED_GHOST_SCORE;
                        Mix_PlayChannel(-1, eatGhostSound, 0);
                        
                    } else {
                        // Pacman entre en collision avec un Ghost dans l'etat NORMAL, déclenche une animation et un son de mort
                        Mix_PlayChannel(-1, deathSound, 0);
                        for (int i = 0; i < 12; ++i) {
                            MAZE(renderer);
                            drawGhost(&Blinky, renderer);
                            drawGhost(&Pinky, renderer);
                            drawGhost(&Inky, renderer);
                            drawGhost(&Clyde, renderer);
                            SDL_RenderCopy(renderer, pacDeath[i], NULL, &pacRect);
                            SDL_RenderPresent(renderer);
                            SDL_Delay(100);
                        }
                        // Réduisez les vies de Pac Man et réinitialisez le jeu s'il reste des vies
                        pacmanLives--;
                        if (pacmanLives > 0) {
                            pacRect.x = 13 * tile;
                            pacRect.y = 23 * tile;
                            initGhosts(renderer,selectedFolder);
                        } else {
                            printf("Game Over!\n");
                            quit = 1;
                        }
                    }
                }
            }
        }
        // Vérifiez si tous les pellets ont été mangés, déclenchant une réinitialisation du jeu et une mise à jour des meilleurs scores
        if (pelletCount == totalPelletCount) {
            updateHighScores(score);
            renderHighScores(renderer, font, highScoreRect);
            resetGame(&pacRect, &Blinky, renderer,selectedFolder);
        }
        // Mise à jour des positions de chaque Ghost
        updateGhostPosition(&Blinky, &pacRect, direc);
        updateGhostPosition(&Pinky, &pacRect, direc);
        updateGhostPosition(&Inky, &pacRect, direc);
        updateGhostPosition(&Clyde, &pacRect, direc);
        // Vérifiez les collisions avec les fruits et mettez à jour le labyrinthe
        checkFruitCollision(&pacRect);
        MAZE(renderer);
        // Détermine la texture Pacman actuelle en fonction de sa direction
        SDL_Texture* frcurr = NULL;
        switch (direc) {
            case 0:
                frcurr = pac_l[fr];
                break;
            case 1:
                frcurr = pac_r[fr];
                break;
            case 2:
                frcurr = pac_u[fr];
                break;
            case 3:
                frcurr = pac_d[fr];
                break;
        }
        // Vérifier les collisions de pellets et de Power pellets et jouer les sons correspondants
        if (isPellet(pacRect.x / tile, pacRect.y / tile)) {
            eatPellet(pacRect.x / tile, pacRect.y / tile);
            int channel = Mix_PlayChannel(-1, pelletSound, 0);
            Mix_Volume(channel,50);
        }
        if (isPowerPellet(pacRect.x / tile, pacRect.y / tile)) {
            Mix_PlayChannel(-1, powerPelletSound, 0);
            eatPowerPellet(pacRect.x / tile, pacRect.y / tile);
        }
        // Dessine des Ghosts et Pacman sur l'écran
        drawGhost(&Blinky, renderer);
        drawGhost(&Pinky, renderer);
        drawGhost(&Inky, renderer);
        drawGhost(&Clyde, renderer);
        SDL_RenderCopy(renderer, frcurr, NULL, &pacRect);
        // Dessinez les vies restantes et mettez à jour et restituez les scores
        fr = (fr + 1) % 2;
        for (int i = 0; i < pacmanLives; ++i) {
            SDL_Rect lifeRect = {i * tile * 2, M_h * tile + 5, tile * 2, tile * 2};
            SDL_RenderCopy(renderer, pacmanLifeTexture, NULL, &lifeRect);
        }
        // S'il y a moins de trois vies, affiche les emptyliferect (rectangle noire au dessus de pacmanLifeTexture)
        if (pacmanLives < 3) {
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            SDL_Rect emptyLifeRect = {pacmanLives * tile * 2, M_h * tile + 5, tile * 2, tile * 2};
            SDL_RenderFillRect(renderer, &emptyLifeRect);
            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        }
        updateHighScores(score);
        renderScore(renderer, font, score, scoreRect);
        renderHighScores(renderer, font, highScoreRect);
        saveHighScores();
        SDL_RenderPresent(renderer);
        int frtime = SDL_GetTicks() - frstr;

        // Controler frame rate
        if (frtime < frdl) {
            SDL_Delay(frdl - frtime);
        }
    }
    // Fin du jeu, render des meilleurs scores finaux et clean up des ressources
    renderHighScores(renderer, font, highScoreRect);

    SDL_RenderPresent(renderer);

    for (int i = 0; i < 4; ++i) {
        SDL_DestroyTexture(themeTextures[i]);
    }
    for (int i = 0; i < 2; ++i) {
        SDL_DestroyTexture(pac_l[i]);
        SDL_DestroyTexture(pac_r[i]);
        SDL_DestroyTexture(pac_u[i]);
        SDL_DestroyTexture(pac_d[i]);
    }
    SDL_DestroyTexture(pacmanLifeTexture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    Mix_FreeChunk(gameStartSound);
    Mix_FreeChunk(sirenSound);
    Mix_FreeChunk(powerPelletSound);
    Mix_FreeChunk(deathSound);
    Mix_FreeChunk(eatGhostSound);

    IMG_Quit();
    SDL_Quit();
    TTF_CloseFont(font);
    TTF_Quit();
    Mix_CloseAudio();
    return 0;
}