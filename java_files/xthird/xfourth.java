import java.util.Random;

public class xfourth{
    public static void main(String[] args) throws InterruptedException {
        //Threads-virtual cpu; each thread has a priority executes parts of the code in parallel with the main thread; and threads exectued until exit method of runtime called, or user threads die n program stops; main method is a thread 
       /*  System.out.println(Thread.activeCount());//now it works
        //Thread.currentThread().setName("Naiiimmmm");
        System.out.println(Thread.currentThread().getName());//default is main
        System.out.println(Thread.currentThread().getPriority());//5; btwn 1 n 10, higher no. for higher priorities
        //Thread.currentThread().setPriority(10);//changes priorityy
        System.out.println(Thread.currentThread().isAlive());
        for (int i = 3; i>0; i--){
            System.out.println("Shutting down in "+ i);
            Thread.sleep(10);//delays
        }
        System.out.println("Good niitee");
        myThread thread2 = new myThread();
        myThread thread3 = new myThread();
        System.out.println(thread2.isAlive());//false until started
        //System.out.println(thread2.getPriority());//5-default; inherits priority of its parent, if main =10, then thread 0 n 1 get priority of 10, can set lower priorities of tiny threads too
        //thread2.start();//now executes the run fxn
        thread2.run();
        thread3.start();//default is non-daemon thread/ a user thread
        thread2.setDaemon(true);//daemon thread is low priority thread that runs in the backbround..like gargbage collection or something
        thread2.start();
        System.out.println(thread2.isAlive());//false unless starteddd-but alling run .weird too works
        System.out.println(thread2.getName());//Thread-0
        System.out.println(thread3.getName());//Thread-1, can set its name too
        System.out.println(Thread.activeCount());//2 out of 3 coz i didnt start one of em; 3 threads now
        System.out.println(thread2.isDaemon()); */


        //multi-threading-multiple threads executed independently with errs in one thread not affecting others n simultaneously, maximum utlilization of cpu
        Threadings thread1 = new Threadings();
        //thread1.start();
        Run_thread run1 = new Run_thread();
        Thread thread2 = new Thread(run1);//another way of making thread, using sublclass that implements run method..interface blah and pass its obj to thread constructor; or just make a thread class..whichevs works, runnable instance.ing allows inheritance of another class, coz extends allows only one parent class
        thread2.setDaemon(true);
        thread1.setDaemon(true);
        thread1.start();
        thread1.join(3000);//waits for the calling method to die so that it resumes-pauses main even if tis daemon thread until thread1 completely done; so thread2 not started coz its not reached yet, delay pauses it for a specific time, not till it ends
        thread2.start();//both run at same time, 
        //System.out.println(1/0);//even err in main doesnt stop other threads



        //packages like imports are a bundle of files.
        
    }
}


//Threads
class myThread extends Thread{
    @Override
    public void run(){
        if (this.isDaemon()){
            System.out.println("I have possessed ur machine");
            try {
                Thread.sleep(1000);//program stops even if daemon didnt finish blah blah
            } catch (InterruptedException e) {
                e.printStackTrace();
            }
        }else{
            System.out.println("This new usr thread running yo");
            /* try {
                Thread.sleep(1000);//actually pauses execution
            } catch (InterruptedException e) {
                e.printStackTrace();
            } */
        }    
    }
}


//Multi-threading
class Threadings extends Thread{
    @Override
    public void run(){
        for (int i = 10; i>0; i--){
            System.out.println("Trial no. #:" + i);
            //System.out.println(1/0);//exception in thread1 doesnt stop it
            try {
                Thread.sleep(1000);
            } catch (InterruptedException e) {
                e.printStackTrace();
            }
        }
        System.out.println("OUt of trialss");
    }
}
class Run_thread implements Runnable{
    @Override
    public void run() {
        Random lottery_pick = new Random();
        boolean var1 = false;
        for (int i =10; i>0; i--){
            var1 = lottery_pick.nextBoolean();
            System.out.println("Have u won: " + var1);
            try {
                Thread.sleep(1000);
            } catch (InterruptedException e) {
                e.printStackTrace();
            }
        }
        System.err.println("Did you win.... " + var1);
        
    }
    
}