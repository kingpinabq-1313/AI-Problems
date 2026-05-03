import java.util.*;

public class MazeBFS {
    static int[][] maze = {
        {0,0,0,0},
        {1,1,0,1},
        {0,0,0,0},
        {0,1,1,0}
    };

    static int[] dx = {1,-1,0,0};
    static int[] dy = {0,0,1,-1};

    public static void main(String[] args) {
        Queue<int[]> q = new LinkedList<>();
        boolean[][] visited = new boolean[4][4];

        q.add(new int[]{0,0});

        while (!q.isEmpty()) {
            int[] cur = q.poll();
            int x = cur[0], y = cur[1];

            if (x == 3 && y == 3) {
                System.out.println("Path Found");
                return;
            }

            for (int i=0;i<4;i++) {
                int nx = x + dx[i];
                int ny = y + dy[i];

                if (nx>=0 && ny>=0 && nx<4 && ny<4 &&
                    maze[nx][ny]==0 && !visited[nx][ny]) {

                    visited[nx][ny] = true;
                    q.add(new int[]{nx, ny});
                }
            }
        }
    }
}