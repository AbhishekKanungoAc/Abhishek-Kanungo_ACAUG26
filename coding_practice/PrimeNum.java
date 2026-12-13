import java.util.*;
class PrimeNum{
public static void main(String []args){
	Scanner sc = new Scanner(System.in);
	System.out.println("Enter the number to check:");
	int n = sc.nextInt();
	if(n%1==0 && n%n==0){
	System.out.println("Number is prime number");
}	else{
	System.out.println("Not a prime number");
}

}
}