#include <stdio.h>
#include <stdlib.h>

#define N 4
#define MAX 100

// ---------- COMMON ----------
void printBoard(int state[]){
    for(int i=0;i<N;i++){
        for(int j=0;j<N;j++){
            if(state[i]==j) printf("Q ");
            else printf(". ");
        }
        printf("\n");
    }
    printf("\n");
}

int isSafe(int state[], int row, int col){
    for(int i=0;i<row;i++){
        if(state[i]==col || abs(state[i]-col)==abs(i-row))
            return 0;
    }
    return 1;
}

// ---------- DFS ----------
void dfs(int state[], int row){
    if(row==N){
        printBoard(state);
        return;
    }

    for(int col=0;col<N;col++){
        if(isSafe(state,row,col)){
            state[row]=col;
            dfs(state,row+1);
            state[row]=-1;
        }
    }
}

// ---------- DLS ----------
void dls(int state[], int row, int limit){
    if(row>limit) return;

    if(row==N){
        printBoard(state);
        return;
    }

    for(int col=0;col<N;col++){
        if(isSafe(state,row,col)){
            state[row]=col;
            dls(state,row+1,limit);
            state[row]=-1;
        }
    }
}

// ---------- BFS ----------
void bfs(){
    int queue[MAX][N], front=0, rear=0;

    int init[N];
    for(int i=0;i<N;i++) init[i]=-1;
    for(int i=0;i<N;i++) queue[rear][i]=init[i];
    rear++;

    while(front<rear){
        int state[N];
        for(int i=0;i<N;i++) state[i]=queue[front][i];
        front++;

        int row=0;
        while(row<N && state[row]!=-1) row++;

        if(row==N){
            printBoard(state);
            return;
        }

        for(int col=0;col<N;col++){
            if(isSafe(state,row,col)){
                int newState[N];
                for(int i=0;i<N;i++) newState[i]=state[i];
                newState[row]=col;

                for(int i=0;i<N;i++) queue[rear][i]=newState[i];
                rear++;
            }
        }
    }
}

// ---------- HEURISTIC ----------
int h(int state[]){
    int c=0;
    for(int i=0;i<N;i++){
        for(int j=i+1;j<N;j++){
            if(state[i]==state[j] || abs(state[i]-state[j])==abs(i-j))
                c++;
        }
    }
    return c;
}

// ---------- BEST FIRST ----------
void bestFirst(){
    int states[MAX][N], hval[MAX], visited[MAX]={0}, rear=0;

    int start[N];
    for(int i=0;i<N;i++) start[i]=i;

    for(int i=0;i<N;i++) states[rear][i]=start[i];
    hval[rear]=h(start);
    rear++;

    while(1){
        int min=999, idx=-1;

        for(int i=0;i<rear;i++)
            if(!visited[i] && hval[i]<min)
                min=hval[i], idx=i;

        if(idx==-1) break;
        visited[idx]=1;

        int *state=states[idx];

        if(h(state)==0){
            printBoard(state);
            return;
        }

        for(int i=0;i<N;i++){
            for(int j=i+1;j<N;j++){
                int newState[N];
                for(int k=0;k<N;k++) newState[k]=state[k];

                int t=newState[i];
                newState[i]=newState[j];
                newState[j]=t;

                for(int k=0;k<N;k++) states[rear][k]=newState[k];
                hval[rear]=h(newState);
                rear++;
            }
        }
    }
}

// ---------- A* ----------
void astar(){
    int states[MAX][N], g[MAX], f[MAX], visited[MAX]={0}, rear=0;

    int start[N];
    for(int i=0;i<N;i++) start[i]=i;

    for(int i=0;i<N;i++) states[rear][i]=start[i];
    g[rear]=0;
    f[rear]=h(start);
    rear++;

    while(1){
        int min=999, idx=-1;

        for(int i=0;i<rear;i++)
            if(!visited[i] && f[i]<min)
                min=f[i], idx=i;

        if(idx==-1) break;
        visited[idx]=1;

        int *state=states[idx];

        if(h(state)==0){
            printBoard(state);
            return;
        }

        for(int i=0;i<N;i++){
            for(int j=i+1;j<N;j++){
                int newState[N];
                for(int k=0;k<N;k++) newState[k]=state[k];

                int t=newState[i];
                newState[i]=newState[j];
                newState[j]=t;

                for(int k=0;k<N;k++) states[rear][k]=newState[k];
                g[rear]=g[idx]+1;
                f[rear]=g[rear]+h(newState);
                rear++;
            }
        }
    }
}

// ---------- MAIN ----------
int main(){
    int choice;
    int state[N];

    for(int i=0;i<N;i++) state[i]=-1;

    printf("1. DFS\n2. DLS\n3. BFS\n4. Best First\n5. A*\n");
    printf("Enter choice: ");
    scanf("%d",&choice);

    switch(choice){
        case 1: dfs(state,0); break;
        case 2: dls(state,0,N); break;
        case 3: bfs(); break;
        case 4: bestFirst(); break;
        case 5: astar(); break;
        default: printf("Invalid choice");
    }

    return 0;
}