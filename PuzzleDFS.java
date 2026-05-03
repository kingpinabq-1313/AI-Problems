import java.util.*;

public class PuzzleDFS {
    static String goal = "123456780";

    // Validate that a move doesn't wrap across row boundaries
    static boolean isValidMove(int zero, int next) {
        // Moving left/right: must stay in the same row
        int rowZero = zero / 3;
        int rowNext = next / 3;
        return rowZero == rowNext || (zero % 3 == next % 3);
    }

    static void dfs(String start) {
        Set<String> visited = new HashSet<>();
        Deque<String> stack = new ArrayDeque<>();
        stack.push(start);

        while (!stack.isEmpty()) {
            String state = stack.pop();

            if (visited.contains(state)) continue;
            visited.add(state);

            if (state.equals(goal)) {
                System.out.println("Solved: " + state);
                return;
            }

            int zero = state.indexOf('0');
            int row = zero / 3;
            int col = zero % 3;

            // up, down, left, right
            int[][] moves = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

            for (int[] m : moves) {
                int nr = row + m[0];
                int nc = col + m[1];

                if (nr >= 0 && nr < 3 && nc >= 0 && nc < 3) {
                    int nz = nr * 3 + nc;
                    char[] arr = state.toCharArray();
                    char temp = arr[zero];
                    arr[zero] = arr[nz];
                    arr[nz] = temp;
                    String next = new String(arr);

                    if (!visited.contains(next)) {
                        stack.push(next);
                    }
                }
            }
        }

        System.out.println("No solution found.");
    }

    public static void main(String[] args) {
        dfs("123456708");
    }
}
