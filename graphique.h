#ifndef GRAPHIQUE_H
#define GRAPHIQUE_H
#include "sudoku.h"

void open_window(void);/* Création de la fenêtre graphique*/
void draw_sudoku(Board B);/* Dessin de la grille 9x9 et affichage  */
void draw_number_selector();/* Dessin du sélectionneur 3x3 */
void draw_reset(void);/* Dessine le bouton RESET */
void select_sudoku_cell(int* cell_x, int* cell_y, Board grid, Board initial,int* lives);/* Attente d’un clic souris pour sélectionner une case du plateau */
void clear_screen();/* Effacement complet de la fenêtre */
int fill_cell_with_selector(int x, int y, Board grid,int* lives);/* Remplissage d’une case après sélection dans le sélectionneur */
int select_and_fill(Board grid,Board initial, int* lives);/* Enchaînement : choisir une case puis la remplir */
void draw_victory_message(int x, int y);/* Affichage du message de victoire */
int is_click_on_reset(int mx, int my);/* Retourne 1 si (mx,my) est dans la zone du bouton RESET */
void reset_grid(Board grid, Board initial);/* Copie la grille initiale dans la grille courante (reset) */
void display_time(double start, double end);/* Calcul et affichage du temps passé entre deux instants */
void draw_game_over(int x, int y);/* Affiche un message de défaite */
void close_window(void);/* Fermeture de la fenêtre */
void draw_lives(int lives);/* Affiche le nombre de vies restantes */
void draw_invalid_cell_message(int value, int x, int y);/* Affiche uniquement le message d’erreur */
void render_main_screen(Board grid, int lives);/* Affiche l’écran principal du jeu (grille, bouton reset, vies) et actualise la fenêtre. */
void render_selector_screen(Board grid, int lives);/* Affiche l’écran de sélection d’un chiffre (grille, sélecteur, vies) et actualise la fenêtre. */







#endif
