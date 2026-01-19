#include<stdio.h>
#include "constraints.h"
#include "game_state.h"
#include <stdlib.h>


int all_connections[576][576];

void init(){
    for(int i=0; i<576; i++){
        for(int j=0; j<576; j++){
            all_connections[i][j]=0;
        }
    }
}

int position(int x1, int y1, int x2, int y2, int x3, int y3){
    int val= (y2-y1)*(x3-x2)- (x2-x1)*(y3-y2);
    if(val==0)
        return 0;
    else if(val>0)
        return 1;
    else
        return -1;
}


int point_on_line(int x1, int y1, int x2, int y2, int x3, int y3){
    int temp,temp1,temp2,temp3;
    if(x1>=x3)
        temp=x1;
    else
        temp=x3;
    if(x1<=x3)
        temp1=x1;
    else
        temp1=x3;
    if(y1>=y3)
        temp2=y1;
    else
        temp2=y3;
    if(y1<=y3)
        temp3=y1;
    else
        temp3=y3;
    if(x2<=temp && x2>=temp1 && y2<=temp2 && y2>=temp3)
        return 1;
    return 0;
}

int check_blocks(int x1, int y1, int x2, int y2, int x3, int y3, int x4, int y4){
    int p_1=position(x1,y1, x2,y2,x3,y3);
    int p_2=position(x1,y1, x2,y2,x4,y4);
    int p_3=position(x3,y3, x4,y4,x1,y1);
    int p_4=position(x3,y3, x4,y4,x2,y2);
    if(p_1!=0 && p_2!=0 && p_3!=0 && p_4!=0 && p_1!=p_2 && p_3!=p_4){
        return 1;
    }
    if((p_1==0 && point_on_line(x1,y1,x3,y3,x2,y2) ) || (p_2==0 && point_on_line(x1,y1,x4,y4,x2,y2)))
        return 1;
    if((p_3==0 && point_on_line(x3,y3,x1,y1,x4,y4)) || (p_4==0 && point_on_line(x3,y3,x2,y2,x4,y4)))
        return 1;
    return 0;
        
}
int get_an_id(int row, int col){
    return row*24+col;
}

int check_for_links_red(int row, int col){
    int flag=0;
    if((row-2>=0 && col-1>=2) && ((game[row-2][col-1].state==RED_UNLINKED)||(game[row-2][col-1].state==RED_LINKED))){
        int left,right,up,down;
        if(row-3>=0) up=row-3; else up=row-2;
        if(row+1<=23) down=row+1; else down=row;
        if(col-2>=2) left=col-2; else left=col-1;
        if(col+1<25) right=col+1; else right=col;
        for(int i=up; i<=down; i++){
            for(int j=left; j<=right; j++){
                for(int k=0; k<576; k++){
                    if((game[i][j].state==RED_LINKED||game[i][j].state==BLACK_LINKED) && (all_connections[k][get_an_id(i,j-1)]==2 || all_connections[k][get_an_id(i,j-1)]==1)){
                        int x4=k/24;
                        int y4=k%24;
                        if(check_blocks(row,col,row-2,col-1,i,j-1, x4,y4))
                            flag= -1;
                        }
                    }
                }
        }
        if(flag!=-1) game[row-2][col-1].state=RED_LINKED; 
        game[row-2][col-1].player=1;
        game[row][col].player=1;
        int id1= get_an_id(row-2, col-2);
        int id2 = get_an_id(row, col-1);
        all_connections[id1][id2]=1;
        all_connections[id2][id1]=1;
        if(flag!=-1)
            flag=1;
    }
    if((row-1>=0 && col-2>=2 )&&(game[row-1][col-2].state==RED_UNLINKED||(game[row-1][col-2].state==RED_LINKED))){
        int left,right,up,down;
        if(row-2>=0) up=row-2; else up=row-1;
        if(row+1<=23) down=row+1; else down=row;
        if(col-3>=2) left=col-3; else left=col-2;
        if(col+1<25) right=col+1; else right=col;
        for(int i=up; i<=down; i++){
            for(int j=left; j<=right; j++){
                for(int k=0; k<576; k++){
                    if((game[i][j].state==RED_LINKED || game[i][j].state==BLACK_LINKED) && (all_connections[k][get_an_id(i,j-1)]==2 || all_connections[k][get_an_id(i,j-1)]==1)){
                        int x4=k/24;
                        int y4=k%24;
                        if(check_blocks(row,col,row-1,col-2,i,j-1, x4,y4))
                            flag= -1;
                        }
                    }
                }
        }
        if(flag!=-1) game[row-1][col-2].state=RED_LINKED; 
        game[row-1][col-2].player=1;
        game[row][col].player=1;
        int id1= get_an_id(row-1, col-3);
        int id2 = get_an_id(row, col-1);
        all_connections[id1][id2]=1;
        all_connections[id2][id1]=1;
        if(flag!=-1)
            flag=1;
    }
    if((row+2<24 && col-1>=2) &&(game[row+2][col-1].state==RED_UNLINKED|| (game[row+2][col-1].state==RED_LINKED))){
        int left,right,up,down;
        if(row-1>=0) up=row-1; else up=row;
        if(row+3<=23) down=row+3; else down=row+2;
        if(col-2>=2) left=col-2; else left=col-1;
        if(col+1<25) right=col+1; else right=col;
        for(int i=up; i<=down; i++){
            for(int j=left; j<=right; j++){
                for(int k=0; k<576; k++){
                    if((game[i][j].state==RED_LINKED || game[i][j].state==BLACK_LINKED) && (all_connections[k][get_an_id(i,j-1)]==2 || all_connections[k][get_an_id(i,j-1)]==1)){
                        int x4=k/24;
                        int y4=k%24;
                        if(check_blocks(row,col,row+2,col-1,i,j-1, x4,y4))
                            flag= -1;
                        }
                    }
                }
        }
        if(flag!=-1) game[row+2][col-1].state=RED_LINKED; 
        game[row+2][col-1].player=1;
        game[row][col].player=1;
        int id1= get_an_id(row+2, col-2);
        int id2 = get_an_id(row, col-1);
        all_connections[id1][id2]=1;
        all_connections[id2][id1]=1;
        if(flag!=-1)
        flag=1;
    }
    if((row+1<24 && col-2>=2) && (game[row+1][col-2].state==RED_UNLINKED|| (game[row+1][col-2].state==RED_LINKED))){
        int left,right,up,down;
        if(row-1>=0) up=row-1; else up=row;
        if(row+2<=23) down=row+2; else down=row+1;
        if(col-3>=2) left=col-3; else left=col-2;
        if(col+1<25) right=col+1; else right=col;
        for(int i=up; i<=down; i++){
            for(int j=left; j<=right; j++){
                for(int k=0; k<576; k++){
                    if((game[i][j].state==RED_LINKED || game[i][j].state==BLACK_LINKED) && (all_connections[k][get_an_id(i,j-1)]==2 || all_connections[k][get_an_id(i,j-1)]==1)){
                        int x4=k/24;
                        int y4=k%24;
                        if(check_blocks(row,col,row+1,col-2,i,j-1, x4,y4))
                            flag= -1;
                        }
                    }
                }
        }
        if(flag!=-1) game[row+1][col-2].state=RED_LINKED; 
        game[row+1][col-2].player=1;
        game[row][col].player=1;
        int id1= get_an_id(row+1, col-3);
        int id2 = get_an_id(row, col-1);
        all_connections[id1][id2]=1;
        all_connections[id2][id1]=1;
        if(flag!=-1)
            flag=1;
    }
    if((row-2>=0 && col+1<25) && (game[row-2][col+1].state==RED_UNLINKED||(game[row-2][col+1].state==RED_LINKED))){
        int left,right,up,down;
        if(row-3>=0) up=row-3; else up=row-2;
        if(row+1<=23) down=row+1; else down=row;
        if(col-1>=2) left=col-1; else left=col;
        if(col+2<25) right=col+2; else right=col+1;
        for(int i=up; i<=down; i++){
            for(int j=left; j<=right; j++){
                for(int k=0; k<576; k++){
                    if((game[i][j].state==RED_LINKED || game[i][j].state==BLACK_LINKED) && (all_connections[k][get_an_id(i,j-1)]==2 || all_connections[k][get_an_id(i,j-1)]==1)){
                        int x4=k/24;
                        int y4=k%24;
                        if(check_blocks(row,col,row-2,col+1,i,j-1, x4,y4))
                            flag= -1;
                        }
                    }
                }
        }
        if(flag!=-1) game[row-2][col+1].state=RED_LINKED; 
        game[row-2][col+1].player=1;
        game[row][col].player=1;
        int id1= get_an_id(row-2, col);
        int id2 = get_an_id(row, col-1);
        all_connections[id1][id2]=1;
        all_connections[id2][id1]=1;
        if(flag!=-1)
            flag=1;
    }
    if((row-1>=0 && col+2<25) &&  (game[row-1][col+2].state==RED_UNLINKED||(game[row-1][col+2].state==RED_LINKED))){
        int left,right,up,down;
        if(row-2>=0) up=row-2; else up=row-1;
        if(row+1<=23) down=row+1; else down=row;
        if(col-1>=2) left=col-1; else left=col;
        if(col+3<25) right=col+3; else right=col+2;
        for(int i=up; i<=down; i++){
            for(int j=left; j<=right; j++){
                for(int k=0; k<576; k++){
                    if((game[i][j].state==RED_LINKED || game[i][j].state==BLACK_LINKED) && (all_connections[k][get_an_id(i,j-1)]==2 || all_connections[k][get_an_id(i,j-1)]==1)){
                        int x4=k/24;
                        int y4=k%24;
                        if(check_blocks(row,col,row-1,col+2,i,j-1, x4,y4))
                            flag= -1;
                        }
                    }
                }
        }
        if(flag!=-1) game[row-1][col+2].state=RED_LINKED; 
        game[row-1][col+2].player=1;
        game[row][col].player=1;
        int id1= get_an_id(row-1, col+1);
        int id2 = get_an_id(row, col-1);
        all_connections[id1][id2]=1;
        all_connections[id2][id1]=1;
        if(flag!=-1)
            flag=1;
    }
    if((row+2>=0 && col+1<25) && ((game[row+2][col+1].state==RED_UNLINKED)||(game[row+2][col+1].state==RED_LINKED))){
        int left,right,up,down;
        if(row-1>=0) up=row-1; else up=row;
        if(row+3<=23) down=row+3; else down=row+2;
        if(col-1>=2) left=col-1; else left=col;
        if(col+2<25) right=col+2; else right=col+1;
        for(int i=up; i<=down; i++){
            for(int j=left; j<=right; j++){
                for(int k=0; k<576; k++){
                    if((game[i][j].state==RED_LINKED || game[i][j].state==BLACK_LINKED) && (all_connections[k][get_an_id(i,j-1)]==2 || all_connections[k][get_an_id(i,j-1)]==1)){
                        int x4=k/24;
                        int y4=k%24;
                        if(check_blocks(row,col,row+2,col+1,i,j-1, x4,y4))
                            flag= -1;
                        }
                    }
                }
        }
        if(flag!=-1) game[row+2][col+1].state=RED_LINKED; 
        game[row+2][col+1].player=1;
        game[row][col].player=1;
        int id1= get_an_id(row+2, col);
        int id2 = get_an_id(row, col-1);
        all_connections[id1][id2]=1;
        all_connections[id2][id1]=1;
        if(flag!=-1)
            flag=1;
    }
    if((row+1>=0 && col+2<25 ) && ((game[row+1][col+2].state==RED_UNLINKED)||(game[row+1][col+2].state==RED_LINKED))){
        int left,right,up,down;
        if(row-1>=0) up=row-1; else up=row;
        if(row+2<=23) down=row+2; else down=row+1;
        if(col-1>=2) left=col-1; else left=col-2;
        if(col+3<25) right=col+3; else right=col+2;
        for(int i=up; i<=down; i++){
            for(int j=left; j<=right; j++){
                for(int k=0; k<576; k++){
                    if((game[i][j].state==RED_LINKED || game[i][j].state==BLACK_LINKED) && (all_connections[k][get_an_id(i,j-1)]==2 || all_connections[k][get_an_id(i,j-1)]==1)){
                        int x4=k/24;
                        int y4=k%24;
                        if(check_blocks(row,col,row+1,col+2,i,j-1, x4,y4))
                            flag= -1;
                        }
                    }
                }
        }
        if(flag!=-1) game[row+1][col+2].state=RED_LINKED; 
        game[row+1][col+2].player=1;
        game[row][col].player=1;
        int id1= get_an_id(row+1, col+1);
        int id2 = get_an_id(row, col-1);
        all_connections[id1][id2]=1;
        all_connections[id2][id1]=1;
        if(flag!=-1)
            flag=1;
    }

    
    if(flag==1)
        return 1;
    return 0;
}

int check_for_links_black(int row, int col){
    int flag=0;
    if((row-2>0 && col-1>=1) &&  ((game[row-2][col-1].state==BLACK_UNLINKED)||(game[row-2][col-1].state==BLACK_LINKED))){
        int left,right,up,down;
        if(row-3>0) up=row-3; else up=row-2;
        if(row+1<23) down=row+1; else down=row;
        if(col-2>=1) left=col-2; else left=col-1;
        if(col+1<=25) right=col+1; else right=col;
        for(int i=up; i<=down; i++){
            for(int j=left; j<=right; j++){
                for(int k=0; k<576; k++){
                    if((game[i][j].state==RED_LINKED || game[i][j].state==BLACK_LINKED) && (all_connections[k][get_an_id(i,j-1)]==2 || all_connections[k][get_an_id(i,j-1)]==1)){
                        int x4=k/24;
                        int y4=k%24;
                        if(check_blocks(row,col,row-2,col-1,i,j-1, x4,y4))
                            flag= -1;
                        }
                    }
                }
        }
        if(flag!=-1) game[row-2][col-1].state=BLACK_LINKED; 
        game[row-2][col-1].player=2;
        game[row][col].player=2;
        int id1= get_an_id(row-2, col-2);
        int id2 = get_an_id(row, col-1);
        all_connections[id1][id2]=2;
        all_connections[id2][id1]=2;
        if(flag!=-1)
            flag=1;
    }
    if((row-1>0 && col-2>=1) &&  ((game[row-1][col-2].state==BLACK_UNLINKED)||(game[row-1][col-2].state==BLACK_LINKED))){
        int left,right,up,down;
        if(row-2>0) up=row-2; else up=row-1;
        if(row+1<23) down=row+1; else down=row;
        if(col-3>=1) left=col-3; else left=col-2;
        if(col+1<=25) right=col+1; else right=col;
        for(int i=up; i<=down; i++){
            for(int j=left; j<=right; j++){
                for(int k=0; k<576; k++){
                    if((game[i][j].state==RED_LINKED || game[i][j].state==BLACK_LINKED) && (all_connections[k][get_an_id(i,j-1)]==2 || all_connections[k][get_an_id(i,j-1)]==1)){
                        int x4=k/24;
                        int y4=k%24;
                        if(check_blocks(row,col,row-1,col-2,i,j-1, x4,y4))
                            flag =-1;
                        }
                    }
                }
        }
        if(flag!=-1) game[row-1][col-2].state=BLACK_LINKED; 
        game[row-1][col-2].player=2;
        game[row][col].player=2;
        int id1= get_an_id(row-1, col-3);
        int id2 = get_an_id(row, col-1);
        all_connections[id1][id2]=2;
        all_connections[id2][id1]=2;
        if(flag!=-1)
            flag=1;
    }
    if(row+2<23 && col-1>=1 &&  ((game[row+2][col-1].state==BLACK_UNLINKED)||(game[row+2][col-1].state==BLACK_LINKED))){
         int left,right,up,down;
        if(row-1>=0) up=row-1; else up=row;
        if(row+3<23) down=row+3; else down=row+2;
        if(col-2>=1) left=col-2; else left=col-1;
        if(col+1<=25) right=col+1; else right=col;
        for(int i=up; i<=down; i++){
            for(int j=left; j<=right; j++){
                for(int k=0; k<576; k++){
                    if((game[i][j].state==RED_LINKED || game[i][j].state==BLACK_LINKED) && (all_connections[k][get_an_id(i,j-1)]==2 || all_connections[k][get_an_id(i,j-1)]==1)){
                        int x4=k/24;
                        int y4=k%24;
                        if(check_blocks(row,col,row+2,col-1,i,j-1, x4,y4))
                            flag= -1;
                        }
                    }
                }
        }
        if(flag!=-1) game[row+2][col-1].state=BLACK_LINKED; 
        game[row+2][col-1].player=2;
        game[row][col].player=2;
        int id1= get_an_id(row+2, col-2);
        int id2 = get_an_id(row, col-1);
        all_connections[id1][id2]=2;
        all_connections[id2][id1]=2;
        if(flag!=-1)
            flag=1;
    }
    if(row+1<23 && col-2>=1 &&   ((game[row+1][col-2].state==BLACK_UNLINKED)||(game[row+1][col-2].state==BLACK_LINKED))){
        int left,right,up,down;
        if(row-1>0) up=row-1; else up=row;
        if(row+2<23) down=row+2; else down=row+1;
        if(col-3>=1) left=col-3; else left=col-2;
        if(col+1<=25) right=col+1; else right=col;
        for(int i=up; i<=down; i++){
            for(int j=left; j<=right; j++){
                for(int k=0; k<576; k++){
                    if((game[i][j].state==RED_LINKED || game[i][j].state==BLACK_LINKED) && (all_connections[k][get_an_id(i,j-1)]==2 || all_connections[k][get_an_id(i,j-1)]==1)){
                        int x4=k/24;
                        int y4=k%24;
                        if(check_blocks(row,col,row+1,col-2,i,j-1, x4,y4))
                            flag= -1;
                        }
                    }
                }
        }
        if(flag!=-1) game[row+1][col-2].state=BLACK_LINKED; 
        game[row+1][col-2].player=2;
        game[row][col].player=2;
        int id1= get_an_id(row+1, col-3);
        int id2 = get_an_id(row, col-1);
        all_connections[id1][id2]=2;
        all_connections[id2][id1]=2;
        if(flag!=-1)
            flag=1;
    }
    if(row-2>0 && col+1<=25 &&  ((game[row-2][col+1].state==BLACK_UNLINKED)||(game[row-2][col+1].state==BLACK_LINKED))){
        int left,right,up,down;
        if(row-3>0) up=row-3; else up=row-2;
        if(row+1<23) down=row+1; else down=row;
        if(col-1>=1) left=col-1; else left=col;
        if(col+2<=25) right=col+2; else right=col+1;
        for(int i=up; i<=down; i++){
            for(int j=left; j<=right; j++){
                for(int k=0; k<576; k++){
                    if((game[i][j].state==RED_LINKED || game[i][j].state==BLACK_LINKED) && (all_connections[k][get_an_id(i,j-1)]==2 || all_connections[k][get_an_id(i,j-1)]==1)){
                        int x4=k/24;
                        int y4=k%24;
                        if(check_blocks(row,col,row-2,col+1,i,j-1, x4,y4))
                            flag= -1;
                        }
                    }
                }
        }
        if(flag!=-1) game[row-2][col+1].state=BLACK_LINKED; 
        game[row-2][col+1].player=2;
        game[row][col].player=2;
        int id1= get_an_id(row-2, col);
        int id2 = get_an_id(row, col-1);
        all_connections[id1][id2]=2;
        all_connections[id2][id1]=2;
        if(flag!=-1)
            flag=1;
    }
    if(row-1>0 && col+2<=25 &&  ((game[row-1][col+2].state==BLACK_UNLINKED)||(game[row-1][col+2].state==BLACK_LINKED))){
        int left,right,up,down;
        if(row-2>0) up=row-2; else up=row-1;
        if(row+1<23) down=row+1; else down=row;
        if(col-1>=1) left=col-1; else left=col;
        if(col+3<=25) right=col+3; else right=col+2;
        for(int i=up; i<=down; i++){
            for(int j=left; j<=right; j++){
                for(int k=0; k<576; k++){
                    if((game[i][j].state==RED_LINKED || game[i][j].state==BLACK_LINKED) && (all_connections[k][get_an_id(i,j-1)]==2 || all_connections[k][get_an_id(i,j-1)]==1)){
                        int x4=k/24;
                        int y4=k%24;
                        if(check_blocks(row,col,row-1,col+2,i,j-1, x4,y4))
                            flag= -1;
                        }
                    }
                }
        }
        if(flag!=-1) game[row-1][col+2].state=BLACK_LINKED; 
        game[row-1][col+2].player=2;
        game[row][col].player=2;
         int id1= get_an_id(row-1, col+1);
        int id2 = get_an_id(row, col-1);
        all_connections[id1][id2]=2;
        all_connections[id2][id1]=2;
        if(flag!=-1)
            flag=1;
    }
    if(row+2>0 && col+1<=25 &&  ((game[row+2][col+1].state==BLACK_UNLINKED)||(game[row+2][col+1].state==BLACK_LINKED))){
        int left,right,up,down;
        if(row-1>0) up=row-1; else up=row;
        if(row+3<23) down=row+3; else down=row+2;
        if(col-1>=1) left=col-1; else left=col;
        if(col+2<=25) right=col+2; else right=col+1;
        for(int i=up; i<=down; i++){
            for(int j=left; j<=right; j++){
                for(int k=0; k<576; k++){
                    if((game[i][j].state==RED_LINKED || game[i][j].state==BLACK_LINKED) && (all_connections[k][get_an_id(i,j-1)]==2 || all_connections[k][get_an_id(i,j-1)]==1)){
                        int x4=k/24;
                        int y4=k%24;
                        if(check_blocks(row,col,row+2,col+1,i,j-1, x4,y4))
                            flag= -1;
                        }
                    }
                }
        }
        if(flag!=-1) game[row+2][col+1].state=BLACK_LINKED; 
        game[row+2][col+1].player=2;
        game[row][col].player=2;
         int id1= get_an_id(row+2, col);
        int id2 = get_an_id(row, col-1);
        all_connections[id1][id2]=2;
        all_connections[id2][id1]=2;
        if(flag!=-1)
            flag=1;
    }
    if(row+1>0 && col+2<=25 && ((game[row+1][col+2].state==BLACK_UNLINKED)||(game[row+1][col+2].state==BLACK_LINKED))){
        int left,right,up,down;
        if(row-1>=0) up=row-1; else up=row;
        if(row+2<23) down=row+2; else down=row+1;
        if(col-1>=1) left=col-1; else left=col-2;
        if(col+3<=25) right=col+3; else right=col+2;
        for(int i=up; i<=down; i++){
            for(int j=left; j<=right; j++){
                for(int k=0; k<576; k++){
                    if((game[i][j].state==RED_LINKED || game[i][j].state==BLACK_LINKED) && (all_connections[k][get_an_id(i,j-1)]==2 || all_connections[k][get_an_id(i,j-1)]==1)){
                        int x4=k/24;
                        int y4=k%24;
                        if(check_blocks(row,col,row+1,col+2,i,j-1, x4,y4))
                            flag= -1;
                        }
                    }
                }
        }
        if(flag!=-1) game[row+1][col+2].state=BLACK_LINKED; 
        game[row+1][col+2].player=2;
        game[row][col].player=2;
        int id1= get_an_id(row+1, col+1);
        int id2 = get_an_id(row, col-1);
        all_connections[id1][id2]=2;
        all_connections[id2][id1]=2;
        if(flag!=-1)
            flag=1;
    }
    if(flag==1)
        return 1;
    else
        return 0;
}

/*
int print_adj_to_test(){
    FILE *f;
    char new = '\n';
    f= fopen("adj_mat.txt", "w");
    for(int j=0; j<576; j++){
        for(int i=0; i<576; i++){
            fprintf(f,"%d ", all_connections[j][i]);
        }
        fputc(new, f);
    }
    fclose(f);

    return 0;
}*/

int check_winner_recursion(int index, int visited[576],int player){
    visited[index]=1;
    int row=index/24;
    int col=index%24;
    if((player==2 && col==23 )|| (player==1 && row==23)){
        return 1;
    }
    for(int i=0;i<576; i++){
        if(all_connections[index][i]==player && visited[i]==0){
            if(check_winner_recursion(i,visited,player)){
                return 1;
            }
        }
    }
    return 0;
}
int winner(int player){
    int visited[576];
    for(int i=0; i<576; i++){
        visited[i]=0;
    }
    if(player==2){//black
        for(int x=1; x<=22; x++){
            int index=get_an_id(x,0);
            if(game[x][1].player==2 && visited[index]==0){
                if(check_winner_recursion(index,visited,2)){
                    return 1;
                }
            }
        }
    }
    else if(player==1){
        for(int y=1; y<=22; y++){
            int index=get_an_id(0,y);
            if(game[0][y+1].player==1 && visited[index]==0){
               if(check_winner_recursion(index, visited, 1)){
                    return 1;
                }
            }
        }
    }
    return 0;
}