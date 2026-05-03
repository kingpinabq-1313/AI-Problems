import java.util.*;

class Node {
    int state, g, h;

    Node(int s, int g, int h) {
        this.state = s;
        this.g = g;
        this.h = h;
    }
}

public class AStar{
    public static void main(String[] args) {
        PriorityQueue<Node> pq = new PriorityQueue<>(
            (a,b) -> (a.g + a.h) - (b.g + b.h)
        );

        pq.add(new Node(0, 0, heuristic(0)));

        while (!pq.isEmpty()) {
            Node cur = pq.poll();

            if (cur.state == 10) {
                System.out.println("Goal Found");
                return;
            }

            pq.add(new Node(cur.state+1, cur.g+1, heuristic(cur.state+1)));
            pq.add(new Node(cur.state+2, cur.g+1, heuristic(cur.state+2)));
        }
    }

    static int heuristic(int x) {
        return Math.abs(10 - x);
    }
}