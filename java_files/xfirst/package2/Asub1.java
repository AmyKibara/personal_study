package package2;
import package1.*;
public class Asub1 extends A{
    public static void main(String[] args) {
        //C mynewcobj = new C();
        //System.out.println(mynewcobj.messageC);
        //PS C:\-VEES\Repet_ j> javac package1\*.java package2\*.java
        //PS C:\-VEES\Repet_ j> java package2.Asub1
        //default message
        //System.out.println(mynewcobj.public_message);//still works even if C isnt public coz theyre in the same package
        Asub1 mychildclass = new Asub1();//idk y i'm creating an object of my own class,,,,but i dont care too much rn
        System.out.println(mychildclass.protect_message);
        //System.out.println(mychildclass.myownmessage);-won't work
    }
}
