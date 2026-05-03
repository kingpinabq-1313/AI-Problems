public class MazeDLS {
    static int[][] maze = {
        {0,0,0},
        {1,0,1},
        {0,0,0}
    };

    static boolean[][] visited = new boolean[3][3];

    static void dls(int x, int y, int depth) {
        if (x<0 || y<0 || x>=3 || y>=3) return;
        if (maze[x][y]==1 || visited[x][y]) return;

        if (x==2 && y==2) {
            System.out.println("Found");
            return;
        }

        if (depth == 0) return;

        visited[x][y] = true;

        dls(x+1,y,depth-1);
        dls(x-1,y,depth-1);
        dls(x,y+1,depth-1);
        dls(x,y-1,depth-1);
    }

    public static void main(String[] args) {
        dls(0,0,4);
    }
}