#ifndef GUI_H
#define GUI_H
#define TRUE 0
#define FALSE 1

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_image.h>

typedef struct Gui_Panel Gui_Panel;
Gui_Panel*  initGuiPanel(int blk_matr_size, int attempt);
void        freeGuiPanel(Gui_Panel *panel);
int         initSDL(SDL_Window **win, SDL_Renderer **render, SDL_Texture **render_target);
void        quitSDL(SDL_Window *win, SDL_Renderer *render);
void        setGuiPanel(SDL_Renderer *render, Gui_Panel *panel, SDL_Texture **img_tex);
void        createBtn(SDL_Renderer *render, Gui_Panel *panel, 
                      char *text, SDL_Color color, int level);
void        refreshColors(SDL_Renderer *render, Gui_Panel *p, 
                          int **color_matr, SDL_Color blk_bg_color);
int         readEvent(SDL_Event *event, Gui_Panel *panel, int *j, int *i);
void        refreshAttempt(SDL_Renderer *render, Gui_Panel *panel, int attempt);
void        setImgTex(SDL_Renderer *render, SDL_Texture **img_tex, Gui_Panel *p);
#endif