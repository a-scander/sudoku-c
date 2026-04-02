#include <stdio.h>
#include "sudoku.h"

/* Initialise une grille de sudoku vide (toutes les cases à 0) */
void initialize_empty_board(Board grid){
    int i,j;
    for (i=0;i<9;i++)
        for (j=0;j<9;j++)
            grid[i][j] = 0;
}


/* Vérifie si la grille est complète (aucune case à 0) */
int check_over(Board grid){
int i,j;  
  for (i=0 ; i<9 ; i++){
    for (j=0 ; j<9 ; j++){
        if(grid[i][j]==0) return 0;
    }
  }
return 1;
}

/* Vérifie si une valeur v peut être placée à la position (r, c) */
int is_valid(Board b, int r, int c, int v){
    int i,j,r0,c0;
/* Vérification de la ligne */
    for (j=0;j<9;j++) if (b[r][j]==v) return 0;
/* Vérification de la colonne */
    for (i=0;i<9;i++) if (b[i][c]==v) return 0;
/* Vérification de la sous-grille 3x3 */
    r0=(r/3)*3; c0=(c/3)*3;
    for (i=r0;i<r0+3;i++)
        for (j=c0;j<c0+3;j++)
            if (b[i][j]==v) return 0;
    return 1;
}

/* Affiche la grille de sudoku dans le terminal */
void print_board(Board grid){
  int i,j;  
  for (i=0 ; i<9 ; i++){
    for (j=0 ; j<9 ; j++){
      printf("%d ",grid[i][j]);
    }
    printf("\n");
  }
}