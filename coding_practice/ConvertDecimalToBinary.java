public class ConvertDecimalToBinary {
    public static void main(String[] args) {
        int n = 10;
        String binary = "";

        while (n > 0) {
            int rem = n % 2;
            binary = rem + binary;
            n = n / 2;
        }

        System.out.println("Binary = " + binary);
    }
}
