#include "../include/floodit.h"


void freeMatr(int **matr, int matr_size)
{
    if(matr)
    {
        for (int i = 0; i < matr_size; i++)
            free(matr[i]);
        free(matr);
    }
}


int** initMatr(int matr_size)
{
    int **matr = malloc(matr_size * sizeof(int*));
    if (matr)
    {
        for (int i = 0; i < matr_size; i++)
        {
            matr[i] = malloc(matr_size * sizeof(int));
            if (! matr[i]) 
            {
                freeMatr(matr, matr_size);
                goto EXIT; 
            }
        }
        return matr;
    }
EXIT: 
    return NULL;
}


void setMatr(int **matr, int matr_size, int color_nb)
{
    for(int j=0; j<matr_size; j++)
        for(int i=0; i<matr_size; i++)
            matr[j][i] = rand() % color_nb;
}


void propagateMatr(int **matr, int matr_size, int new_color)
{
    static int prev_color_blk00, i = 0, j = 0;
    if (matr[0][0] != new_color) 
    {
        prev_color_blk00 = matr[0][0];
        matr[0][0] = new_color;
    }

    if ((j+1) < matr_size && matr[i][j+1] == prev_color_blk00)
    {
        matr[i][++j] = new_color;
        propagateMatr(matr, matr_size, new_color);
        j--;
    }
    if ((i+1) < matr_size && matr[i+1][j] == prev_color_blk00)
    {
        matr[++i][j] = new_color;
        propagateMatr(matr, matr_size, new_color);
        i--;
    }
    if (j>0 && matr[i][j-1] == prev_color_blk00)
    {
        matr[i][--j] = new_color;
        propagateMatr(matr, matr_size, new_color);
        j++;
    }
    if (i>0 && matr[i-1][j] == prev_color_blk00)
    {
        matr[--i][j] = new_color;
        propagateMatr(matr, matr_size, new_color);
        i++;
    }
}

int matrOneColored(int **matr, int matr_size)
{
    for(int j=0; j<matr_size; j++)
        for(int i=0; i<matr_size; i++)
            if (matr[j][i] != matr[0][0]) return 1;
    return 0;
}


