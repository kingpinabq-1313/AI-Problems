public class DLS {
    static void dls(int node, int depth) {
        if (depth == 0) return;

        System.out.print(node + " ");

        dls(node + 1, depth - 1);
        dls(node + 2, depth - 1);
    }

    public static void main(String[] args) {
        dls(0, 3); // depth limit = 3
    }
}