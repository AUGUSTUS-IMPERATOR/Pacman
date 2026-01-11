
#ifndef SCORES_H
#define SCORES_H

#include <SDL.h>
#include <SDL_image.h>
#include <SDL_ttf.h>
#include <stdio.h>

// Chemin du fichier pour stocker les meilleurs scores
const char* HIGHSCORE_FILE = "highscore.txt";

// Tableau pour stocker les meilleurs scores et le nombre de meilleurs scores
int highScores[10];
int numHighScores = 0;

// Tableau pour stocker les textures du thème
SDL_Texture* themeTextures[4];

// Fonction pour effacer la zone d'affichage du score
void clearScore(SDL_Renderer* renderer, SDL_Rect scoreRect) {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderFillRect(renderer, &scoreRect);
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
}

// Fonction pour render le score actuelle à l'écran
void renderScore(SDL_Renderer* renderer, TTF_Font* font, int score, SDL_Rect scoreRect) {
    // Efface la zone d'affichage du score(eviter affichage de score actuelle au dessus de score precedent)
    clearScore(renderer, scoreRect);

    // Définir la couleur du texte et format de le texte de la score
    SDL_Color textColor = {255, 255, 255};
    char scoreText[20];
    sprintf(scoreText, "Score: %d", score);

    // Render le texte de le score sur une surface et crée une texture à partir de celle-ci
    SDL_Surface* scoreSurface = TTF_RenderText_Solid(font, scoreText, textColor);
    SDL_Texture* scoreTexture = SDL_CreateTextureFromSurface(renderer, scoreSurface);

    // Copie la texture dans le renderer et clean les ressources
    SDL_RenderCopy(renderer, scoreTexture, NULL, &scoreRect);

    SDL_DestroyTexture(scoreTexture);
    SDL_FreeSurface(scoreSurface);
}

// Fonction pour charger les meilleurs scores à partir d'un fichier
void loadHighScores() {
    FILE* file = fopen(HIGHSCORE_FILE, "r");
    if (file == NULL) {
        // Initialise les scores meilleures à 0 si le fichier n'existe pas
        for (int i = 0; i < 10; ++i) {
            highScores[i] = 0;
        }
        numHighScores = 0;
    } else {
        // Lire les meilleurs scores du fichier
        for (int i = 0; i < 10; ++i) {
            fscanf(file, "%d", &highScores[i]);
            if (highScores[i] != 0) {
                numHighScores++;
            }
        }
        fclose(file);
    }
}

// Fonction pour enregistrer les meilleurs scores dans un fichier
void saveHighScores() {
    FILE* file = fopen(HIGHSCORE_FILE, "w");
    for (int i = 0; i < 10; ++i) {
        fprintf(file, "%d\n", highScores[i]);
    }
    fclose(file);
}

// Fonction pour mettre à jour les meilleurs scores en fonction du score actuel
void updateHighScores(int score) {
    if (numHighScores < 10) {
        // Ajoute le score au fichier s'il y a moins de 10 meilleurs scores stockes
        highScores[numHighScores++] = score;
    } else {
        for (int i = 0; i < 10; ++i) {
            if (score > highScores[i]) {
                // Insère le score à la position appropriée.
                for (int j = 10 - 1; j > i; --j) {
                    highScores[j] = highScores[j - 1];
                }
                highScores[i] = score;
                break;
            }
        }
    }
}

// Fonction pour effacer la zone d'affichage des meilleurs scores
void clearHighScore(SDL_Renderer* renderer, SDL_Rect highScoreRect) {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderFillRect(renderer, &highScoreRect);
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
}

// Fonction pour afficher le meilleur score à l'écran
void renderHighScores(SDL_Renderer* renderer, TTF_Font* font, SDL_Rect highScoreRect) {
    int highestScore = 0;
    // Efface la zone d'affichage des meilleurs scores
    clearHighScore(renderer, highScoreRect);
    
    if (numHighScores > 0) {
        // Trouver le score le plus élevé parmi les High scores enregistrés
        for (int i = 1; i < numHighScores; ++i) {
            if (highScores[i] > highestScore) {
                highestScore = highScores[i];
            }
        }

        char scoreText[32];
        sprintf(scoreText, "High Score: %d", highestScore);

        SDL_Color textColor = {255, 255, 255};
        SDL_Surface* textSurface = TTF_RenderText_Solid(font, scoreText, textColor);
        SDL_Texture* textTexture = SDL_CreateTextureFromSurface(renderer, textSurface);

        // Copie la texture dans le renderer et clean les ressources
        SDL_RenderCopy(renderer, textTexture, NULL, &highScoreRect);

        SDL_FreeSurface(textSurface);
        SDL_DestroyTexture(textTexture);
    }
}

// Fonction pour charger des textures de thème à partir de fichiers
void loadThemeTextures(SDL_Renderer* renderer) {
    char themePaths[4][50] = {"pacman_normal.png", "pacman_moroccan.png", "pacman_evil.png", "pacman_turtle.png"};

    for (int i = 0; i < 4; ++i) {
        SDL_Surface* themeSurface = IMG_Load(themePaths[i]);
        themeTextures[i] = SDL_CreateTextureFromSurface(renderer, themeSurface);
        SDL_FreeSurface(themeSurface);
    }
}

#endif // SCORES_H
