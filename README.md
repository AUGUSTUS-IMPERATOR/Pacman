# Pac-Man Game

**First-year project**: Pac-Man game implementation in C using SDL2 library with multiple themes.

## Requirements

### Libraries
- SDL2
- SDL2_image
- SDL2_ttf
- SDL2_mixer

### Installation (Linux)
```bash
sudo apt-get install libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev libsdl2-mixer-dev
```

### Installation (Windows)
Download and install the SDL2 development libraries from the official SDL website.

## Compilation

```bash
gcc main.c -o pacman -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer -lm
```

### Starting the Game
1. Run the executable
2. Select a theme by pressing 1-4:
   - **1**: Normal theme
   - **2**: Moroccan theme
   - **3**: Evil theme
   - **4**: Turtle theme
3. Press **Enter** to start the game

### Screenshot
<img src="./screenshots/Capture.PNG" style="border-radius: 10px;" />


## License

This project was developed for educational purposes only.