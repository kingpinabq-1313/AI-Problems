import java.util.*;

class State {
    int x, y;
    State(int x, int y) {
        this.x = x;
        this.y = y;
    }
}

public class WaterJugBFS {
    static int jug1 = 4, jug2 = 3, target = 2;

    public static void main(String[] args) {
        Queue<State> q = new LinkedList<>();
        Set<String> visited = new HashSet<>();

        q.add(new State(0, 0));

        while (!q.isEmpty()) {
            State cur = q.poll();

            if (cur.x == target || cur.y == target) {
                System.out.println("Reached: " + cur.x + "," + cur.y);
                return;
            }

            String key = cur.x + "," + cur.y;
            if (visited.contains(key)) continue;
            visited.add(key);

            q.add(new State(jug1, cur.y));
            q.add(new State(cur.x, jug2));
            q.add(new State(0, cur.y));
            q.add(new State(cur.x, 0));

            int pour = Math.min(cur.x, jug2 - cur.y);
            q.add(new State(cur.x - pour, cur.y + pour));

            pour = Math.min(cur.y, jug1 - cur.x);
            q.add(new State(cur.x + pour, cur.y - pour));
        }
    }
}