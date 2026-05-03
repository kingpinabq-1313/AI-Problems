import java.util.*;

class Cell {
    int x, y, g, h;

    Cell(int x, int y, int g, int h) {
        this.x = x;
        this.y = y;
        this.g = g;
        this.h = h;
    }
}

public class MazeAStar {
    static int[][] maze = {
        {0,0,0},
        {1,0,1},
        {0,0,0}
    };

    static int goalX = 2, goalY = 2;

    public static void main(String[] args) {
        PriorityQueue<Cell> pq = new PriorityQueue<>(
            (a,b) -> (a.g + a.h) - (b.g + b.h)
        );

        boolean[][] visited = new boolean[3][3];

        pq.add(new Cell(0,0,0,heuristic(0,0)));

        int[] dx = {1,-1,0,0};
        int[] dy = {0,0,1,-1};

        while (!pq.isEmpty()) {
            Cell cur = pq.poll();

            if (cur.x == goalX && cur.y == goalY) {
                System.out.println("Path Found");
                return;
            }

            if (visited[cur.x][cur.y]) continue;
            visited[cur.x][cur.y] = true;

            for (int i=0;i<4;i++) {
                int nx = cur.x + dx[i];
                int ny = cur.y + dy[i];

                if (nx>=0 && ny>=0 && nx<3 && ny<3 && maze[nx][ny]==0) {
                    pq.add(new Cell(nx, ny, cur.g+1, heuristic(nx,ny)));
                }
            }
        }
    }

    static int heuristic(int x, int y) {
        return Math.abs(goalX-x) + Math.abs(goalY-y);
    }
}