#include<stdio.h>
#include<stdlib.h>

#define MAX 10

int visited[MAX][MAX], g[MAX][MAX], f[MAX][MAX], hval[MAX][MAX];
int goal;

// heuristic
int h(int x,int y){
    return abs(x-goal)+abs(y-goal);
}

// find min for A*
void findminA(int *x,int *y){
    int min=999; *x=-1; *y=-1;
    for(int i=0;i<MAX;i++)
        for(int j=0;j<MAX;j++)
            if(!visited[i][j] && f[i][j]<min){
                min=f[i][j]; *x=i; *y=j;
            }
}

// find min for Best First
void findminH(int *x,int *y){
    int min=999; *x=-1; *y=-1;
    for(int i=0;i<MAX;i++)
        for(int j=0;j<MAX;j++)
            if(!visited[i][j] && hval[i][j]<min){
                min=hval[i][j]; *x=i; *y=j;
            }
}

// ---------- DFS ----------
void dfs(int x,int y,int capA,int capB){
    if(visited[x][y]) return;

    printf("(%d,%d) ",x,y);
    if(x==goal||y==goal){ printf("\nGoal\n"); return; }

    visited[x][y]=1;
    int t;

    dfs(capA,y,capA,capB);
    dfs(x,capB,capA,capB);
    dfs(0,y,capA,capB);
    dfs(x,0,capA,capB);

    t=(x<capB-y)?x:capB-y;
    dfs(x-t,y+t,capA,capB);

    t=(y<capA-x)?y:capA-x;
    dfs(x+t,y-t,capA,capB);
}

// ---------- DLS ----------
void dls(int x,int y,int capA,int capB,int limit){
    if(limit<0||visited[x][y]) return;

    printf("(%d,%d) ",x,y);
    if(x==goal||y==goal){ printf("\nGoal\n"); return; }

    visited[x][y]=1;
    int t;

    dls(capA,y,capA,capB,limit-1);
    dls(x,capB,capA,capB,limit-1);
    dls(0,y,capA,capB,limit-1);
    dls(x,0,capA,capB,limit-1);

    t=(x<capB-y)?x:capB-y;
    dls(x-t,y+t,capA,capB,limit-1);

    t=(y<capA-x)?y:capA-x;
    dls(x+t,y-t,capA,capB,limit-1);
}

// ---------- BFS ----------
void bfs(int capA,int capB){
    int q[100][2],f1=0,r=0;

    q[r][0]=0; q[r][1]=0; r++;
    visited[0][0]=1;

    while(f1<r){
        int x=q[f1][0],y=q[f1][1]; f1++;

        printf("(%d,%d) ",x,y);
        if(x==goal||y==goal){ printf("\nGoal\n"); return; }

        int t,nx,ny;

        if(!visited[capA][y]){ q[r][0]=capA;q[r][1]=y;r++;visited[capA][y]=1;}
        if(!visited[x][capB]){ q[r][0]=x;q[r][1]=capB;r++;visited[x][capB]=1;}
        if(!visited[0][y]){ q[r][0]=0;q[r][1]=y;r++;visited[0][y]=1;}
        if(!visited[x][0]){ q[r][0]=x;q[r][1]=0;r++;visited[x][0]=1;}

        t=(x<capB-y)?x:capB-y; nx=x-t; ny=y+t;
        if(!visited[nx][ny]){ q[r][0]=nx;q[r][1]=ny;r++;visited[nx][ny]=1;}

        t=(y<capA-x)?y:capA-x; nx=x+t; ny=y-t;
        if(!visited[nx][ny]){ q[r][0]=nx;q[r][1]=ny;r++;visited[nx][ny]=1;}
    }
}

// ---------- Best First ----------
void bestfirst(int capA,int capB){
    for(int i=0;i<MAX;i++)
        for(int j=0;j<MAX;j++)
            hval[i][j]=999;

    hval[0][0]=h(0,0);

    int x,y,t,nx,ny;

    while(1){
        findminH(&x,&y);
        if(x==-1) break;

        printf("(%d,%d) ",x,y);
        visited[x][y]=1;

        if(x==goal||y==goal){ printf("\nGoal\n"); return; }

        if(!visited[capA][y]) hval[capA][y]=h(capA,y);
        if(!visited[x][capB]) hval[x][capB]=h(x,capB);
        if(!visited[0][y]) hval[0][y]=h(0,y);
        if(!visited[x][0]) hval[x][0]=h(x,0);

        t=(x<capB-y)?x:capB-y; nx=x-t; ny=y+t;
        if(!visited[nx][ny]) hval[nx][ny]=h(nx,ny);

        t=(y<capA-x)?y:capA-x; nx=x+t; ny=y-t;
        if(!visited[nx][ny]) hval[nx][ny]=h(nx,ny);
    }
}

// ---------- A* ----------
void astar(int capA,int capB){
    for(int i=0;i<MAX;i++)
        for(int j=0;j<MAX;j++)
            g[i][j]=f[i][j]=999;

    g[0][0]=0;
    f[0][0]=h(0,0);

    int x,y,t,nx,ny;

    while(1){
        findminA(&x,&y);
        if(x==-1) break;

        printf("(%d,%d) ",x,y);
        visited[x][y]=1;

        if(x==goal||y==goal){ printf("\nGoal\n"); return; }

        int newg;

        if(!visited[capA][y]){
            newg=g[x][y]+1;
            if(newg<g[capA][y]){
                g[capA][y]=newg;
                f[capA][y]=newg+h(capA,y);
            }
        }

        if(!visited[x][capB]){
            newg=g[x][y]+1;
            if(newg<g[x][capB]){
                g[x][capB]=newg;
                f[x][capB]=newg+h(x,capB);
            }
        }

        if(!visited[0][y]){
            newg=g[x][y]+1;
            if(newg<g[0][y]){
                g[0][y]=newg;
                f[0][y]=newg+h(0,y);
            }
        }

        if(!visited[x][0]){
            newg=g[x][y]+1;
            if(newg<g[x][0]){
                g[x][0]=newg;
                f[x][0]=newg+h(x,0);
            }
        }

        t=(x<capB-y)?x:capB-y; nx=x-t; ny=y+t;
        if(!visited[nx][ny]){
            newg=g[x][y]+1;
            if(newg<g[nx][ny]){
                g[nx][ny]=newg;
                f[nx][ny]=newg+h(nx,ny);
            }
        }

        t=(y<capA-x)?y:capA-x; nx=x+t; ny=y-t;
        if(!visited[nx][ny]){
            newg=g[x][y]+1;
            if(newg<g[nx][ny]){
                g[nx][ny]=newg;
                f[nx][ny]=newg+h(nx,ny);
            }
        }
    }
}

// ---------- MAIN ----------
int main(){
    int capA=4, capB=3, choice, limit;
    goal=2;

    printf("1.DFS 2.BFS 3.DLS 4.BestFS 5.A*\nEnter: ");
    scanf("%d",&choice);

    for(int i=0;i<MAX;i++)
        for(int j=0;j<MAX;j++)
            visited[i][j]=0;

    switch(choice){
        case 1: dfs(0,0,capA,capB); break;
        case 2: bfs(capA,capB); break;
        case 3: printf("Limit: "); scanf("%d",&limit);
                dls(0,0,capA,capB,limit); break;
        case 4: bestfirst(capA,capB); break;
        case 5: astar(capA,capB); break;
        default: printf("Invalid");
    }
    return 0;
}