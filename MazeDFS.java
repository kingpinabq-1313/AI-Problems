public class MazeDFS {
    static int[][] maze = {
        {0,0,0,0},
        {1,1,0,1},
        {0,0,0,0},
        {0,1,1,0}
    };

    static boolean[][] visited = new boolean[4][4];

    static void dfs(int x, int y) {
        if (x<0 || y<0 || x>=4 || y>=4) return;
        if (maze[x][y] == 1 || visited[x][y]) return;

        if (x == 3 && y == 3) {
            System.out.println("Path Found");
            return;
        }

        visited[x][y] = true;

        dfs(x+1, y);
        dfs(x-1, y);
        dfs(x, y+1);
        dfs(x, y-1);
    }

    public static void main(String[] args) {
        dfs(0,0);
    }
}