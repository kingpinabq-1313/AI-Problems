import java.util.*;

class State {
    int x, y;
    State(int x, int y) {
        this.x = x;
        this.y = y;
    }
}

public class WaterJugDFS {
    static int jug1 = 4, jug2 = 3, target = 2;
    static Set<String> visited = new HashSet<>();

    static void dfs(int x, int y) {
        if (visited.contains(x + "," + y)) return;

        System.out.println(x + "," + y);

        if (x == target || y == target) {
            System.out.println("Reached Target");
            return;
        }

        visited.add(x + "," + y);

        dfs(jug1, y);
        dfs(x, jug2);
        dfs(0, y);
        dfs(x, 0);

        int pour = Math.min(x, jug2 - y);
        dfs(x - pour, y + pour);

        pour = Math.min(y, jug1 - x);
        dfs(x + pour, y - pour);
    }

    public static void main(String[] args) {
        dfs(0, 0);
    }
}