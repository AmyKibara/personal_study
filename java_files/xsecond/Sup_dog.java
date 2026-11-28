import java.util.Scanner;

public class Sup_dog{
	public static void main(String[] args){
		System.out.println("Sup doggy");
		Scanner scan = new Scanner(System.in);
		System.out.println("Enter your name:");	
		String name = scan.nextLine();
		System.out.println("Hello " + name + ", how are you?");
		scan.close();
}

}
