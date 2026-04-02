#include <stdio.h>
#include "utils.h"

/* Retourne le chiffre sélectionné dans le sélectionneur 3x3 en fonction des coordonnées (x, y) */
int get_selected_number(int x, int y){
    int i,j;
    int counter =1;
    for(i=1;i<4;i++){
        for(j=1;j<4;j++){
            if(x==i && y==j){return counter;}
            counter++;
        }
    }
    return 0;
}
