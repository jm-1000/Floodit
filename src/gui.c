#include "../include/gui.h"

#define ERROR(T) {fprintf(stderr, "Error %s: %s\n", T, SDL_GetError()); return 1;}
#define FONT "file/DejaVuSans-Bold.ttf"
#define LOGO "file/logo.png"
#define BG_IMG "file/bg.png"
#define WIN_HEIGHT 1200
#define WIN_WIDTH 1600
#define WIN_TITLE "FloodIt v1.2"
#define DELAY 50
#define ARR_SIZE 5
#define COLOR(C) C.r, C.g, C.b, C.a
#define BLK_BG_COLOR ORANGE


struct Gui_Panel {
    SDL_Rect    top_area;
    SDL_Rect    blk_area;
    SDL_Rect    **blk_matr;
    SDL_Rect    *attempt_arr;
    SDL_Rect    side_area;
    SDL_Rect    btn_arr[ARR_SIZE];
    int         arr_size;
    int         matr_size;
};

const SDL_Color WHITE   = {255, 255, 255, 255};
const SDL_Color BLACK   = {   0,   0,  0, 255};
const SDL_Color RED     = {200,   0,   0, 255};
const SDL_Color GREEN   = { 51, 153,  51, 255};
const SDL_Color ORANGE  = {215,  135,  0, 255};

const SDL_Color COLOR_ARR[] = {
    {204, 255, 255, 255}, 
    {199, 199,  56, 255}, 
    { 41, 128, 185, 255}, 
    {102, 102, 255, 255}, 
    {178,  34,  34, 255}, 
    {243, 156,  18, 255}, 
    {128, 255,   0, 255},
    {255, 102, 255, 255}, 
    {255, 255,   0, 255}, 
    { 50,  50,  50, 255}
};

void freeGuiPanel(Gui_Panel *p)
{
    if (p)
    {
        for (int i=0; i < p->matr_size; i++)
            free(p->blk_matr[i]);
        free(p->attempt_arr);
        free(p->blk_matr);
        free(p);
    }
}


Gui_Panel* initGuiPanel(int matr_size, int attempt)
{
    Gui_Panel *p = malloc(sizeof(Gui_Panel));
    SDL_Rect **blk_matr = malloc(matr_size * sizeof(SDL_Rect*));
    SDL_Rect *attempt_arr = malloc(attempt * sizeof(SDL_Rect));
    if (p && blk_matr && attempt_arr)
    {
        p->blk_matr = blk_matr;
        p->matr_size = matr_size;
        p->attempt_arr = attempt_arr;
        p->arr_size = attempt;
        for (int i=0; i<matr_size; i++)
        {
            blk_matr[i] = malloc(matr_size * sizeof(SDL_Rect));
            if (! blk_matr[i])
            {
                freeGuiPanel(p);
                goto EXIT;
            }
        }
        return p;
    }
EXIT:
    return NULL;
}


int initSDL(SDL_Window **win, SDL_Renderer **render, SDL_Texture **render_target)
{
    if (0 != SDL_Init(SDL_INIT_VIDEO)) ERROR("SDL_Init")
    if (! IMG_Init(IMG_INIT_PNG)) ERROR("IMG_Init")
    if (0 != TTF_Init()) ERROR("TTF_Init")
    if (0 != SDL_CreateWindowAndRenderer(WIN_WIDTH * 0.8, WIN_HEIGHT * 0.8, 
             SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE, win, render))
        ERROR("SDL_CreateWin/Render")

    SDL_SetWindowMinimumSize(*win, WIN_WIDTH * 0.8, WIN_HEIGHT * 0.8);
    SDL_SetWindowTitle(*win, WIN_TITLE);

    *render_target = SDL_CreateTexture(*render, SDL_PIXELFORMAT_ABGR8888, 
                                 SDL_TEXTUREACCESS_TARGET, WIN_WIDTH, WIN_HEIGHT);
    return EXIT_SUCCESS;
}


void quitSDL(SDL_Window *win,  SDL_Renderer *render)
{ 
    if (render) SDL_DestroyRenderer(render);
    if (win) SDL_DestroyWindow(win);
    SDL_Quit();
}


void fillRect(SDL_Renderer *r, SDL_Rect rect, SDL_Color C)
{
    SDL_SetRenderDrawColor(r, COLOR(C));
    SDL_RenderFillRect(r, &rect);
}


float calcBlkPos(float total_area_w, int blk_nb, int iter, float *blk_len)
{
    float betw_blks = total_area_w / (16 * blk_nb + 1);
    *blk_len = 15 * betw_blks;
    return betw_blks * (1 + iter) + *blk_len * iter; 
}


void createPanelRect(Gui_Panel *p)
{
    float blk_len;
    p->top_area  = (SDL_Rect){
        0, 
        0, 
        WIN_HEIGHT * 0.97, 
        WIN_HEIGHT * 0.02
    };
    p->blk_area  = (SDL_Rect){
        WIN_HEIGHT * 0.0117, 
        p->top_area.h + WIN_HEIGHT * 0.0117, 
        p->top_area.w * 0.99, 
        p->top_area.w * 0.99
    };
    p->side_area = (SDL_Rect){
        p->top_area.w, 
        0, 
        WIN_WIDTH - p->top_area.w, 
        WIN_HEIGHT
    };

    for (int j=0; j < p->matr_size; j++)
        for (int i=0; i < p->matr_size; i++)
        {
            p->blk_matr[j][i].x = calcBlkPos(p->blk_area.w, p->matr_size, i, &blk_len) + 
                                  p->blk_area.x;  
            p->blk_matr[j][i].y = calcBlkPos(p->blk_area.w, p->matr_size, j, &blk_len) + 
                                  p->blk_area.y; 
            p->blk_matr[j][i].w = blk_len;    
            p->blk_matr[j][i].h = blk_len;
        }
    int blk_size;
    for (int i = 0; i < p->arr_size; i++)
    {
        blk_size = calcBlkPos(p->blk_area.w, p->arr_size, i, &blk_len);
        p->attempt_arr[i].x = blk_size + p->blk_area.x;  
        p->attempt_arr[i].y = p->top_area.h * 0.6;
        p->attempt_arr[i].w = blk_len + (blk_len / 15) * 2;
        p->attempt_arr[i].h = p->top_area.h * 0.3;
    }
}


void setGuiPanel(SDL_Renderer *render, Gui_Panel *p, SDL_Texture **img_tex)
{
    if (! (p->blk_matr[0][0].w != 0 && p->attempt_arr[0].w != 0))
        createPanelRect(p);

    setImgTex(render, img_tex, p);
    fillRect(render, p->blk_area, BLK_BG_COLOR);

    SDL_SetRenderDrawColor(render, COLOR(BLACK));
    for (int j=0; j < p->matr_size; j++)
        SDL_RenderFillRects(render, p->blk_matr[j], p->matr_size);

    SDL_SetRenderDrawColor(render, COLOR(WHITE));
    SDL_RenderFillRects(render, p->attempt_arr, p->arr_size);
}


void setImgTex(SDL_Renderer *render, SDL_Texture **img_tex, Gui_Panel *p)
{   
    SDL_Rect logo_area = {
        p->side_area.x, 
        p->side_area.h * 0.1, 
        p->side_area.w, 
        p->side_area.h * 0.3
    };

    for (int i=0; i < 2; i++)
    {
        if (! img_tex[i])
        {
            img_tex[i] = IMG_LoadTexture(render, ((i == 0)? BG_IMG : LOGO));
            if (! img_tex[i]) 
                fprintf(stderr, "Failed to load %s image: %s\n", 
                        ((i == 0)? "background" : "logo"), IMG_GetError());
        }
        if (img_tex[i])
        {
            SDL_RenderCopy(render, img_tex[i], NULL, ((i == 0)? NULL : &logo_area));
        }
    }
}


void createBtn(SDL_Renderer *render, Gui_Panel *p, char *txt, SDL_Color color, int level)
{
    SDL_Surface *btn_surf;
    SDL_Texture *btn_text;
    SDL_Rect btn;
    TTF_Font *sans = TTF_OpenFont(FONT, 12);
    static float factor_y[] = {1.0, 1.1, 1.2, 1.5}; 
    static int font_size[] = {26, 15, 26, 15};
    static char t[15], level_arr[][6] = {"Facil", "Moyen", "Dur", "Fou"};
    char* txt_arr[] = {"+", t, "-", txt};
    
    sprintf(t, "Niveau : %s", level_arr[level]);

    p->btn_arr[0] = (SDL_Rect){
        p->top_area.w + (p->side_area.w * 0.5) - 90, 
        (p->side_area.y + p->side_area.h * 0.5), 
        180, 
        p->side_area.h * 0.25
    };
    
    for (int i=1; i < ARR_SIZE; i++)
    {
        p->btn_arr[i] = (SDL_Rect){
            p->btn_arr[0].x, 
            p->btn_arr[0].y * factor_y[i-1], 
            p->btn_arr[0].w, 
            35
        };
        btn = (SDL_Rect){
            p->btn_arr[i].x + 3, 
            p->btn_arr[i].y + 3, 
            p->btn_arr[i].w - 6, 
            p->btn_arr[i].h - 6
        };

        if (i != 2) fillRect(render, p->btn_arr[i], WHITE);
        if (i == 4) fillRect(render, p->btn_arr[i], color);
        fillRect(render, btn, ORANGE);

        TTF_SetFontSize(sans, font_size[i-1]); 
        btn_surf = TTF_RenderText_Solid(sans, txt_arr[i-1], BLACK);
        btn_text = SDL_CreateTextureFromSurface(render, btn_surf);

        btn = (SDL_Rect){
            btn.x + btn.w * 0.5 - btn_surf->w * 0.5, 
            btn.y + btn.h * 0.5 - btn_surf->h * 0.5, 
            btn_surf->w, 
            btn_surf->h
        };  
        SDL_RenderCopy(render, btn_text, NULL, &btn);
    }
    SDL_DestroyTexture(btn_text);
    SDL_FreeSurface(btn_surf);
    TTF_CloseFont(sans);
}


void refreshColors(SDL_Renderer *render, Gui_Panel *p, int **color_matr, SDL_Color blk_bg_color)
{
    fillRect(render, p->blk_area, blk_bg_color);
    for (int j=0; j < p->matr_size; j++)
        for (int i=0; i < p->matr_size; i++)
            fillRect(render, p->blk_matr[j][i], COLOR_ARR[color_matr[j][i]]);
}


void refreshAttempt(SDL_Renderer *render, Gui_Panel *p, int attempt)
{
    SDL_Color c = GREEN;
    if (attempt < (int)(p->arr_size * 0.25)) c = RED;
    SDL_SetRenderDrawColor(render, COLOR(c));
    SDL_RenderFillRects(render, p->attempt_arr, attempt);
    for (int i = attempt; i < p->arr_size; i++)
        fillRect(render, p->attempt_arr[i], WHITE);
}


int readEvent(SDL_Event *event, Gui_Panel *p, int *y, int *x)
{
    SDL_Delay(DELAY);
    while (SDL_PollEvent(event))
    {
        if (event->type == SDL_MOUSEBUTTONUP)
        {
            float mouse_x, mouse_y;
            mouse_x = event->button.x * (float)WIN_WIDTH/(float)(*x);
            mouse_y = event->button.y * (float)WIN_HEIGHT/(float)(*y);

            SDL_Point point = {mouse_x, mouse_y};
            if (SDL_PointInRect(&point, &(p->btn_arr[4]))) return 1;
            if (SDL_PointInRect(&point, &(p->btn_arr[1]))) return 2;
            if (SDL_PointInRect(&point, &(p->btn_arr[3]))) return 3;
            
            if (SDL_PointInRect(&point, &(p->blk_area))) 
            {
                int i = *x = (mouse_x - p->blk_area.x) / 
                             (p->blk_matr[0][2].x - p->blk_matr[0][1].x);
                int j = *y = (mouse_y - p->blk_area.y) / 
                             (p->blk_matr[1][0].y - p->blk_matr[0][0].y);

                if (SDL_PointInRect(&point, &(p->blk_matr[j][i]))) return 4;
                else if (i+1 < p->matr_size && 
                         SDL_PointInRect(&point, &(p->blk_matr[j][i+1]))) i++;
                else if (i-1 >= 0 && 
                         SDL_PointInRect(&point, &(p->blk_matr[j][i-1]))) i--;
                else if (j+1 < p->matr_size && 
                         SDL_PointInRect(&point, &(p->blk_matr[j+1][i]))) j++;
                else if (j-1 >= 0 && 
                         SDL_PointInRect(&point, &(p->blk_matr[j-1][i]))) j--;

                if (i != *x || j != *y) 
                {
                    *x = i; *y = j; return 4;
                }
            }
        }

        if (event->type == SDL_WINDOWEVENT && event->window.event == SDL_WINDOWEVENT_SIZE_CHANGED)
            return 5;

        if (event->type == SDL_QUIT) return 6;
    }
    return 0;
}

