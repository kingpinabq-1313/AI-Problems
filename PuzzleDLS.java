import java.util.*;

public class PuzzleDLS {

    static String goal = "123456780";
    static int LIMIT = 10;

    static void dls(String state, int depth, Set<String> visited) {

        if (depth > LIMIT) return;

        if (state.equals(goal)) {
            System.out.println("Solved: " + state);
            return;
        }

        visited.add(state);

        int zero = state.indexOf('0');
        int row = zero / 3;
        int col = zero % 3;

        // possible moves: up, down, left, right
        int[][] moves = {
            {row - 1, col}, // up
            {row + 1, col}, // down
            {row, col - 1}, // left
            {row, col + 1}  // right
        };

        for (int[] m : moves) {
            int r = m[0];
            int c = m[1];

            if (r >= 0 && r < 3 && c >= 0 && c < 3) {

                int newPos = r * 3 + c;

                char[] arr = state.toCharArray();

                // swap
                arr[zero] = arr[newPos];
                arr[newPos] = '0';

                String next = new String(arr);

                if (!visited.contains(next)) {
                    dls(next, depth + 1, visited);
                }
            }
        }
    }

    public static void main(String[] args) {
        String start = "123456708";
        dls(start, 0, new HashSet<>());
    }
}