public class GraphColoring {
    static int V = 4;
    static int[][] graph = {
        {0,1,1,1},
        {1,0,1,0},
        {1,1,0,1},
        {1,0,1,0}
    };

    static int m = 3; // colors

    public static void main(String[] args) {
        int[] color = new int[V];
        solve(color, 0);
    }

    static void solve(int[] color, int node) {
        if (node == V) {
            print(color);
            return;
        }

        for (int c = 1; c <= m; c++) {
            if (isSafe(color, node, c)) {
                color[node] = c;
                solve(color, node + 1);
            }
        }
    }

    static boolean isSafe(int[] color, int node, int c) {
        for (int i = 0; i < V; i++) {
            if (graph[node][i] == 1 && color[i] == c)
                return false;
        }
        return true;
    }

    static void print(int[] color) {
        for (int c : color)
            System.out.print(c + " ");
        System.out.println();
    }
}