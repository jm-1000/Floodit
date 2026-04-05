#ifndef FLOODIT_H
#define FLOODIT_H
#include <stdio.h>
#include <stdlib.h>

int**   initMatr(int matr_size);
void    freeMatr(int **matr, int matr_size);
int     matrOneColored(int **matr, int matr_size);
void    setMatr(int **matr, int matr_size, int color_nb);
void    propagateMatr(int **matr, int matr_size, int new_color);
#endif