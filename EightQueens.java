public class EightQueens {
    static int N = 8;

    public static void main(String[] args) {
        int[] board = new int[N];
        solve(board, 0);
    }

    static void solve(int[] board, int row) {
        if (row == N) {
            print(board);
            return;
        }

        for (int col = 0; col < N; col++) {
            if (isSafe(board, row, col)) {
                board[row] = col;
                solve(board, row + 1);
            }
        }
    }

    static boolean isSafe(int[] board, int row, int col) {
        for (int i = 0; i < row; i++) {
            if (board[i] == col || 
               Math.abs(board[i] - col) == Math.abs(i - row))
                return false;
        }
        return true;
    }

    static void print(int[] board) {
        for (int i = 0; i < N; i++) {
            System.out.print(board[i] + " ");
        }
        System.out.println();
    }
}