import java.util.*;

class Node {
    int v, g, h;

    Node(int v, int g, int h) {
        this.v = v;
        this.g = g;
        this.h = h;
    }
}

public class GraphAStar {
    static List<List<Integer>> graph = new ArrayList<>();

    public static void main(String[] args) {
        for (int i=0;i<5;i++) graph.add(new ArrayList<>());

        graph.get(0).add(1);
        graph.get(0).add(2);
        graph.get(1).add(3);
        graph.get(2).add(4);

        PriorityQueue<Node> pq = new PriorityQueue<>(
            (a,b) -> (a.g + a.h) - (b.g + b.h)
        );

        boolean[] visited = new boolean[5];

        pq.add(new Node(0,0,heuristic(0)));

        while (!pq.isEmpty()) {
            Node cur = pq.poll();

            if (visited[cur.v]) continue;
            visited[cur.v] = true;

            System.out.print(cur.v + " ");

            for (int nei : graph.get(cur.v)) {
                pq.add(new Node(nei, cur.g+1, heuristic(nei)));
            }
        }
    }

    static int heuristic(int x) {
        return Math.abs(4 - x); // goal = 4
    }
}