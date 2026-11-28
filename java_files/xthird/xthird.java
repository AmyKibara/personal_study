//import java.util.ArrayList;

import java.io.FileOutputStream;
//import java.io.FileInputStream;
import java.io.IOException;
//import java.io.ObjectInputStream;
import java.io.ObjectOutputStream;
//import java.io.ObjectStreamClass;
import java.io.Serializable;
import java.util.Calendar;
import java.util.Timer;
import java.util.TimerTask;

public class xthird {
    public static void main(String[] args) throws IOException, ClassNotFoundException {
        //Generics-enables classes and interfaces to be parameters when defining classes, interfaces and methods
        Integer[] intarray = {1,2,3,4,5};
        Double[] doublearray = {2.3, 5.6, 8.9, 8.976, 2.19};
        Character[] chararray = {'a', 'b', 'c', 'd', 'e'};
        String[] strarray = {"yo", "lo", "peeps"};
        showarr(intarray);
        System.out.println();
        genericarr(doublearray);
        System.out.println();
        genericarr(strarray);
        System.out.println();
        System.out.println(returner(chararray));
        Myintclass intclass = new Myintclass(81);
        System.out.println(intclass.getval());
        Genclass <String, Integer> genstr = new Genclass<>("Kitna", 78);//datatype should be listed-only referenc, e
        Genclass <Double, Double> gendouble = new Genclass<Double, Double>(9.89, 8.778);
        System.out.println(genstr.getval());
        System.out.println(gendouble.getval());
        System.out.println(gendouble.z);
        System.out.println(genstr.z);
        //ArrayList<Character> codes = new ArrayList<>();
        BoundedGen<Integer> b_int = new BoundedGen<>(45);//only for numbers due to numbers class
        System.out.println(b_int.getval());
        System.out.println("***********************");


        //serialization-converts object to byte stream-saves state of object after program exits; byte stream can be saved as a file (.ser)...just svaes values of the object
        Serial_user new_user = new Serial_user();
        new_user.name = "Niki";
        new_user.password = 9065;
        new_user.key = 55;
        new_user.sayhi();
        FileOutputStream file_out = new FileOutputStream("created_file.ser");//written in java bytecodee ig
        ObjectOutputStream out_stream = new ObjectOutputStream(file_out);
        out_stream.writeObject(new_user);
        out_stream.close();
        file_out.close();
        System.out.println("User state saved");
        //long serialID = ObjectStreamClass.lookup(new_user.getClass()).getSerialVersionUID();
        System.out.println(new_user.serialID);//same id for deseril n seril, changing attribute of a class finds a different id;  with different id's then wont desirialze,  
        //deserialization-gotta have access to same class that made obj, must be the exact same
        /* Serial_user old_user; 
        FileInputStream file_in = new FileInputStream("C:\-VEES\Repet_ j\xthird\created_file.ser");
        ObjectInputStream in_stream = new ObjectInputStream(file_in);
        old_user = (Serial_user) in_stream.readObject();//casts it as object type, otherwise its just random object data
        in_stream.close();
        file_in.close();
        System.out.println(old_user.password);
        old_user.sayhi(); */


        //Timer tasks; timer keeps track of time in a background thread; timer task is class that has abstract method run, executed once or repeatedly by a timer
        Timer mytimer = new Timer();
        TimerTask mytask = new TimerTask(){
            int counter = 10;
            @Override
            public void run() {
                if (counter>0){
                    System.out.println("wazzup homie, say your goodbyes in " + counter);
                    counter--;   
                }else{
                    System.out.println("BOOOmmm it explodeedd i'm deeaadd nooooo");
                    mytimer.cancel();//actually closes the programm
                }
                
            }};
        //mytimer.schedule(mytask, 3000);//in ms, happens once; doesnt stop prgram tho..hmm
        Calendar today_date = Calendar.getInstance();
        today_date.set(Calendar.YEAR, 2005);
        today_date.set(Calendar.MONTH, Calendar.NOVEMBER);
        today_date.set(Calendar.DAY_OF_MONTH, 17);
        today_date.set(Calendar.HOUR_OF_DAY, 9);//0-24
        today_date.set(Calendar.MINUTE,4);
        today_date.set(Calendar.SECOND, 0);
        today_date.set(Calendar.MILLISECOND, 0);//at 8.54, 7th nOVEMBRERe 2025
        //mytimer.schedule(mytask, today_date.getTime());
        //mytimer.scheduleAtFixedRate(mytask, 3000, 2000);//no delay makes it begin immediately; goes down after 2s
        mytimer.scheduleAtFixedRate(mytask, today_date.getTime(), 1000);//waits for that specific time; if time like in the past then it all just exectues at once
        System.out.println("***********************");
    }


    //fxns
    public static void showarr(Integer[] myarr){
        for (Integer x : myarr){
            System.out.print(x + " ");//only good for Integers; i.d have to write out four separate methods
        }
    }
    public static <thing> void genericarr(thing[] myarr){
        for (thing x : myarr){
            System.out.print(x + " ");//t instead of thing lol
        }
    }
    public static <Thing> Thing returner(Thing[] myarr){
        return myarr[0];//reurns a thing
    }
}



////Classes
//generics
class Myintclass{
    Integer x;
    Myintclass(Integer x){
        this.x = x;
    }
    public Integer getval(){
        return x;
    }
} 
class Genclass <Thing, Thing2>{//cant be thing n thing
    Thing y;
    Thing2 z;
    Genclass(Thing y, Thing2 z){
        this.y = y;
        this.z = z;//normally V
    }
    public Thing getval(){
        return y;
    }
}
class BoundedGen <Thing extends Number>{
    Thing a;
    BoundedGen(Thing a){
        this.a = a;
    }
    public Thing getval(){
        return a;
    }
}


//Serialization
class Serial_user implements Serializable{
    String name;
    int password;
    transient int key;//its valueisnt saved in the ser file and is hence 0 or null in the loaded file
    final long serialID = 1;//his was private n static; just shows it can be ...explicitly defined
    public void sayhi(){
        System.out.println("Sup "+ name);
        password = password + 1000;
        System.out.println(key);
    }
}