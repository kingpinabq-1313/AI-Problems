import java.util.*;

class Node {
    String state;
    int g, h;

    Node(String s, int g, int h) {
        state = s;
        this.g = g;
        this.h = h;
    }
}

public class PuzzleAStar {
    static String goal = "123456780";

    public static void main(String[] args) {
        PriorityQueue<Node> pq = new PriorityQueue<>(
            (a,b) -> (a.g + a.h) - (b.g + b.h)
        );

        Set<String> visited = new HashSet<>();

        pq.add(new Node("123456708", 0, heuristic("123456708")));

        while (!pq.isEmpty()) {
            Node cur = pq.poll();

            if (cur.state.equals(goal)) {
                System.out.println("Solved");
                return;
            }

            if (visited.contains(cur.state)) continue;
            visited.add(cur.state);

            int zero = cur.state.indexOf('0');
            int[] moves = {-1,1,-3,3};

            for (int m : moves) {
                int nz = zero + m;

                if (nz>=0 && nz<9) {
                    char[] arr = cur.state.toCharArray();
                    char temp = arr[zero];
                    arr[zero] = arr[nz];
                    arr[nz] = temp;

                    String next = new String(arr);
                    pq.add(new Node(next, cur.g+1, heuristic(next)));
                }
            }
        }
    }

    static int heuristic(String s) {
        int count = 0;
        for (int i=0;i<9;i++) {
            if (s.charAt(i) != goal.charAt(i)) count++;
        }
        return count;
    }
}