import java.util.*;

class BFS {
    static class Node {
        int state;
        Node(int s) { state = s; }
    }

    public static void main(String[] args) {
        Queue<Integer> q = new LinkedList<>();
        boolean visited[] = new boolean[100];

        q.add(0); // start state

        while (!q.isEmpty()) {
            int curr = q.poll();

            if (curr == 10) { // goal state
                System.out.println("Found!");
                return;
            }

            if (visited[curr]) continue;
            visited[curr] = true;

            // generate next states
            q.add(curr + 1);
            q.add(curr + 2);
        }
    }
}