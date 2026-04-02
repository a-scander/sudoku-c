#include <stdio.h>
#include <MLV/MLV_all.h>
#include "graphique.h"
#include "utils.h"


#define WINDOW_WIDTH  1300
#define WINDOW_HEIGHT  800
#define CELL_SIZE  70
#define SELECTOR_ORIGIN_X  800
#define SELECTOR_ORIGIN_Y  400
#define RESET_X 800
#define RESET_Y 640
#define RESET_W 210
#define RESET_H 60
#define ZONE_X        750
#define ZONE_Y        0
#define ZONE_WIDTH    300
#define ZONE_HEIGHT   300
#define LIVES_X   800
#define LIVES_Y   250
#define ERROR_X   800
#define ERROR_Y   100


/* Police utilisée pour afficher les chiffres et messages du sudoku */
static MLV_Font* font_sudoku = NULL;

/* Création de la fenêtre graphique et chargement de la police */
void open_window(void) {
    MLV_create_window(
        "Sudoku",
        "Sudoku",
        WINDOW_WIDTH ,
        WINDOW_HEIGHT 
    );
/* Chargement du fichier de police avec une taille de 25 */
    font_sudoku = MLV_load_font("fonts/data-latin.ttf", 25);
    if (font_sudoku == NULL) {
        fprintf(stderr, "Erreur chargement police\n");
    }
}


/* Dessin de la grille 9x9 et affichage des valeurs non nulles */
void draw_sudoku(Board B){
    int row,col;
    char text[2]="0";
    for(row=0;row<=9;row++){
/* Tracé des lignes verticales et horizontales de la grille */
        MLV_draw_line((row*CELL_SIZE )+CELL_SIZE ,CELL_SIZE ,(row*CELL_SIZE )+CELL_SIZE ,CELL_SIZE *10,MLV_COLOR_WHITE);
        MLV_draw_line(CELL_SIZE ,(row*CELL_SIZE )+CELL_SIZE ,CELL_SIZE *10,(row*CELL_SIZE )+CELL_SIZE ,MLV_COLOR_WHITE);

    }
    
/* Affichage des chiffres déjà présents dans la grille */
    for(row=0;row<9;row++){
        for(col=0;col<9;col++){
                    if(B[row][col] != 0){
                      text[0] = '0' + B[row][col];  /* Conversion du nombre en caractère */    
                    MLV_draw_text_with_font(
                        (col*CELL_SIZE )+CELL_SIZE +(CELL_SIZE /2)-5,
                        (row*CELL_SIZE )+CELL_SIZE +(CELL_SIZE /2)-15,
                        text,
                        font_sudoku,
                        MLV_COLOR_WHITE);  
                    }
                     

               

        }
    }

}


/* Dessin du sélectionneur 3x3 pour choisir un chiffre */
void draw_number_selector(){
    int row,col;
    char text[2] = "0";
    for(row=0;row<4;row++){
/* Tracé des bordures du sélectionneur */
        MLV_draw_line(row*CELL_SIZE +SELECTOR_ORIGIN_X ,SELECTOR_ORIGIN_Y ,row*CELL_SIZE +SELECTOR_ORIGIN_X ,SELECTOR_ORIGIN_Y +(3*CELL_SIZE ),MLV_COLOR_WHITE);
        MLV_draw_line(SELECTOR_ORIGIN_X ,row*CELL_SIZE +SELECTOR_ORIGIN_Y ,SELECTOR_ORIGIN_X +(3*CELL_SIZE ),row*CELL_SIZE +SELECTOR_ORIGIN_Y ,MLV_COLOR_WHITE);

    }

/* Affichage des chiffres de 1 à 9 dans le sélectionneur */
   int number=1;
    for(row=0;row<3;row++){
        for(col=0;col<3;col++){
            
            text[0] = '0' + number;/* Conversion du nombre en caractère */           
            MLV_draw_text_with_font(
            (col*CELL_SIZE )+SELECTOR_ORIGIN_X +(CELL_SIZE /2)-5,
            (row*CELL_SIZE )+SELECTOR_ORIGIN_Y +(CELL_SIZE /2)-15 ,
            text,
            font_sudoku,
            MLV_COLOR_WHITE);

            number++;
            

        }
    }
      
}


/* Dessine le bouton RESET */
void draw_reset(void){
    MLV_draw_rectangle(RESET_X, RESET_Y, RESET_W, RESET_H, MLV_COLOR_WHITE);

    MLV_draw_text_with_font(
        RESET_X + 75, RESET_Y + 14,
        "RESET",
        font_sudoku,
        MLV_COLOR_WHITE
    );
    
}

/* Attente d’un clic souris pour sélectionner une case du plateau */
void select_sudoku_cell(int* cell_x, int* cell_y, Board grid, Board initial,int* lives){
    int mouse_x  = -1;
    int mouse_y  = -1;
    int x = -1;
    int y = -1;

    render_main_screen(grid, *lives);

/* Boucle tant que le clic n’est pas dans la grille 1..9 */
    while ((x < 0 || x > 8) || (y < 0 || y > 8)) {
        MLV_wait_mouse(&mouse_x, &mouse_y );
        
        if(is_click_on_reset(mouse_x, mouse_y)){
            reset_grid(grid, initial);
            *lives = 3;
            render_main_screen(grid, *lives);
            x = -1;
            y = -1;
        continue;
        }

        x = (mouse_x  / CELL_SIZE ) - 1;
        y = (mouse_y  / CELL_SIZE ) - 1;
    }
    *cell_x = x;
    *cell_y = y;
}

/* Remplissage d’une case après sélection dans le sélectionneur */
int fill_cell_with_selector(int x, int y, Board grid,int* lives){
    int selector_mouse_x  = -1;
    int selector_mouse_y  = -1;
    int selector_col = -1;  
    int selector_row  = -1;  
    int value = -1;

    grid[y][x] = 15;
   render_selector_screen(grid,*lives);

    while ((selector_col  < 1 || selector_col  > 3 || selector_row  < 1 || selector_row  > 3) ||  is_valid(grid,y,x,value) != 1) {
        MLV_wait_mouse(&selector_mouse_x , &selector_mouse_y );
        selector_col  = (selector_mouse_x  - SELECTOR_ORIGIN_X  + CELL_SIZE ) / CELL_SIZE ;
        selector_row  = (selector_mouse_y  - SELECTOR_ORIGIN_Y  + CELL_SIZE ) / CELL_SIZE ;
        value = get_selected_number(selector_row, selector_col);
        if (is_valid(grid, y, x, value) != 1) {

            if (value != 0) {
                (*lives)--;
            }

            draw_invalid_cell_message(value, ERROR_X, ERROR_Y);
            draw_lives(*lives);
            MLV_actualise_window();

            if (*lives <= 0) {
                return 0;
            }

        }
    }

    grid[y][x] = value;
   render_main_screen(grid,*lives);

    return 1;

}

/* Enchaînement : choisir une case puis la remplir */
int select_and_fill(Board grid, Board initial,int* lives){
    
    int x, y;
    select_sudoku_cell(&x, &y, grid,initial,lives);
     if(initial[y][x] != 0){
        return 1;
    }
    return fill_cell_with_selector(x, y, grid,lives);
}


/* Affiche uniquement le message d’erreur */
void draw_invalid_cell_message(int value, int x, int y){

    MLV_draw_filled_rectangle(ZONE_X,ZONE_Y,ZONE_WIDTH,ZONE_HEIGHT,MLV_COLOR_BLACK);
    char texte[80];
    sprintf(texte, "Case invalide : %d", value);
    MLV_draw_text_with_font(
        x,
        y,
        texte,
        font_sudoku,
        MLV_COLOR_WHITE
    );

}


/* Affichage du message de victoire */
void draw_victory_message(int x, int y){
    
    MLV_draw_filled_rectangle(ZONE_X,ZONE_Y,ZONE_WIDTH,ZONE_HEIGHT,MLV_COLOR_BLACK);
    char texte[50];
    sprintf(texte, "Bravo tu as gagne !!!");
    MLV_draw_text_with_font(
        x,
        y,
        texte,
        font_sudoku,          
        MLV_COLOR_WHITE
    );
}

/* Affiche le nombre de vies restantes */
void draw_lives(int lives){

    char texte[50];
    sprintf(texte, "Vies restantes : %d", lives);

    MLV_draw_text_with_font(
        LIVES_X,
        LIVES_Y,
        texte,
        font_sudoku,
        MLV_COLOR_WHITE
    );
}

/* Retourne 1 si (mx,my) est dans la zone du bouton RESET */
int is_click_on_reset(int mx, int my){
    return (mx >= RESET_X && mx <= RESET_X + RESET_W &&
            my >= RESET_Y && my <= RESET_Y + RESET_H);
}

/* Copie la grille initiale dans la grille courante (reset) */
void reset_grid(Board grid, Board initial){
    int i, j;
    for(i = 0; i < 9; i++){
        for(j = 0; j < 9; j++){
            grid[i][j] = initial[i][j];
        }
    }
}

/* Calcul et affichage du temps passé entre deux instants */
void display_time(double start, double end) {
    double duration  = end - start;
    double total_seconds  = duration  / 1000.0;
    int minutes = (int)(total_seconds  / 60);
    int secondes = (int)total_seconds  % 60;
    char texte[100];

    sprintf(texte, "Temps passe : %d min %d sec", minutes, secondes);

    MLV_clear_window(MLV_COLOR_BLACK);

    MLV_draw_text_with_font(
        50, 50,
        texte,
        font_sudoku,
        MLV_COLOR_WHITE
    );

}

/* Affiche un message de défaite */
void draw_game_over(int x, int y){
    MLV_draw_filled_rectangle(ZONE_X,ZONE_Y,ZONE_WIDTH,ZONE_HEIGHT,MLV_COLOR_BLACK);

    MLV_draw_text_with_font(
        x, y,
        "Vous avez perdu !",
        font_sudoku,
        MLV_COLOR_WHITE
    );

}

/* Effacement complet de la fenêtre */
void clear_screen(){
    MLV_draw_filled_rectangle(0,0,WINDOW_WIDTH ,WINDOW_HEIGHT ,MLV_COLOR_BLACK);
}

/* Affiche l’écran principal du jeu (grille, bouton reset, vies) et actualise la fenêtre. */
void render_main_screen(Board grid, int lives){
    clear_screen();
    draw_sudoku(grid);
    draw_reset();
    draw_lives(lives);
    MLV_actualise_window();
}

/* Affiche l’écran de sélection d’un chiffre (grille, sélecteur, vies) et actualise la fenêtre. */
void render_selector_screen(Board grid, int lives){
    clear_screen();
    draw_sudoku(grid);
    draw_number_selector();
    draw_lives(lives);
    MLV_actualise_window();
}


/* Fermeture de la fenêtre */
void close_window(void) {
    if (font_sudoku != NULL) {
        MLV_free_font(font_sudoku);
        font_sudoku = NULL;
    }
    MLV_free_window();
}

