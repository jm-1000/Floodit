#include "../include/gui.h"
#include "../include/floodit.h"

#define BTN_TXT "Commencer"
#define BTN_TXT2 "Recommencer"
#define ERROR(T) {fprintf(stderr, T); goto EXIT;}
#define COLOR_NB(L) ((L >= hard)? 10 : 6) 

typedef enum {
    easy,
    medium,
    hard,
    insane
} Level;

const int SIZE_AND_ATTEMPT[4][2] =  {
    {12, 22},
    {24, 42},
    {36, 85},
    {48, 130}
};

extern const SDL_Color RED;
extern const SDL_Color GREEN;
extern const SDL_Color WHITE;


int main()
{
    SDL_Window *win;
    SDL_Event event;
    Gui_Panel *panel;
    SDL_Texture *render_target, *img_tex[2];
    SDL_Renderer *render;
    Level level = easy, prev_level;
    SDL_Color curr_btn_color, blk_bg_color = WHITE;
    int **color_matr, matr_size, i, j, attempt, win_w, win_h; 
    int exit_status = EXIT_FAILURE, run = TRUE, started = FALSE;    
    
    srand(time(NULL));
    if (EXIT_SUCCESS != initSDL(&win, &render, &render_target)) ERROR("Error initSDL\n")
    SDL_GetWindowSize(win, &win_w, &win_h);

RESTART:
    matr_size = SIZE_AND_ATTEMPT[level][0];
    attempt = SIZE_AND_ATTEMPT[level][1];
    color_matr = initMatr(matr_size);
    if (! color_matr) ERROR("Error initMatr: Failed to allocate memory\n")
    panel = initGuiPanel(matr_size, attempt);
    if (! panel) ERROR("Error initGuiPanel: Failed to allocate memory\n")
        
    SDL_SetRenderTarget(render, render_target);
    setGuiPanel(render, panel, img_tex);

START: 
    setMatr(color_matr, matr_size, COLOR_NB(level));
    createBtn(render, panel, ((started == FALSE)? BTN_TXT : BTN_TXT2), 
              (curr_btn_color = (started == FALSE)? GREEN : RED), (prev_level = level));
    if (started == TRUE)
    {
        refreshColors(render, panel, color_matr, blk_bg_color);
        refreshAttempt(render, panel, attempt);
    }

    while (run == TRUE)
    {
        SDL_SetRenderTarget(render, NULL);
        SDL_RenderCopy(render, render_target, NULL, &((SDL_Rect){0, 0, win_w, win_h}));
        SDL_RenderPresent(render); 

        SDL_SetRenderTarget(render, render_target);

        j = win_h; i = win_w;
        switch(readEvent(&event, panel, &j, &i)) 
        {   
            case 1: 
                started = TRUE;
                blk_bg_color = WHITE;
                attempt = SIZE_AND_ATTEMPT[level][1];
                if (prev_level == level) goto START;
                freeGuiPanel(panel);
                freeMatr(color_matr, matr_size);
                goto RESTART;

            case 2: 
                level += (level < insane)? 1 : 0; 
                createBtn(render, panel, 
                          ((started == FALSE)? BTN_TXT : BTN_TXT2), curr_btn_color, level);
                break;

            case 3: 
                level -= (level > easy)? 1 : 0; 
                createBtn(render, panel, 
                          ((started == FALSE)? BTN_TXT : BTN_TXT2), curr_btn_color, level);
                break;

            case 4:
                if (started == TRUE && attempt != 0)
                {
                    if (color_matr[j][i] != color_matr[0][0])
                    {
                        propagateMatr(color_matr, matr_size, color_matr[j][i]);
                        if (--attempt == 0) 
                        {
                            blk_bg_color = RED;
                            curr_btn_color = GREEN;
                        }
                        if (matrOneColored(color_matr, matr_size) == TRUE) 
                            curr_btn_color = blk_bg_color = GREEN;
                        
                        refreshColors(render, panel, color_matr, blk_bg_color);
                        refreshAttempt(render, panel, attempt);
                        createBtn(render, panel, BTN_TXT2, curr_btn_color, level);
                    }
                    if (level != prev_level) 
                        createBtn(render, panel, BTN_TXT2, curr_btn_color, (level = prev_level));
                }
                break;

            case 5:
                SDL_GetWindowSize(win, &win_w, &win_h); 
                break;

            case 6: run = FALSE;
        }
    }
    exit_status = EXIT_SUCCESS;
EXIT:
    quitSDL(win, render);
    freeGuiPanel(panel);
    freeMatr(color_matr, matr_size);
    return exit_status;
}