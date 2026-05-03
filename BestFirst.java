import java.util.*;

class Node {
    int state, h;

    Node(int s, int h) {
        this.state = s;
        this.h = h;
    }
}

public class BestFirst {
    public static void main(String[] args) {
        PriorityQueue<Node> pq = new PriorityQueue<>(
            (a, b) -> a.h - b.h
        );

        pq.add(new Node(0, heuristic(0)));

        while (!pq.isEmpty()) {
            Node cur = pq.poll();

            if (cur.state == 10) {
                System.out.println("Goal Found");
                return;
            }

            pq.add(new Node(cur.state + 1, heuristic(cur.state + 1)));
            pq.add(new Node(cur.state + 2, heuristic(cur.state + 2)));
        }
    }

    static int heuristic(int x) {
        return Math.abs(10 - x); // distance to goal
    }
}