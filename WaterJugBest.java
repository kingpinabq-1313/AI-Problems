import java.util.*;

class State {
    int x, y, h;

    State(int x, int y, int h) {
        this.x = x;
        this.y = y;
        this.h = h;
    }
}

public class WaterJugBest {
    static int jug1 = 4, jug2 = 3, target = 2;

    public static void main(String[] args) {
        PriorityQueue<State> pq = new PriorityQueue<>(
            (a,b) -> a.h - b.h
        );

        Set<String> visited = new HashSet<>();

        pq.add(new State(0,0,heuristic(0,0)));

        while (!pq.isEmpty()) {
            State cur = pq.poll();

            if (cur.x == target || cur.y == target) {
                System.out.println("Reached: "+cur.x+","+cur.y);
                return;
            }

            String key = cur.x+","+cur.y;
            if (visited.contains(key)) continue;
            visited.add(key);

            pq.add(new State(jug1, cur.y, heuristic(jug1,cur.y)));
            pq.add(new State(cur.x, jug2, heuristic(cur.x,jug2)));
            pq.add(new State(0, cur.y, heuristic(0,cur.y)));
            pq.add(new State(cur.x, 0, heuristic(cur.x,0)));

            int pour = Math.min(cur.x, jug2-cur.y);
            pq.add(new State(cur.x-pour, cur.y+pour, heuristic(cur.x-pour,cur.y+pour)));

            pour = Math.min(cur.y, jug1-cur.x);
            pq.add(new State(cur.x+pour, cur.y-pour, heuristic(cur.x+pour,cur.y-pour)));
        }
    }

    static int heuristic(int x, int y) {
        return Math.abs(x - target) + Math.abs(y - target);
    }
}