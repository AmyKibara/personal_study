//import java.util.Scanner;//for user input
//import javax.swing.JOptionPane;//for GUI
import java.util.ArrayList;//for array lists
//import java.util.InputMismatchException;//for handling that specific exception
import java.util.Random;//for random numbers
//import java.util.Scanner;
//import package1.*;...so i can't really import my own packages into the default java package, gonna have to move it into my own package, then run like so...
// PS C:\-VEES\Repet_ j\package3> cd "c:\-VEES\Repet_ j\"
//PS C:\-VEES\Repet_ j> javac package1\*.java package2\*.java package3\*.java
//PS C:\-VEES\Repet_ j> java package3.xfirst_1...but i'm gonna have to do this every time i run it...so..keep it out of package3, then...make th ogj's referencing full class path
//import package2.*;
import java.io.File;//for file handling
import java.io.FileNotFoundException;
import java.io.FileReader;
import java.io.FileWriter;//for file writing
import java.io.IOException;
import javax.sound.sampled.*;//for audios


public class xfirst_1 {
    public static void main(String[] args) throws UnsupportedAudioFileException, IOException, LineUnavailableException {//throws like multi-catch block i think for my audio files
        //printing
        System.out.println("peelol"); //aplarently single quote dont quite work
        System.out.print("more peepol");
        //gonna have to type out comment
        System.out.println("***********************");


        //variables
        int x;//declaration
        x = 9;//assignment
        int y = 7;//initialization
        long z = 123456789L;
        float a = 3.14f;//must be followed with f, upto 6-7
        double b = 90.87;//doesnt need no fancy terminator, upto 15 digits after .
        boolean c = true;
        char d = 'l';//single quotes..strictly
        String e = "meooiuy";//reference  data typw starts with capital, string
        System.out.println(x);
        System.out.println(y);
        System.out.println(z);
        System.out.println(a);
        System.out.println(b);
        System.out.println(c);
        System.out.println(d);
        System.out.println(e);
        System.out.println("***********************");


        //swapping two variables
        int var1 = 20;
        int var2 = 45;
        int var3 = var2;
        var2 = var1;
        var1 = var3;
        System.out.println(var1);
        System.out.println(var2);
        System.out.println(var3);
        System.out.println("***********************");


        //User input
        /* Scanner myscanner = new Scanner(System.in);
        System.out.println("enter a char:");
        String mychar = myscanner.next();//also ignores the newline like all the other methods exceptnextline, but works for strings, not char apparently
        System.out.println("your char:" + mychar);
        System.out.println("what time is it?");
        String time = myscanner.nextLine();//doesnt raise err for nothing
        System.out.println("its : "  + time);
        System.out.println("whats the room temp?");
        int temp = myscanner.nextInt();//requires int specifically, not float, nor double
        System.out.println("thats a cool "+temp);
        System.out.println("how old are you");
        double temp2 = myscanner.nextDouble();//converts int to double, like 2.0
        System.out.println("thats a cool "+temp2);
        boolean r = myscanner.nextBoolean();//rue or false or error
        myscanner.nextLine();
        System.out.println(r);
        System.out.println("food?");
        String food = myscanner.nextLine();//all other methods except nextline dont take the \n character, leaving it to be read by the nextline after the ints , all but nextline, can be solved by just calling nextline after
        System.out.println(food);//\n
        myscanner.close();  */


        //expressions- operands(like values and variables) and operators(+, - /)
        int var4 = 10;
        var4 = 10 + 1;//an expression
        var4 = var4 % 3;//remainder of 11/3 is 2
        var4 += 3;//5
        var4 /= 2;//5/2 is 2.5, truncates to 2.
        double var5 = (float) 3/2;//integer division gets truncated all the time, so to get the decimals you've to cast it as a double or float everyy time
        System.out.println(var4);
        System.out.println(var5);


        //Simple GUI application-visual program thing
        /* String myname = JOptionPane.showInputDialog("what's the weather like?");//gets input in form of string, showinputdialog returns a string
        JOptionPane.showMessageDialog(null, "ik its sooo cold! :-) its the " + myname);//prints out
        int myage = Integer.parseInt(JOptionPane.showInputDialog("how cold is it?"));//converts it to int, quits if it doesnt get an int
        JOptionPane.showMessageDialog(null, "man thats a sharp " + myage + " !");
        double height = Double.parseDouble(JOptionPane.showInputDialog("how high u jumpin today?"));
        JOptionPane.showMessageDialog(null, "At level " + height + " say hi to the insects up there.");
        boolean leaving = Boolean.parseBoolean(JOptionPane.showInputDialog("true or false; are you leaving? "));//if it gets nothing but true its false; true not case sensitive
        JOptionPane.showMessageDialog(null, "leaving: "+leaving); */


        //Math class
        /* double var6 = 3.14159;
        int var7 = -10;
        double var8 = Math.max(var6,var7);//returns larger
        System.out.println(var8);//3.14; still works if i compare int n double
        double var9 = Math.abs(var7);//absolute value
        System.out.println(var9);//10
        double var10 = Math.sqrt(var9) + 0.3;
        System.out.println(var10);//sqrt of -ve no. is NaN
        double var11 = Math.round(var10);//rounds off normally
        double var12 = Math.ceil(var10);//always rounds up
        double var13 = Math.floor(var10);//always rounds down
        System.out.println(var11);
        System.out.println(var12);
        System.out.println(var13);
        double var14, var15, var16;
        Scanner myscan = new Scanner(System.in);
        System.out.println("side1 and 2:");
        var14 = myscan.nextDouble();
        var15 = myscan.nextDouble();
        var16 = var14*var14 + var15*var15;
        System.out.println(Math.sqrt(var16));
        myscan.close(); */


        //Random numbers
        Random myrandomer = new Random();
        int var17 = myrandomer.nextInt();//-+2billion
        System.out.println(var17);
        int var18 = myrandomer.nextInt(6)+1;//from 0 to 5, plus 1 makes it 1 through 6
        System.out.println(var18);
        double var19 = myrandomer.nextDouble();//from 0 n 1
        System.out.println(var19);
        boolean var20 = myrandomer.nextBoolean();//either true or false
        System.out.println("are you lottery winner? ..... " + var20);//dammit😅
        System.out.println("***********************");


        //if statements and logical operators && || !
        boolean var21 = myrandomer.nextBoolean();
        if (var21){
            System.out.println("You've won!");
        }else{
            System.out.println("better luck next time");
        }
        int myage2 = 75;
        if (myage2 >= 18 && myage2 <75){//to avoid the and can structure the if's from75, then 18, then 12
            if (var21){
                System.out.println("Yaaaaayyy!!!");
            }
            else{
                System.out.println("nooooo!!!");
            }
        }else if(myage2 >= 75){
            if (var21 || var20){
                System.out.println("WATTUP!");
            }else{
                System.out.println("not yet :(");
            }
        }else{
            System.out.println("get lost kid");
        }
        if(!var21){
            System.out.println("would you like to try again, here's another shot");
            System.out.println("Calculating.....");
            boolean var22 = myrandomer.nextBoolean();
            if (var22){
                System.out.println("yeaayayaeaya");
            }else{
                System.out.println("Hit the road!");
            }
        }
        String status = "abc";
        if (status.equals("abc")){
            System.out.println("equals for comparing strings?...i think its preferred, but my == still work here...maybe just for inputs idk");
        }
        System.out.println("***********************");


        //Switch statements
        String day = "Sunday";
        switch (day){//takes value to compare against as parameter
            case "Monday": 
            System.out.println("it's monday");
            break;//breaks out of switch statement; without break it performs all the remain code
            case "tuesday": 
            System.out.println("it's tuesday");
            break;
            case "wednesday": 
            System.out.println("it's wednesday");
            break;
            case "thrusday": 
            System.out.println("it's thrusday");
            break;
            case "friday": 
            System.out.println("it's friday");
            break;
            case "saturday": 
            System.out.println("it's saturday");
            break;
            case "sunday": 
            System.out.println("it's sunday");
            break;
            default:
            System.out.println("case-sensitive");
        }
        System.out.println("***********************");


        //while loops=executes as long as condition is true
        /* Scanner mynewscan = new Scanner(System.in);
        String myname = ""; //has to be initialized, not just declared for the condition to..work
        int passy = 4502;
        int tries = 3;
        while (myname.isBlank()) {
           System.out.print("gimme a name: ");
            myname = mynewscan.nextLine(); 
        }
        System.out.println("Hello " + myname);
        do{
            System.out.print("Enter ur 4 digit pin; (" + tries + " tries left) : ");
            passy = mynewscan.nextInt();
            tries -= 1;
            if (tries == 0){
                System.out.println("\nLocked out, contact ur good non-existent admin lol");
            }else{
                System.out.println("Welcome to your life. :)");
            }
        }while(passy != 4502 && tries !=0);
        //System.out.println("Complete.");prints out after loop is finished
        mynewscan.close(); */


        //for loops-executes a limited amount of times
        for(int i = 10; i>0; i--){
            System.out.println(i);//wont print out 0
        }
        System.out.println("happy birthday!");
        System.out.println("***********************");

        
        //nested loops - loop in loop
        /* Scanner scanner = new Scanner(System.in);
        int rows, cols;
        String symbol = "";
        System.out.print("no. of rows: ");
        rows = scanner.nextInt();
        System.out.print("no. of cols: ");
        cols = scanner.nextInt();//every nextLine after nextint is problematic, but next isn't
        System.out.print("desired symbol: ");
        symbol = scanner.next();
        for(int i = 1; i<=rows; i++){
            System.out.println();//when blank it just prints new line
            for(int j = 1; j<=cols; j++){
                System.out.print(symbol);
            }
        }
        scanner.close(); */


        //arrays-store multiple values in a single variable
        String [] fruits ={"banana", "orange", "apple"};//takes only stringgs, not ints
        //fruits[3] = "watermelon"; //so this doesnt work, can't add elements like this
        System.out.println(fruits[1]);//to print out entire array i need for loop
        int[] heights = new int[4];//for later assignment of stuff, up for 4 elements
        heights[3] = 56;//assignment doesnt need to be in order
        heights[2] = 45;
        heights[0] = 78;
        heights[1] = 96;
        for(int i =0; i <heights.length; i++){
            System.out.println(heights[i]);
        }
        System.out.println("***********************");


        //2D arrays
        int[][] grid = new int[3][2];//6 items, three rows, 2 cols
        grid[0][0] = 1; //row0col0
        grid[0][1] = 2; //row0col1
        grid[1][0] = 3; //row1col0
        grid[1][1] = 4; //row1col1
        grid[2][0] = 5; //row2col0
        grid[2][1] = 6; //row2col1
        for(int i = 0; i<grid.length; i++){
            System.out.println();
            for(int j = 0; j<grid[i].length; j++){//grid[i lenght for the lenght of the row elements(cols)...2]
                System.out.print(grid[i][j] + " ");
            }
        }
        String[][] rray = {{"a", "b", "c"}, {"d", "e", "f"}};
        System.out.println("\n" + rray[1][0]);//d; second row, firsst element
        System.out.println("***********************");


        //String methods
        String hat = " flower_hat ";
        boolean equaler1 = hat.equals("Flower_hat");//returns true or false, case-sensitive
        System.out.println(equaler1);
        boolean equaler2 = hat.equalsIgnoreCase("Flower_hat");//not-cse sensitive
        System.out.println(equaler2);
        int result1 = hat.length();//returns an int, counts after n preceeding spaces too, the spaces actually matter
        System.out.println(result1);
        char result2 = hat.charAt(7);//returns char, index 0 is space
        System.out.println(result2);
        int result3 = hat.indexOf("_har");//retunrs index of character, if more than one it returns of the first one found; if the first or last or any of them isnt found it returns -1 
        System.out.println(result3);
        String var23 = "";
        boolean result4 = var23.isEmpty();//if empty; must be initialized n its for strings only lol
        System.out.println(result4);
        String result5 = hat.toUpperCase();//makes em upper, to lower makes them lower
        System.out.println(result5);
        String result6 = hat.trim();//removes space before and after
        System.out.println(result6.toUpperCase());
        String result7 = hat.replace(hat, "%");//works lol
        System.out.println(result7);
        //String result8 = hat.replaceAll(hat,"bye!");
        //System.out.println(result8);
        System.out.println("***********************");


        //wrapper classes-can use primitives int as reference.s Integer, so that they can be used with methods, but slower; directly assigning the values to the ref.data types is autoboxing; converts primitive values to ref. , unboxing is just using the ref data types as primitive, basic operationns 
        Boolean var24 = true;
        Character var25 = '$';
        Integer var26 = 123;
        Double var27 = 123.456;
        String var28 = "already_reference";
        System.out.println(var26*2);
        if (var24 == true){
            System.out.println(var25 + var28 + var27);
        }
        System.out.println("***********************");


        //Arraylists - resizable array...like lists, only store reference data types
        ArrayList<Integer> myarray = new ArrayList<Integer>();
        myarray.add(23);//this how u add stuff, normal assignment dont wok
        myarray.add(-90);
        myarray.add(45);
        myarray.add(78);
        myarray.set(3, 239);//replaces existing element
        myarray.remove(0);//removes first element
        myarray.clear();//clears the array
        for(int i = 0; i<myarray.size();i++){//myarray.size instead of myarray.lenght like in normal arrays
            System.out.println(myarray.get(i)); 
        }
        int[] myarr = {1,2,3,4};
        myarr[3] = 6;//meh this is like the only method i can use...and its not actually quite a method lol
        for (int i = 0; i<myarr.length; i++){
            System.out.println(myarr[i]);
        }
        //System.out.println(myarr);...hmm doesn't print out entire array
        System.out.println("***********************");


        //2D Arraylists
        ArrayList<Integer> myarray2 = new ArrayList<Integer>();
        myarray2.add(9);
        myarray2.add(8);
        myarray2.add(7);
        System.out.println(myarray2);//prints out entire array
        ArrayList<Integer> myarray3 = new ArrayList<Integer>();
        myarray3.add(6);
        myarray3.add(5);
        myarray3.add(4);
        myarray3.add(4);//accpts duplicates
        System.out.println(myarray3);//prints out entire array
        ArrayList<Integer> myarray4 = new ArrayList<>();
        myarray4.add(3);
        myarray4.add(2);
        myarray4.add(1);
        myarray4.add(0);
        myarray4.add(-10);
        System.out.println(myarray4);//prints out entire array
        ArrayList<String> myarray6 = new ArrayList<>();
        myarray6.add("cow");
        ArrayList<ArrayList<Integer>> myarray5 = new ArrayList<ArrayList<Integer>>();
        myarray5.add(myarray2);
        myarray5.add(myarray3);
        myarray5.add(myarray4);
        System.out.println(myarray5);
        System.out.println(myarray5.get(2).get(4));//array 3, item 5 = -10
        System.out.println("***********************");


        //for-each method-for traversing through elements in array/collection, : like in ; gotta give the i a data type; less flexible
        String[] animals = {"cat", "dog", "rat", "bird"};
        for(String i : animals){
            System.out.println(i);
        }
        ArrayList<String> myanima = new ArrayList<>();
        myanima.add("cow");
        myanima.add("sheep");
        for(String i : myanima){
            System.out.println(i);
        }
        System.out.println("***********************");


        //Methods-like fxns, main(); written outside main method, also requires...like int x,,same for fxns
        myFunction1("Kit", 78);//when a fxn is called within another static fxn then the fxn beeing called also has to be static..for now i guess
        System.out.println(myFunction2(4,5));
        System.out.println("***********************");


        //overloaded methods-share the same name but have different parameters..myfxn3..even of different data types
        System.out.println("fxn3_1: " + myfx3(1,2));
        System.out.println("fxn3_2: " + myfx3(1,2,3));
        System.out.println("fxn3_3: " + myfx3(1,2,3,4));
        System.out.println("fxn_double: " + myfx3(1.1, 9.77));
        System.out.println("***********************");


        //printf-control n formats %flags,precision,width,conversion-char
        System.out.printf("i want to eat %d apples", 345);//d for int, b boolean, c chars, s strings, f double/float
        System.out.printf("\n%-10s", "mystring");//width for min. no. of chars to display; adds 2 spaces at the front in this case, -ve adds to the end; is a flag
        System.out.printf("%.3f", 3.14159);//precision up to 2 decimal places..rounds off, - left-justifies it, 0 pads the numbers, comma separates 0's
        System.out.printf("\n%,010.2f", 1000.5);//padded with 0's, width of 10 including commas and two dp
        System.out.println("***********************");


        //Final keyword-like const; cannot be changed later on, best made uppercase
        final double PI = 3.14159;
        //pi = 4;cant be assigned again
        System.out.println(PI);
        System.out.println("***********************");


        //object-oriented-programming
        Cat mycat1 = new Cat();
        System.out.println(mycat1.color);
        mycat1.eat();
        mycat1.length = 89.9;
        System.out.println(mycat1.length);
        System.out.println("***********************");


        //constructors
        Human myhuman1 = new Human("Tobias", 35, 78.9);
        Human myhuman2 = new Human("Anais", 12, 34.8);
        System.out.println(myhuman1.age + "," +  myhuman2.name);
        myhuman1.eat();
        myhuman1.aging();
        System.out.println(myhuman1.age);//35...hmm
        System.out.println("***********************");

        
        //local and global vars n objs-local only for fxns, global can be accessed by entire class
        Random mydice2 = new Random();//to pass in as parameters it must be initialized, and these vars are global since theyre...not defined within one specific fxn
        int roll = 0;
        System.out.println(dice() + " " + shuffle(mydice2, roll));
        System.out.println("***********************");


        //overloaded constructors- would raise err if not enough args passed, gonna have to make the ones that match..like overloaded fxns
        Burger burger1 = new Burger("white", "mayo", "mozarella", "chicken");//args passed in here
        System.out.println("your burger is ready: " + burger1.bun + "; " + burger1.cheese + "; " + burger1.meat + "; " + burger1.sauce);
        Burger burger2 = new Burger("plain bun bread");
        System.out.println(burger2.cheese);//null
        System.out.println("***********************");


        //toString-returns string
        Bike mybike = new Bike();//to print out every attribute of mybike i'd have to use multiple printlns with mybike.color..dadada
        //System.out.println(mybike);gives address of mybike object
        //System.out.println(mybike.toString());//also gives address; gotsa be over.ridden i think in the class
        System.out.println(mybike.toString());//sweet now this one works...explicit
        System.out.println(mybike);//yooo this implicit works too
        System.out.println("***********************");


        //Array of objects
        //int[] arrexample = new int[3];-basic array
        myColor[] mycolors = new myColor[4];//object array, create 4 objects to store in it
        myColor color1 = new myColor("red");
        myColor color2 = new myColor("blue");
        myColor color3 = new myColor("green");
        myColor color4 = new myColor("yellow");
        mycolors[0] = color1;
        mycolors[1] = color2;
        mycolors[2] = color3;
        mycolors[3] = color4; 
        //System.out.println(mycolors[0]);//returns address 
        System.out.println(mycolors[3].name);
        myColor[] mycolors2 = {color4, color1};
        System.out.println(mycolors2[1].name);
        System.out.println("***********************");


        //Passing objects as arguments
        Pouch mypouch = new Pouch();
        Pencils mypen1 = new Pencils(4.5);
        Pencils mypen2 = new Pencils(5.9);
        mypouch.place(mypen1);//pencils obj passed in as arg
        mypouch.place(mypen2);
        System.out.println("***********************");


        //static keyword modifier-can be applied to var or fxn or class...only one copy shared by multiple instances of a class; Math round() fxn is also a static method, we dont do Math mymath = new Math...then do mymath.round...just Math round()
        System.out.println(Pets.pet_count);//0
        Pets pet1 = new Pets("kit");
        System.out.println(Pets.pet_count);
        Pets pet2 = new Pets("kat");
        System.out.println(Pets.pet_count);//2
        //System.out.println(pet2.pet_count);//not recommended to access static item with one particular instance of a class
        System.out.println(pet1.name + pet2.name);
        Pets.showcount();//You've 2 pets
        System.out.println("***********************");


        //Inheritance-one class acquires methods and attributes of another
        Teacher myteacher = new Teacher();
        myteacher.attire();//attire defined in job class
        Lawyer mylawyer = new Lawyer();
        System.out.println(mylawyer.salary * mylawyer.credits);//salary constant for teacher n lawyer, creds are not
        System.out.println("***********************");


        //Method overriding-giving a childclass its own interpretation of a fxn defined in superclass 
        Contractor mycontractor = new Contractor();
        mylawyer.pay();
        mycontractor.pay();
        System.out.println("***********************");
        

        //super keyword-similar to this keyword in assignment...refers to superclass
        Treat treat1 = new Treat("Pizza", 500, "bliss");
        System.out.println(treat1.name);
        Treat treat2 = new Treat("Sandwich", 90, "warm");
        System.out.println(treat2.toString());
        treat2.feel = "killer";
        System.out.println(treat2.feel);
        System.out.println("***********************");


        //abstract keyword-applied to either classes or methods, cannot be instantiated, for security or somethin
        //Room myroom = new Room();won't work
        Bedroom mybedroom = new Bedroom();
        mybedroom.space();
        System.out.println("***********************");


        //access modifiers-public,protected,private
        //C myc_obj = new C();
        //System.out.println(myc_obj.messageC);-not visible to members outside the package c is in(2)...even if imported
        //C myobj = new C();
        //System.out.println(myobj.public_message);
        package2.C myobj = new package2.C();//calling it by its full name every time;  making class C not public anymore means i cant access it anyhow
        System.out.println(myobj.public_message);//seen coz its public
        //package1.A myotherobj = new package1.A();
        //System.out.println(myotherobj.protect_message);//won't work
        System.out.println("***********************");


        //encapsulation-hidden attributes of class-should always be private-, accessed through special fxns called getters within class n setters, also defined in class
        Grades grade1 = new Grades("Lexie", 45, false);
        //System.out.println(grade1.name);//not visible coz its private
        System.out.println(grade1.get_name());//hmm works here even if its not public
        //grade1.passed = true; also not able to change it like so, must haves setters
        grade1.set_name("Liana");//name-changing
        System.out.println(grade1.get_name());
        System.out.println("***********************");


        //copying objects
        Song song1 = new Song("Sing!", 2012, 9.8);
        Song song2 = new Song("Some", 1998, 7.6);
        Song song3 = new Song(song2);//to make a copy directly in instantiating, uses overloaded constructor
        System.out.println(song1);
        System.out.println(song2);//prints out address of objects
        //song1 = song2;
        //song1.set_rating(1.8);poor copy, changes both 1 n 2
        song2.mycopyfxn(song1);//true copy, with sing!, 2012 and 9.8
        song2.set_rating(4.5);
        song1.set_year(4000);
        System.out.printf("%s, %d, %.1f", song1.get_title(), song1.get_year(), song1.get_rating());
        System.out.printf("\n%s, %d, %.1f", song2.get_title(), song2.get_year(), song2.get_rating());
        System.out.printf("\n%s, %d, %.1f", song3.get_title(), song3.get_year(), song3.get_rating());
        System.out.println("***********************");


        //Interfaces-inheritance limited to one super class, interface isn't
        Rabbit myRabbit = new Rabbit();
        Hawk myHawk = new Hawk();
        myRabbit.flee();
        System.err.println(myHawk.eat());
        Fish myFish = new Fish();
        myFish.flee();
        System.out.println(myFish.eat());
        System.out.println("***********************");


        //Polymorphism-many forms an object can be identified as; children of vehicle class obj identifies as more than 1 type
        Car car = new Car();
        Boat boat = new Boat();
        Bicycle bicycle = new Bicycle();
        Vehicle[] racers = {car, boat, bicycle};//different objects of different classes, so basic array of objects don't work...and this is just wrong i think coz myvehicle rn doesnt have name, wait ey it works; could use Object[] too but its kinda different
        System.out.println(racers[1].name);//null....hmm
        for (Vehicle i : racers){//for i in racers, i of data type  Vehicle
            i.go();
        }
        System.out.println("***********************");


        //Dynamic polymorphism-dynamic means during runtime, after complitation, so dynamic polymorphism is ability of obj to take many forms during runtime ig
        /* //Drink mydrink = new Soda();hmm so thats a thing
        Drink mydrink;//makes space for it even tho specific object type unknown; like picking game character
        Scanner myscan = new Scanner(System.in);
        System.out.println("Soda or juice?");
        String input = myscan.nextLine().toLowerCase();
        if(input.equals("soda")){
            mydrink = new Soda();
            mydrink.color();
        }else if(input.equals("juice")){
            mydrink = new Juice();
            mydrink.color();
        }else{
            mydrink = new Drink();
            mydrink.color();
        }
        myscan.close(); */


        //Exceptions-events that disrupt normal flow of stuff, enables gracful handling and proceeding with other instructions
        /* Scanner scanner = new Scanner(System.in);//takes sys.in as constructor
        try{
            System.out.println("Dividing cake for how many guys?");//dividing by 0 gives exception
            int slices = scanner.nextInt();//gotta be within try block ...coz if its not an int it'll be handled normally like the normal stuff 
            int cake = 10;
            int shared = cake/slices;
            int remainder = cake%slices;
            System.out.printf("%d guys gets %d slices, %d remaining\n",slices, shared, remainder);
        }catch(ArithmeticException exc){
            System.out.printf("Someone's gotta eat that cake %s\n", exc);//exc is my err; if err type unkown can just say exception as data type; but good to add name of specific exception
        }
        catch(InputMismatchException exc){
            System.out.println("gotta be a  whole number");
        }
        catch(Exception exc){
            System.out.println("Maybe the cake's bad");
        }
        finally{
            System.out.println("Tasty cakes");//runs even tho err found; can be used to close scanners, scanner gotta leave the try block tho
            scanner.close();
        } */
        

        //file class-represents a file
        File myfile = new File("../text.txt");//needs the entire..pathname within the constructor, not just text.txt; or .. to leave repet_j folder n go to -vees where the file iiisss
        if(myfile.exists()){
            System.out.println("file actually exists");
            System.out.println(myfile.getPath());//whats listed in constructor, ../text.txt
            System.out.println(myfile.getAbsolutePath());//actual file locationC:\-VEES\Repet_ j\..\text.txt
            System.out.println(myfile.isFile());//false for folders
            myfile.delete();//deletes my file
        }else{
            System.out.println("Nope not found");
        }
        System.out.println("***********************");


        //File writing, with FileWriter class-must be within try,catch blocks
        try{
            FileWriter newfile = new FileWriter("../note.txt");//should be closed afterwards; created in C:\-VEES\Repet_ j> automatically, unless path specified as otherwise
            newfile.write("I don't own rats\nI got cats\nThe cats would probably eat your rats\nAnd I wouldn't stop them as they ate on my mats");
            newfile.append("\n\t\t\t\t**The End**");//adds at the end
            newfile.close();
        }catch(IOException exc){
            exc.printStackTrace();//err handling ig
        }
        System.out.println("***********************");


        //File reading, Filereader class, reads contents of file as stream of characters, also within try block
        try {
            FileReader oldfile = new FileReader("C:/Users/user/OneDrive/Desktop/txts/ASCII-Art-Night-Sky.txt");//reading returns int that has its byte value
            int info = oldfile.read();//auto-generated catches, if info -1, then no more data
            while(info!=-1){
                System.out.print((char)info);//ints made to chars
                info = oldfile.read();//next character probs
            }
            oldfile.close();

        } catch (FileNotFoundException e1) {
            e1.printStackTrace();
        } catch (IOException e1) {
            e1.printStackTrace();
        }
        System.out.println("***********************");
        

        //audio files
        /* Scanner myscan = new Scanner(System.in);
        File musicfile = new File("days.wav");
        AudioInputStream myaudio = AudioSystem.getAudioInputStream(musicfile);//its potential errs handled by throw
        Clip myclip = AudioSystem.getClip();
        myclip.open(myaudio);
        //myclip.start();//starts playing, but as background thread, so terminates, but we need to play it in background; can make a GUI system that ensures it plays as long as x not clicked, or scanner that waits for user input so that it doesn't terminate
        String terminator = "";//makes program run until it gets somehing to end program
        while(!terminator.equals("Q")){
            System.out.println("P for play, S for pause, R for reset, Q to leave");//Q terminates program
            System.out.println("What's it gonna be?");
            terminator = myscan.next().toUpperCase();
            switch(terminator){
               case ("P"): myclip.start();break;///starts playing; audio won't play until P
               case ("S") : myclip.stop();break;//pauses
               case ("R") :myclip.setMicrosecondPosition(39000000);break;//sets to certain position, reset for 0, microsecs, and audio plays only is start method started; when audio file ends nothing really happens, it just stays there.
               case("Q") : myclip.close();break;
               default : System.out.println("come again?");
            }
        }
        System.out.println("cool huh");
        myscan.close(); */


        //GUI-jframe-a window that i can add components-continued in xsecond
    }


    //fxns
    //methods intro
    static void myFunction1(String x,int y){
        System.out.println("Hi! " + x + " aged " + y);
    }
    static int myFunction2(int x, int y){
        return x*y;
    }
    

    //overloaded methods
    static int myfx3(int x, int y){
        return x * y;
    }
    static int myfx3(int x, int y, int z){
        return x * y * z;
    }
    static int myfx3(int x, int y, int z, int a){
        return x * y* z* a;
    }
    static double myfx3(double x, double y){
        return x * y;
    }
    static double myfx3(double x, double y, double z){
        return x * y * z;
    }
    static double myfx3(double x, double y, double z, double a){
        return x * y* z* a;
    }


    //local and global vars, coz apparently i can't per.se make a fxn inside the main fxn
    static int dice(){
            Random diceroll = new Random();
            int roll = 0;
            return shuffle(diceroll, roll);//making local vars global by passing them as args to the next fxn
    }
    static int shuffle(Random x, int y){
            y = x.nextInt(6)+1;
            return y;
        }

}


//classes
//intro
class Cat{//when made in separate file it has to be public
    String name = "kit";
    String color = "black";//attributes
    int age = 78;
    double length = 5.68;
    void eat(){//methods
        System.out.println("I eat meat");
    }
    void drink(){
        System.out.println("I drink milk");
    }
}


//constructors-fxn with the same name as class within the class; with parameters needed of the yea
class Human{
    String name;//vars declared outside of constructor then assigned with this.keyword for said.instance i think
    int age;
    double weight;
    Human(String x, int y, double z){
        this.name = x;
        this.age = y;
        this.weight = z;
    }
    void eat(){
        System.out.println(this.name +" is eating");//must have the this to access specific instance
    }
    int aging(){
        return this.age + 100;
    }
}


//overloaded constructors
class Burger{
    String bun;
    String sauce;
    String cheese;
    String meat;
    Burger(String bun,String sauce,String cheese,String meat){
        this.bun = bun;
        this.sauce = sauce;
        this.cheese = cheese;
        this.meat = meat;
    }
    Burger(String bun,String sauce,String cheese){
        this.bun = bun;
        this.sauce = sauce;
        this.cheese = cheese;
        
    }
    Burger(String bun,String sauce){
        this.bun = bun;
        this.sauce = sauce;
        
    }
    Burger(String bun){
        this.bun = bun;
        
    }
}


//toString
class Bike{
    String color = "white";
    int age = 10;
    double wheels = 1.5;
    boolean working = true;
    public String toString(){
        String x = "I can make any sentence here...im overrididng it yo";//color + "\n" + age + "\n" + wheels + "\n" + "\working"...overriding is like redefining?...this like implicit
        return x;
    }
}


//array of objects
class myColor{
    String name;
    myColor(String x){
        this.name = x;
    }
}


//passing objects as arguments
class Pouch{
    void place(Pencils x){//passed in like its a data.type
        System.out.println("Your first pencil is " + x.len +" long.");
    }
}
class Pencils{
    double len;
    Pencils(double x){
        this.len = x;
    }
}


//static keyword
class Pets{
    String name;
    static int pet_count;
    Pets(String x){
        this.name = x;
        pet_count += 1;
    }
    static void showcount(){
        System.out.println("You've " + pet_count + " pets");
    }
}


//inheritance-can make teacher n lawyer classes receive attributes of Job class with the extends thing
class Job{
    double salary = 90.89; //constant for both childs
    void institute(){//superclass
        System.out.println("I work in institute");
    }
    void attire(){
        System.out.println("I wear a suit everyday");
    }
    void pay(){
        System.out.println("Your salary: " + salary);
    }
}
class Teacher extends Job{ //childclass
    int credtis = 56;
}
class Lawyer extends Job{
    int credits = 45;
}
//method overriding
class Contractor extends Job{
    void pay(){
        System.out.println("Your weekly pay: 88888.89");
    }
}


//super keyword
class Meal{
    String name;
    int price;
    Meal(String a, int b){
        this.name = a;
        this.price = b;
    }
    public String toString(){
        return this.name +"|"+ this.price;
    }

}
class Treat extends Meal{
    String feel;
    Treat(String x, int y, String z){
        //this.name = x;//this.name works but its not recommended
        super(x,y);//sends the values of x and y to the superclass
        this.feel = z;
    }
    public String toString(){
        return super.toString()+"|"+this.feel;//adds to superclass toString
    }
}


//Abstract keyword
abstract class Room{
    abstract void space();//doesn't contain a body, method implemented in one of the child classes; can only be defined by abstract class....abstract method in abstract class
}
class Bedroom extends Room{
    void space(){
        System.out.println("Got space to breathe");
    }
}


//Encapsulation
class Grades{
    private String name;//just add private name to it
    private int age;
    private boolean passed;
    Grades(String x, int y, boolean z){//call setter fxns instead of assigning directly
        set_name(x);
        set_age(y);
        set_passed(z);
    }
    String get_name(){
        return name;//getter fxn, just returns the name, made public
    }
    public int get_age(){
        return age;
    }
    public boolean get_bool(){
        return passed;
    }
    void set_name(String x){
        this.name = x;//setters r void return types
    }
    void set_age(int y){
        this.age = y;
    }
    void set_passed(boolean z){
        this.passed = z;
    }
}


//object copying
class Song{
    String title;
    int year;
    double rating;
    Song(String x, int y, double z){
        set_title(x);
        set_year(y);
        set_rating(z);
    }
    Song(Song x){
        this.mycopyfxn(x);
    }
    void set_title(String x){
        this.title = x;
    }
    void set_year(int y){
        this.year = y;
    }
    void set_rating(double z){
        this.rating = z;
    }
    String get_title(){
        return title;
    }
    int get_year(){
        return year;
    }
    double get_rating(){
        return rating;
    }
    void mycopyfxn(Song x){
        this.set_title(x.get_title());//when called by object, changes it to the x that it copies it from
        this.set_year(x.get_year());
        this.set_rating(x.get_rating());
    }
}


//interface-maybe inheritance hierarchical, interface isnt too much like that
class Rabbit implements Prey{
    @Override
    public void flee() {
        System.out.println("hops away");
    }

}
class Hawk implements Predator{
    @Override
    public String eat() {
        return "tatsy food";
    }
}
class Fish implements Prey, Predator{
    @Override
    public void flee() {
        System.out.println("swims away");
    }
    @Override
    public String eat() {
        return ("time to eat");
    }
}
interface Prey {//when made in separate file its public interface Prey{}
  void flee();//no body like in abstract classes
}
interface Predator{
    String eat();
}


//polymorphism
class Vehicle{
    String name;
    void go(){};//must at least be mentioned in superclass
}
class Car extends Vehicle{
    void go(){
        System.out.println("The car went went leeft");
    }
}
class Boat extends Vehicle{
    String name;
    Boat(){
        this.name = "Kaitlyn";
    }
    void go(){
        System.out.println("The boat went went leeft");
    }
}
class Bicycle extends Vehicle{
    void go(){
        System.out.println("The bike went went leeft");
    }
}


//dynamic polymorphism
class Drink{
    void color(){
        System.out.println("This like general man");
    }
}
class Soda extends Drink{
    @Override//this like a note
    void color(){
        System.out.println("This like clear");
    }
}
class Juice extends Drink{
    @Override
    void color(){
        System.out.println("This like orange");
    }
}


