#include<stdio.h>
#include "constraints.h"
#include "game_state.h"
#include <stdlib.h>


struct board game[24][26];

int main(){
    printf("TWIXT!!\n");
    initialise();
    init();

    int player=0;
    while(1){
        if(player==0){
            printf("RED's turn\n");
        }
        else if(player==1){
            printf("BLACK's turn\n");
        }

        display_board();
        char c;
        printf("Would you like to stop playing press n/N or to continue playing press any other character.");
        scanf(" %c", &c);
        if(c=='n'|| c=='N'){
            break;
        }
        else{
            int x;
            int y;
            printf("WHAT IS THE ROW VALUE:");
            scanf(" %d", &x);
            printf("WHAT IS THE COLUMN VALUE:");
            scanf(" %d", &y);
            int validity= make_move(x-1,y,player);
            if(validity==0){
                int game_state=winner(player+1);
                if(game_state==1 && player==0){
                    printf("Player Red has won!!\n");
                    display_board();
                    break;
                }
                if(game_state==1 && player==1){
                    printf("Player Black has won!!\n");
                    display_board();
                    break;
                }
                player=1-player;
            }
            else{
                printf("Please play a valid move. \n");
            }

        }

    }


}