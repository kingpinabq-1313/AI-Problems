import java.util.*;

public class DFS {

    static ArrayList<ArrayList<Integer>> graph = new ArrayList<>();
    static boolean[] visited = new boolean[5];

    static void dfs(int node) {
        if (visited[node]) return;

        visited[node] = true;
        System.out.print(node + " ");

        for (int neighbor : graph.get(node)) {
            dfs(neighbor);
        }
    }

    public static void main(String[] args) {

        // create graph
        for (int i = 0; i < 5; i++) {
            graph.add(new ArrayList<>());
        }

        // edges
        graph.get(0).add(1);
        graph.get(0).add(2);
        graph.get(1).add(3);
        graph.get(2).add(4);

        // start DFS from node 0
        dfs(0);
    }
}