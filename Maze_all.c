#include<stdio.h>
#include<stdlib.h>

#define MAX 10

int maze[MAX][MAX], visited[MAX][MAX];
int n, m, goalx, goaly, limit;
int dir[4][2]={{1,0},{-1,0},{0,1},{0,-1}};

//////////////////// DFS ////////////////////
void dfs(int x,int y){
    if(x<0||y<0||x>=n||y>=m||maze[x][y]==0||visited[x][y]) return;

    printf("(%d,%d) ",x,y);
    visited[x][y]=1;

    for(int i=0;i<4;i++)
        dfs(x+dir[i][0], y+dir[i][1]);
}

//////////////////// DLS ////////////////////
void dls(int x,int y,int depth){
    if(depth>limit) return;
    if(x<0||y<0||x>=n||y>=m||maze[x][y]==0||visited[x][y]) return;

    printf("(%d,%d) ",x,y);
    visited[x][y]=1;

    for(int i=0;i<4;i++)
        dls(x+dir[i][0], y+dir[i][1], depth+1);
}

//////////////////// BFS ////////////////////
void bfs(int sx,int sy){
    int q[MAX*MAX][2], front=0,rear=0;

    q[rear][0]=sx; q[rear][1]=sy; rear++;
    visited[sx][sy]=1;

    while(front<rear){
        int x=q[front][0], y=q[front][1]; front++;
        printf("(%d,%d) ",x,y);

        for(int i=0;i<4;i++){
            int nx=x+dir[i][0], ny=y+dir[i][1];

            if(nx>=0&&ny>=0&&nx<n&&ny<m&&maze[nx][ny]==1&&!visited[nx][ny]){
                q[rear][0]=nx; q[rear][1]=ny; rear++;
                visited[nx][ny]=1;
            }
        }
    }
}

//////////////////// A* ////////////////////
int g[MAX][MAX], f[MAX][MAX];

int h(int x,int y){
    return abs(x-goalx)+abs(y-goaly);
}

void astar(int sx,int sy){
    for(int i=0;i<n;i++)
        for(int j=0;j<m;j++){
            g[i][j]=f[i][j]=999;
            visited[i][j]=0;
        }

    g[sx][sy]=0;
    f[sx][sy]=h(sx,sy);

    while(1){
        int min=999,x=-1,y=-1;

        for(int i=0;i<n;i++)
            for(int j=0;j<m;j++)
                if(!visited[i][j] && f[i][j]<min){
                    min=f[i][j]; x=i; y=j;
                }

        if(x==-1) break;

        printf("(%d,%d) ",x,y);
        visited[x][y]=1;

        if(x==goalx && y==goaly) break;

        for(int i=0;i<4;i++){
            int nx=x+dir[i][0], ny=y+dir[i][1];

            if(nx>=0&&ny>=0&&nx<n&&ny<m&&maze[nx][ny]==1&&!visited[nx][ny]){
                int newg=g[x][y]+1;

                if(newg<g[nx][ny]){
                    g[nx][ny]=newg;
                    f[nx][ny]=g[nx][ny]+h(nx,ny);
                }
            }
        }
    }
}

//////////////////// BEST FIRST ////////////////////
void bestFirst(int sx,int sy){
    int f[MAX][MAX];

    for(int i=0;i<n;i++)
        for(int j=0;j<m;j++){
            f[i][j]=999;
            visited[i][j]=0;
        }

    f[sx][sy]=h(sx,sy);

    while(1){
        int min=999,x=-1,y=-1;

        for(int i=0;i<n;i++)
            for(int j=0;j<m;j++)
                if(!visited[i][j] && f[i][j]<min){
                    min=f[i][j]; x=i; y=j;
                }

        if(x==-1) break;

        printf("(%d,%d) ",x,y);
        visited[x][y]=1;

        if(x==goalx && y==goaly) break;

        for(int i=0;i<4;i++){
            int nx=x+dir[i][0], ny=y+dir[i][1];

            if(nx>=0&&ny>=0&&nx<n&&ny<m&&maze[nx][ny]==1&&!visited[nx][ny]){
                f[nx][ny]=h(nx,ny);   // only heuristic
            }
        }
    }
}

//////////////////// MAIN ////////////////////
int main(){
    int sx, sy, choice;

    printf("Enter rows and cols: ");
    scanf("%d%d",&n,&m);

    printf("Enter maze (1=path,0=wall):\n");
    for(int i=0;i<n;i++)
        for(int j=0;j<m;j++){
            scanf("%d",&maze[i][j]);
            visited[i][j]=0;
        }

    printf("Enter start (sx sy): ");
    scanf("%d%d",&sx,&sy);

    printf("\n1.DFS  2.BFS  3.DLS  4.A*  5.Best First\nChoose: ");
    scanf("%d",&choice);

    switch(choice){
        case 1:
            dfs(sx,sy);
            break;

        case 2:
            bfs(sx,sy);
            break;

        case 3:
            printf("Enter depth limit: ");
            scanf("%d",&limit);
            dls(sx,sy,0);
            break;

        case 4:
            printf("Enter goal (x y): ");
            scanf("%d%d",&goalx,&goaly);
            astar(sx,sy);
            break;

        case 5:
            printf("Enter goal (x y): ");
            scanf("%d%d",&goalx,&goaly);
            bestFirst(sx,sy);
            break;

        default:
            printf("Invalid choice");
    }

    return 0;
}