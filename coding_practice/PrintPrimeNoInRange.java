public class PrintPrimeNoInRange {
    public static void main(String[] args) {
        int start = 1, end = 20;

        for (int n = start; n <= end; n++) {
            boolean prime = n > 1;

            for (int i = 2; i <= n / 2; i++) {
                if (n % i == 0) {
                    prime = false;
                    break;
                }
            }

            if (prime) {
                System.out.print(n + " ");
            }
        }
    }
}
