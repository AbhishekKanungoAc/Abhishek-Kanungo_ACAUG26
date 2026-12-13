public class NumOfDInNum {
    public static void main(String[] args) {
        int n = 12345;
        int count = 0;

        n = Math.abs(n);

        if (n == 0) {
            count = 1;
        }

        while (n > 0) {
            count++;
            n = n / 10;
        }

        System.out.println("Digits = " + count);
    }
}
