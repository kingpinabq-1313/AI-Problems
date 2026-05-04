#include <stdio.h>
#include <stdlib.h>

#define N 3
#define MAX 100

int states[MAX][N][N], g[MAX], f[MAX], hval[MAX], visited[MAX];
int front=0, rear=0, limit=5;

// ---------- COMMON FUNCTIONS ----------
void copy(int a[N][N], int b[N][N]){
    for(int i=0;i<N;i++)
        for(int j=0;j<N;j++)
            b[i][j]=a[i][j];
}

int isGoal(int a[N][N]){
    int goal[N][N]={{1,2,3},{4,5,6},{7,8,0}};
    for(int i=0;i<N;i++)
        for(int j=0;j<N;j++)
            if(a[i][j]!=goal[i][j]) return 0;
    return 1;
}

void findBlank(int a[N][N], int *x, int *y){
    for(int i=0;i<N;i++)
        for(int j=0;j<N;j++)
            if(a[i][j]==0){ *x=i; *y=j; }
}

int h(int a[N][N]){
    int goal[N][N]={{1,2,3},{4,5,6},{7,8,0}}, c=0;
    for(int i=0;i<N;i++)
        for(int j=0;j<N;j++)
            if(a[i][j]!=goal[i][j] && a[i][j]!=0) c++;
    return c;
}

int findMinF(){
    int min=999, idx=-1;
    for(int i=0;i<rear;i++)
        if(!visited[i] && f[i]<min)
            min=f[i], idx=i;
    return idx;
}

int findMinH(){
    int min=999, idx=-1;
    for(int i=0;i<rear;i++)
        if(!visited[i] && hval[i]<min)
            min=hval[i], idx=i;
    return idx;
}

// ---------- BFS ----------
void bfs(int start[N][N]){
    copy(start, states[rear++]);

    while(front<rear){
        int cur[N][N];
        copy(states[front++], cur);

        if(isGoal(cur)){ printf("Goal Found (BFS)\n"); return; }

        int x,y; findBlank(cur,&x,&y);
        int d[4][2]={{1,0},{-1,0},{0,1},{0,-1}};

        for(int i=0;i<4;i++){
            int nx=x+d[i][0], ny=y+d[i][1];
            if(nx>=0&&nx<N&&ny>=0&&ny<N){
                int next[N][N]; copy(cur,next);
                int t=next[x][y]; next[x][y]=next[nx][ny]; next[nx][ny]=t;
                copy(next, states[rear++]);
            }
        }
    }
}

// ---------- DFS ----------
void dfs(int a[N][N], int depth){
    if(depth>10) return;
    if(isGoal(a)){ printf("Goal Found (DFS)\n"); return; }

    int x,y; findBlank(a,&x,&y);
    int d[4][2]={{1,0},{-1,0},{0,1},{0,-1}};

    for(int i=0;i<4;i++){
        int nx=x+d[i][0], ny=y+d[i][1];
        if(nx>=0&&nx<N&&ny>=0&&ny<N){
            int next[N][N]; copy(a,next);
            int t=next[x][y]; next[x][y]=next[nx][ny]; next[nx][ny]=t;
            dfs(next, depth+1);
        }
    }
}

// ---------- DLS ----------
void dls(int a[N][N], int depth){
    if(depth>limit) return;
    if(isGoal(a)){ printf("Goal Found (DLS)\n"); return; }

    int x,y; findBlank(a,&x,&y);
    int d[4][2]={{1,0},{-1,0},{0,1},{0,-1}};

    for(int i=0;i<4;i++){
        int nx=x+d[i][0], ny=y+d[i][1];
        if(nx>=0&&nx<N&&ny>=0&&ny<N){
            int next[N][N]; copy(a,next);
            int t=next[x][y]; next[x][y]=next[nx][ny]; next[nx][ny]=t;
            dls(next, depth+1);
        }
    }
}

// ---------- BEST FIRST ----------
void bestfirst(int start[N][N]){
    copy(start, states[rear]);
    hval[rear++] = h(start);

    while(1){
        int idx = findMinH();
        if(idx==-1) break;

        visited[idx]=1;
        int cur[N][N]; copy(states[idx], cur);

        if(isGoal(cur)){ printf("Goal Found (Best First)\n"); return; }

        int x,y; findBlank(cur,&x,&y);
        int d[4][2]={{1,0},{-1,0},{0,1},{0,-1}};

        for(int i=0;i<4;i++){
            int nx=x+d[i][0], ny=y+d[i][1];
            if(nx>=0&&nx<N&&ny>=0&&ny<N){
                int next[N][N]; copy(cur,next);
                int t=next[x][y]; next[x][y]=next[nx][ny]; next[nx][ny]=t;
                copy(next, states[rear]);
                hval[rear++] = h(next);
            }
        }
    }
}

// ---------- A* ----------
void astar(int start[N][N]){
    copy(start, states[rear]);
    g[rear]=0; f[rear]=h(start); rear++;

    while(1){
        int idx=findMinF();
        if(idx==-1) break;

        visited[idx]=1;
        int cur[N][N]; copy(states[idx], cur);

        if(isGoal(cur)){ printf("Goal Found (A*)\n"); return; }

        int x,y; findBlank(cur,&x,&y);
        int d[4][2]={{1,0},{-1,0},{0,1},{0,-1}};

        for(int i=0;i<4;i++){
            int nx=x+d[i][0], ny=y+d[i][1];
            if(nx>=0&&nx<N&&ny>=0&&ny<N){
                int next[N][N]; copy(cur,next);
                int t=next[x][y]; next[x][y]=next[nx][ny]; next[nx][ny]=t;

                copy(next, states[rear]);
                g[rear]=g[idx]+1;
                f[rear]=g[rear]+h(next);
                rear++;
            }
        }
    }
}

// ---------- MAIN ----------
int main(){
    int start[N][N]={{1,2,3},{4,0,6},{7,5,8}};
    int ch;

    printf("\n1.BFS 2.DFS 3.DLS 4.BestFirst 5.A*\nEnter choice: ");
    scanf("%d",&ch);

    switch(ch){
        case 1: bfs(start); break;
        case 2: dfs(start,0); break;
        case 3: dls(start,0); break;
        case 4: bestfirst(start); break;
        case 5: astar(start); break;
        default: printf("Invalid choice");
    }
}