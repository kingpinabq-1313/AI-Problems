import java.util.*;

public class GraphBFS {
    public static void main(String[] args) {
        List<List<Integer>> graph = new ArrayList<>();

        for (int i=0;i<5;i++) graph.add(new ArrayList<>());

        graph.get(0).add(1);
        graph.get(0).add(2);
        graph.get(1).add(3);
        graph.get(2).add(4);

        Queue<Integer> q = new LinkedList<>();
        boolean[] visited = new boolean[5];

        q.add(0);

        while (!q.isEmpty()) {
            int node = q.poll();

            if (visited[node]) continue;
            visited[node] = true;

            System.out.print(node + " ");

            for (int nei : graph.get(node)) {
                q.add(nei);
            }
        }
    }
}