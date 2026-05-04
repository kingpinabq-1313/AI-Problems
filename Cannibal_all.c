#include<stdio.h>

int visited[4][4][2];
int queue[100][3], front, rear;
int states[100][3], g[100], f[100], hval[100];
int limit = 10;

// check valid state
int isValid(int m, int c){
    if(m < 0 || c < 0 || m > 3 || c > 3) return 0;
    if(m > 0 && m < c) return 0;

    int mr = 3 - m, cr = 3 - c;
    if(mr > 0 && mr < cr) return 0;

    return 1;
}

// heuristic
int h(int m, int c){
    return m + c;
}

// reset arrays
void reset(){
    front = rear = 0;

    for(int i=0;i<4;i++)
        for(int j=0;j<4;j++)
            for(int k=0;k<2;k++)
                visited[i][j][k] = 0;
}

// BFS
void bfs(){
    reset();

    queue[rear][0]=3; queue[rear][1]=3; queue[rear][2]=1;
    rear++;
    visited[3][3][1]=1;

    while(front < rear){
        int m=queue[front][0], c=queue[front][1], b=queue[front][2];
        front++;

        printf("(%d,%d,%d)\n",m,c,b);

        if(m==0 && c==0 && b==0){
            printf("Goal reached\n");
            return;
        }

        int move[5][2]={{1,0},{2,0},{0,1},{0,2},{1,1}};

        for(int i=0;i<5;i++){
            int nm = (b==1)? m-move[i][0] : m+move[i][0];
            int nc = (b==1)? c-move[i][1] : c+move[i][1];
            int nb = 1-b;

            if(isValid(nm,nc) && !visited[nm][nc][nb]){
                queue[rear][0]=nm;
                queue[rear][1]=nc;
                queue[rear][2]=nb;
                rear++;
                visited[nm][nc][nb]=1;
            }
        }
    }
}

// DFS
void dfs(int m,int c,int b){
    if(visited[m][c][b]) return;

    printf("(%d,%d,%d)\n",m,c,b);

    if(m==0 && c==0 && b==0){
        printf("Goal reached\n");
        return;
    }

    visited[m][c][b]=1;

    int move[5][2]={{1,0},{2,0},{0,1},{0,2},{1,1}};

    for(int i=0;i<5;i++){
        int nm = (b==1)? m-move[i][0] : m+move[i][0];
        int nc = (b==1)? c-move[i][1] : c+move[i][1];
        int nb = 1-b;

        if(isValid(nm,nc))
            dfs(nm,nc,nb);
    }
}

// DLS
void dls(int m,int c,int b,int depth){
    if(depth > limit || visited[m][c][b]) return;

    printf("(%d,%d,%d)\n",m,c,b);

    if(m==0 && c==0 && b==0){
        printf("Goal reached\n");
        return;
    }

    visited[m][c][b]=1;

    int move[5][2]={{1,0},{2,0},{0,1},{0,2},{1,1}};

    for(int i=0;i<5;i++){
        int nm = (b==1)? m-move[i][0] : m+move[i][0];
        int nc = (b==1)? c-move[i][1] : c+move[i][1];
        int nb = 1-b;

        if(isValid(nm,nc))
            dls(nm,nc,nb,depth+1);
    }
}

// find min for Best First / A*
int findmin(int arr[]){
    int min=999, idx=-1;

    for(int i=0;i<rear;i++){
        if(!visited[states[i][0]][states[i][1]][states[i][2]] && arr[i] < min){
            min = arr[i];
            idx = i;
        }
    }
    return idx;
}

// Best First Search
void bestfirst(){
    reset();

    states[rear][0]=3; states[rear][1]=3; states[rear][2]=1;
    hval[rear]=h(3,3);
    rear++;

    while(1){
        int idx=findmin(hval);
        if(idx==-1) break;

        int m=states[idx][0], c=states[idx][1], b=states[idx][2];
        visited[m][c][b]=1;

        printf("(%d,%d,%d)\n",m,c,b);

        if(m==0 && c==0 && b==0){
            printf("Goal reached\n");
            return;
        }

        int move[5][2]={{1,0},{2,0},{0,1},{0,2},{1,1}};

        for(int i=0;i<5;i++){
            int nm = (b==1)? m-move[i][0] : m+move[i][0];
            int nc = (b==1)? c-move[i][1] : c+move[i][1];
            int nb = 1-b;

            if(isValid(nm,nc)){
                states[rear][0]=nm;
                states[rear][1]=nc;
                states[rear][2]=nb;
                hval[rear]=h(nm,nc);
                rear++;
            }
        }
    }
}

// A*
void astar(){
    reset();

    states[rear][0]=3; states[rear][1]=3; states[rear][2]=1;
    g[rear]=0;
    f[rear]=h(3,3);
    rear++;

    while(1){
        int idx=findmin(f);
        if(idx==-1) break;

        int m=states[idx][0], c=states[idx][1], b=states[idx][2];
        visited[m][c][b]=1;

        printf("(%d,%d,%d)\n",m,c,b);

        if(m==0 && c==0 && b==0){
            printf("Goal reached\n");
            return;
        }

        int move[5][2]={{1,0},{2,0},{0,1},{0,2},{1,1}};

        for(int i=0;i<5;i++){
            int nm = (b==1)? m-move[i][0] : m+move[i][0];
            int nc = (b==1)? c-move[i][1] : c+move[i][1];
            int nb = 1-b;

            if(isValid(nm,nc)){
                states[rear][0]=nm;
                states[rear][1]=nc;
                states[rear][2]=nb;

                g[rear]=g[idx]+1;
                f[rear]=g[rear]+h(nm,nc);
                rear++;
            }
        }
    }
}

int main(){
    int ch;

    printf("\n1.BFS\n2.DFS\n3.DLS\n4.Best First\n5.A*\nEnter choice: ");
    scanf("%d",&ch);

    switch(ch){
        case 1: bfs(); break;
        case 2: reset(); dfs(3,3,1); break;
        case 3: reset(); dls(3,3,1,0); break;
        case 4: bestfirst(); break;
        case 5: astar(); break;
        default: printf("Invalid choice");
    }

    return 0;
}