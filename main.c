#include <MLV/MLV_all.h>
#include "graphique.h"
#include "sudoku.h"
#include "in_out.h"

/* Fonction principale du programme */
int main(int argc, char* argv[]) {

    /* Vérification de la présence du fichier grille en argument */
    if(argc < 2) {
        fprintf(stderr, "Erreur : vous devez fournir un fichier grille.\n");
        fprintf(stderr, "Exemple : ./sudoku data/grid1.txt\n");
        return 1;
    }

    double start, end;
    Board B;
    Board initial;
    int lives = 3; /* 3 vies */
    

    /* Chargement de la grille depuis le fichier passé en argument */
    if (fread_board(argv[1], B) != 1) {
        fprintf(stderr, "Erreur : impossible de charger la grille '%s'\n", argv[1]);
        fprintf(stderr, "Exemple : ./sudoku data/grid1.txt\n");
        return 1;
    }
    int i, j;
    /* Copie de la grid initiale pour savoir quel case modifier */
    for(i = 0; i < 9; i++){
        for(j = 0; j < 9; j++){
            initial[i][j] = B[i][j];
        }
    }
    /* Initialisation de la fenêtre graphique */
    open_window();
    /* Démarrage du chronomètre */
    start = MLV_get_time();
    
    /* Boucle principale du jeu tant que la grille n’est pas complète */
    while(check_over(B) != 1 && lives > 0){
        int ok = select_and_fill(B, initial, &lives);
        (void)ok; /*eviter un warning du compilateur */
    }

    /* Arrêt du chronomètre et affichage du temps total */
    end = MLV_get_time();
    display_time(start, end);

    if(lives == 0){
        draw_game_over(800, 50);
        
    }else{
        /* Affichage du message de victoire */
    draw_victory_message(800, 50);
    }
    MLV_actualise_window();
    /* Pause avant la fermeture */
    MLV_wait_seconds(10);

    /* Fermeture propre de la fenêtre */
    close_window();

    return 0;
}
