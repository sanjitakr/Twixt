#include<stdio.h>
#include "constraints.h"
#include "game_state.h"
#include <stdlib.h>




void initialise(){
    for(int i=0; i<24; i++){
        for(int j=0; j<26; j++){
            if( (j==0 || j==25)){
                game[i][j].state = WALL_left_right;
            }
            else if((i==0 && j==1) ||(i==23 && j==24) || (i==0 && j==24) || (i==23 && j==1)){
                game[i][j].state=FORBIDDEN;
            }
            else{
                game[i][j].state=EMPTY;
            }
        }
    }
}

void display_board(){
    for (int i=0;i<24;i++) {
        for (int j=0;j<26; j++) {
            if(game[i][j].state==EMPTY){
                printf(" . ");
            }
            else if(game[i][j].state==FORBIDDEN){
                printf(" X ");
            }
            else if(game[i][j].state==RED_UNLINKED){
                printf(" R ");
            }
            else if(game[i][j].state==BLACK_UNLINKED){
                printf(" B ");
            }
            else if(game[i][j].state==WALL_left_right){
                printf("||");
            }
            else if(game[i][j].state==RED_LINKED){
                printf(" R/");
            }
            else if(game[i][j].state==BLACK_LINKED){
                printf(" B/");
            }
        }
        
        printf("\n");
    }
}



int make_move(int x, int y, int player){
    int tmp;
    if(game[x][y].state==EMPTY){
        if(player==0 && x>=0 && x<=23 && y>1 && y<24){
            tmp= check_for_links_red(x,y);
            if(tmp==1)
                game[x][y].state=RED_LINKED;
            else    
                game[x][y].state=RED_UNLINKED;

            game[x][y].player=1;

            
        }
        else if(player==0){
            return -1;
        }
        else if(player==1 && x>0 && x<23 && y>0 && y<25){
            tmp= check_for_links_black(x,y);
            if(tmp==1)
                game[x][y].state=BLACK_LINKED;
            else    
                game[x][y].state=BLACK_UNLINKED;

            game[x][y].player=2;
        }
        else if(player==1){
            return -1;
        }

        return 0;
    }
    return -1;
}