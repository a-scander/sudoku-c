#ifndef __SUDOKU__
#define __SUDOKU__

typedef int Board[9][9];

int is_valid(Board b, int r, int c, int v);/* Vérifie si une valeur v peut être placée à la position (r, c) */
void initialize_empty_board(Board grid);/* Initialise une grille de sudoku vide (toutes les cases à 0) */
void print_board(Board grid);/* Affiche la grille de sudoku dans le terminal */
int check_over(Board grid);/* Vérifie si la grille est complète (aucune case à 0) */



#endif