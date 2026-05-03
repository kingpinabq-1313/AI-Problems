public class Crypto {
    static boolean[] used = new boolean[10];

    public static void main(String[] args) {
        solve(0, new int[8]);
    }

    static void solve(int idx, int[] val) {
        if (idx == 8) {
            int S=val[0], E=val[1], N=val[2], D=val[3];
            int M=val[4], O=val[5], R=val[6], Y=val[7];

            int send = 1000*S + 100*E + 10*N + D;
            int more = 1000*M + 100*O + 10*R + E;
            int money = 10000*M + 1000*O + 100*N + 10*E + Y;

            if (send + more == money) {
                System.out.println(send + " + " + more + " = " + money);
            }
            return;
        }

        for (int d = 0; d <= 9; d++) {
            if (!used[d]) {
                used[d] = true;
                val[idx] = d;

                solve(idx + 1, val);

                used[d] = false;
            }
        }
    }
}