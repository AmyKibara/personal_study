//import java.awt.BorderLayout;
//import java.awt.Button;
import java.awt.BasicStroke;
import java.awt.Color;
import java.awt.Dimension;
import java.awt.FlowLayout;
//import java.awt.Dimension;
//import java.awt.FlowLayout;
import java.awt.Font;
import java.awt.Graphics;
import java.awt.Graphics2D;
import java.awt.Image;
import java.awt.Point;
//import java.awt.GridBagLayout;
//import java.awt.GridLayout;
import java.awt.event.ActionEvent;
import java.awt.event.ActionListener;
import java.awt.event.KeyEvent;
import java.awt.event.KeyListener;
import java.awt.event.MouseAdapter;
import java.awt.event.MouseEvent;
import java.awt.event.MouseListener;
import java.awt.event.MouseMotionAdapter;
import java.io.File;
//import java.security.Key;


import javax.swing.AbstractAction;
import javax.swing.Action;
//import javax.swing.Action;
import javax.swing.BorderFactory;
import javax.swing.ButtonGroup;
//import java.awt.event.ActionEvent;
//import java.awt.Font;
//timport java.awt.FlowLayout;
//import java.awt.event.ActionListener;
//import javax.swing.BorderFactory;
import javax.swing.ImageIcon;//icons
import javax.swing.JButton;
import javax.swing.JCheckBox;
import javax.swing.JColorChooser;
import javax.swing.JFileChooser;
//import javax.swing.JComboBox;
import javax.swing.JFrame;//frames
//import javax.swing.JLabel;
//import javax.swing.JLabel;
//import javax.swing.border.Border;
//import javax.swing.JPanel;
//import javax.swing.border.Border;
import javax.swing.JLabel;
import javax.swing.JMenu;
import javax.swing.JMenuBar;
import javax.swing.JMenuItem;
import javax.swing.JPanel;
import javax.swing.JProgressBar;
//import javax.swing.JLayeredPane;
//import javax.swing.JPanel;
//import javax.swing.JOptionPane;
import javax.swing.JRadioButton;
import javax.swing.JSlider;
import javax.swing.JTextField;
import javax.swing.KeyStroke;
import javax.swing.SwingConstants;
import javax.swing.Timer;
import javax.swing.event.ChangeEvent;
import javax.swing.event.ChangeListener;


public class xsecond2{
    public static void main(String[] args) {
        //GUI frame-one wy of creating Jframe
        /* JFrame outer_frame = new JFrame();
        outer_frame.setVisible(true);
        outer_frame.setSize(420, 300);
        outer_frame.setTitle("A pretty cool title");
        outer_frame.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);//terminates program on close, hide on close runs it in background, do_nothing..does nothing lol
        outer_frame.setResizable(false);
        ImageIcon myicon = new ImageIcon("C:/-VEES/Repet_ j/xsecond/icon.png");
        outer_frame.setIconImage(myicon.getImage());
        outer_frame.getContentPane().setBackground(new Color(128,42,8));//can be rgb 128,42,8 or hexa 0x000000 0xFFFFFF 0x123556 */ 
        //new myJFrame();//now i can make many frames perhaps//makes me a frame even though its nameless, if changes required then i'll name it


        //labels-display area for text, image or both
        /* ImageIcon icon1 = new ImageIcon("icon.png");
        Border myborder = BorderFactory.createLineBorder(Color.green,3);
        JLabel label1 = new JLabel();//can pass text too as an arg
        label1.setText("I so want a banana");
        label1.setIcon(icon1);//default is icon then text
        label1.setHorizontalTextPosition(JLabel.CENTER);//left makes it text then icon,centre overlaps,right for icon then text(default)
        label1.setVerticalTextPosition(JLabel.BOTTOM);//top, centre(default), bottom
        label1.setForeground(Color.blue);//sets font color
        label1.setFont(new Font("MV Boli", Font.PLAIN, 50));//sets font
        label1.setIconTextGap(25);//gap between icon and text
        label1.setBackground(Color.gray);
        label1.setOpaque(true);//displays background color of the label, takes up the entire size of the frame 
        label1.setBorder(myborder);
        label1.setVerticalAlignment(JLabel.CENTER);//moves both text and image
        label1.setHorizontalAlignment(JLabel.CENTER);
        //label1.setBounds(80,6,250,250);//x,y,width,height 0,0 is top left of frame
        JFrame frame2 = new myJFrame();
        //frame2.setLayout(null);//default is border layout
        frame2.add(label1);
        frame2.pack();//fits all components, must be declared for...this.pack didnt work so, label added before packing */


        //Jpanels- functions as a container to hold other components
        /* ImageIcon icon2 = new ImageIcon("icon.png");
        JLabel label2 = new JLabel(icon2);
        label2.setText("YO!");
        //label2.setIcon(icon2);
        JPanel panel1 = new JPanel(null);
        panel1.setBackground(new Color(124,35,200));
        panel1.setBounds(0,0,125,125);
        JPanel panel2 = new JPanel(null);
        panel2.setBackground(new Color(40,35,89));
        panel2.setBounds(125,125,125,125);
        ////////THIS WAS YHE FRUSTRATING IDK WHERE ERR WAS IDC
        JPanel panel3 = new JPanel(null);
        panel3.setBackground(new Color(78,235,99));
        panel3.setBounds(250,250,125,125);
        myJFrame frame3 = new myJFrame();
        frame3.setLayout(null);//has to be heerre
        frame3.setSize(750,400);
        panel3.add(label2);
        frame3.add(panel1);//so panel1, panel2 doesnt quite work
        frame3.add(panel2);
        frame3.add(panel3); */
        //JPanels
        /* ImageIcon icon = new ImageIcon("icon.png");
        JLabel label = new JLabel();
        label.setText("sup");
        label.setIcon(icon);
        label.setVerticalAlignment(JLabel.TOP);
        label.setHorizontalAlignment(JLabel.RIGHT);
        label.setBounds(0,0,125, 125);//top left of current panel
        JPanel panel1 = new JPanel();
        panel1.setBackground(Color.red);
        panel1.setBounds(0,0,250,250);
        JPanel panel2 = new JPanel();
        panel2.setBackground(Color.blue);
        panel2.setBounds(250,0,250,250);//for nulll
        panel2.setLayout(null);
        JPanel panel3 = new JPanel();//panels use flow layout manager top-center, fills row after row; frames use border layout
        panel3.setBackground(Color.green);
        panel3.setBounds(0,250,500,250);
        panel3.setLayout(new BorderLayout());//like jframe, so components like tha left-centre; layout applied in the container n adjustments made on labels
        myJFrame framer = new myJFrame();
        //framer.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        framer.setLayout(null);
        framer.setSize(750,750);
        framer.setVisible(true);
        panel2.add(label);//omgee it workss
        //panel3.add(label);//can't really do this...hmm, but i can define different parameters 
        framer.add(panel1);
        framer.add(panel2);
        framer.add(panel3); */


        //Jbuttons-java buttons
        //new Frame_btn();


        //Border layouts-north,south,west,east,center; north n south expands horizontally for titles n footers, west n east expand vertically for sidebars yea, no increase  
        /* myJFrame frame1 = new myJFrame();
        JPanel panel1 = new JPanel();
        JPanel panel2 = new JPanel();
        JPanel panel3 = new JPanel();
        JPanel panel4 = new JPanel();
        JPanel panel5 = new JPanel();
        panel1.setBackground(Color.red);
        panel2.setBackground(Color.orange);
        panel3.setBackground(Color.green);
        panel4.setBackground(Color.pink);
        panel5.setBackground(Color.magenta);
        panel1.setPreferredSize(new Dimension(100,100));
        panel2.setPreferredSize(new Dimension(100,100));
        panel3.setPreferredSize(new Dimension(100,100));
        panel4.setPreferredSize(new Dimension(100,100));
        panel5.setPreferredSize(new Dimension(100,100));
        frame1.setLayout(new BorderLayout(10,30));//default for panels n frames is border layout..parameters are the margins for the panels, left-right and top-bottom; between panels..containers haveta have this
        frame1.add(panel1, BorderLayout.NORTH);
        frame1.add(panel2, BorderLayout.SOUTH);
        frame1.add(panel3, BorderLayout.CENTER);//without defining their sizes the centre on is the largest
        frame1.add(panel4, BorderLayout.WEST);
        frame1.add(panel5, BorderLayout.EAST);
        JPanel panel6 = new JPanel();
        JPanel panel7 = new JPanel();
        JPanel panel8 = new JPanel();
        JPanel panel9 = new JPanel();
        JPanel panel10 = new JPanel();
        panel6.setBackground(Color.black);
        panel7.setBackground(Color.darkGray);
        panel8.setBackground(Color.lightGray);
        panel9.setBackground(Color.gray);
        panel10.setBackground(Color.yellow);
        panel6.setPreferredSize(new Dimension(50,50));
        panel7.setPreferredSize(new Dimension(50,50));
        panel8.setPreferredSize(new Dimension(50,50));
        panel9.setPreferredSize(new Dimension(50,50));
        panel10.setPreferredSize(new Dimension(50,50));
        panel5.setLayout(new BorderLayout());
        panel5.add(panel6, BorderLayout.NORTH);
        panel5.add(panel7, BorderLayout.SOUTH);
        panel5.add(panel8, BorderLayout.CENTER);//without defining their szes the centre on is the largest
        panel5.add(panel9, BorderLayout.WEST);
        panel5.add(panel10, BorderLayout.EAST); */


        //Flowlayout-placed components in rows
        /* myJFrame frame2 = new myJFrame();
        frame2.setLayout(new FlowLayout(FlowLayout.RIGHT,0,0));//args set position; leading sets them starting from top left, centre default, trailing from right horzontal spacing, vertical spacing
        JPanel panel1 = new JPanel();
        panel1.setPreferredSize(new Dimension(50,500));//ints for positioning
        panel1.setLayout(new FlowLayout(FlowLayout.LEADING));
        panel1.setBackground(Color.DARK_GRAY);
        panel1.add(new JButton("1"));
        panel1.add(new JButton("2"));
        panel1.add(new JButton("3"));
        panel1.add(new JButton("4"));
        panel1.add(new JButton("5"));
        panel1.add(new JButton("6"));
        panel1.add(new JButton("7"));
        panel1.add(new JButton("8"));
        panel1.add(new JButton("9"));
        frame2.add(panel1);*/


        //Gridlayout-places components in a grid of cells
        /* myJFrame frame3 = new myJFrame();
        frame3.setLayout(new GridLayout(3,3,0,10));//rows,cols;horizontal gap;vertical gap all components are the same size
        frame3.add(new JButton("🙂:1"));
        frame3.add(new JButton("🎊:2"));
        frame3.add(new JButton("🥂:3"));
        frame3.add(new JButton("🍿:4"));
        frame3.add(new JButton("🌬️:5"));
        frame3.add(new JButton("🤷‍♀️:6"));
        frame3.add(new JButton("😀:7"));
        frame3.add(new JButton("😒:8"));
        frame3.add(new JButton("🍳:9"));
        frame3.add(new JButton("😎:10"));//with uneven adds an extra col
        frame3.add(new JButton("😎:10"));
        frame3.add(new JButton("😎:10"));
        frame3.add(new JButton("😎:10")); */


        //layered pane-provides third dimension for positioning components--z-index; similar to panels except with stacking option
        /* JLayeredPane layer_pane1 = new JLayeredPane();
        layer_pane1.setBounds(0,0,500,500);//advisable to be same size as frame; with position n dimensions; 
        myJFrame frame4 = new myJFrame();
        frame4.add(layer_pane1);
        JLabel label1 = new JLabel();
        label1.setOpaque(true);
        label1.setBackground(Color.yellow);
        label1.setBounds(10,10,100,100);//without layout manager we need to set bounds of labels
        JLabel label2 = new JLabel();
        label2.setOpaque(true);
        label2.setBackground(Color.red);
        label2.setBounds(30,30,100,100);
        JLabel label3 = new JLabel();
        label3.setOpaque(true);//if its not opaque its not visible
        label3.setBackground(Color.white);
        label3.setBounds(50,50,100,100);
        layer_pane1.add(label3, Integer.valueOf(0));//top by default; default order of layers from back to front is default,palette,modal,pop-up and drag 0; can do JLayeredPane.PALETTE_LAYER..but i think  i have to define the order for each of the panels labels whatevs, same for specifing index
        layer_pane1.add(label1, Integer.valueOf(2));
        layer_pane1.add(label2, Integer.valueOf(1));//bottom by defalut; highest index on top */


        //OPening new window using javaswing
        //new myLauncher();


        //JOPtion Pane -pop-up
        /* //JOptionPane.showMessageDialog(null, "This is one completely random message", "mytitle", JOptionPane.INFORMATION_MESSAGE);//with an i at the start
        //JOptionPane.showMessageDialog(null, "This is one completely random message", "mytitle", JOptionPane.QUESTION_MESSAGE);//with question mark
        //JOptionPane.showMessageDialog(null, "This is one completely random message", "mytitle", JOptionPane.WARNING_MESSAGE);//with danger sign !
        //while(true){JOptionPane.showMessageDialog(null, "This is one completely random message", "mytitle", JOptionPane.ERROR_MESSAGE);}//doesnt really stop
        //with an X
        //confirm dialog with parent component, message, title,optiontype, like yes/no/cancel returns 7index of option, 0 for yes, 1 for no, 2 for cancel
        JOptionPane.showMessageDialog(null, "IT IIS TIIMMEE!", "mytitle", JOptionPane.PLAIN_MESSAGE);//parent component, message, title, message type
        int answer = JOptionPane.showConfirmDialog(null, "What's today like?", "Today :)", JOptionPane.YES_NO_OPTION);
        System.out.println(answer);
        System.out.println(JOptionPane.showInputDialog("whats poppin?"));//just message that prompts user for input; returns the input; if cancelled the input null
        ImageIcon icon2 = new ImageIcon("icon2.png");
        String[] responses = {"Take me outside", "Take me to oblivion", "Don't take me anywhere"};//new responses instead of yeas n no
        JOptionPane.showOptionDialog(null, "Quite long, are you aure?", "Confirm me", JOptionPane.OK_CANCEL_OPTION, JOptionPane.WARNING_MESSAGE, icon2, responses, 2
        );//parent component, message, title, optiontype(like yes/no/cancel), messagetype, icon replaces icon for messagetype, options, initial value(selected initially..idk how tht works tho)//gota have all these defined */


        //Text fields-textbox component that can be used to add, set or get text; like those that ask for passy's
        //new Frame_field();


        //JCheckbox - can be selected or deselected
        //new checkFrame();

        
        //Radio buttons-only one selected per group
        //new RadioFrame();


        //Comboboxes(drop-box with options to select stuff)
        //new ComboFrame();


        //JSlider-adjustable sliding knob on a track to enter value
        //new Sliders();


        //Progress bar - visual bar that lets the user know operation is processing
        //new Progress_bar(); 


        //Menu bar
        //new Menu_frame();


        //File chooser-to select file within computer- choosing an existing file in computer
        //new Chooser();


        //COlor chooser
        new Color_chooser();


        //KEy listener interface
        //new Rocket_keys();


        //Mouse interface listener
        //new MouseFrame();


        //Drag and drop images
        //new Dragpanel();


        //Key bindings-binds an action to a certain keystroke-similar to keylisteners but a component not needed to be in focus for it to work; offer more flexibility--can i only add icons to labels n panels
        //new myBindings();


        //Painting 2D graphics
        //new Canvas_paint();


        //2d animation
        //new BounceFrame();

    }
}


//GUI Jframe child
class myJFrame extends JFrame{ //implements ActionListener
    myJFrame(){
        this.setTitle("A pretty cool title");
        ImageIcon myicon = new ImageIcon("C:/-VEES/Repet_ j/xsecond/icon.png");
        this.setIconImage(myicon.getImage());
        this.getContentPane().setBackground(new Color(0xF34570));//can be rgb 128,42,8 or hexa 0x000000 0xFFFFFF 0x123556 
        this.setResizable(true);
        this.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);//terminates program on close, hide on close runs it in background, do_nothing..does nothing lol
        this.setVisible(true);//set to last for the sake of unpacking
        this.setSize(500,500);
    }
}


//Jframe with button
class Frame_btn extends JFrame implements ActionListener{ 
JButton mybtn;
JLabel mylabel;
    Frame_btn(){
        ImageIcon icon2 =new ImageIcon("icon2.png");
        ImageIcon icon3 =new ImageIcon("icon3.png");
        mybtn = new JButton();
        mylabel = new JLabel();
        mylabel.setIcon(icon3);
        mylabel.setBounds(150,150,150,150);
        mylabel.setVisible(false);

        mybtn.setBounds(100,100,250,100);
        mybtn.addActionListener(this);//added to btn
        //mybtn.addActionListener(e->System.out.println("yo"));//lamda fxns
        mybtn.setIcon(icon2);
        mybtn.setText("YOLOW");
        mybtn.setHorizontalTextPosition(JButton.CENTER);//centers my text
        mybtn.setVerticalTextPosition(JButton.TOP);
        mybtn.setFont(new Font("Comic Sans", Font.ITALIC,25));//slightly slower tho now
        mybtn.setIconTextGap(10);//gap btwn icon n text
        mybtn.setForeground(Color.cyan);//font color
        mybtn.setBackground(Color.yellow);//btn color
        mybtn.setBorder(BorderFactory.createEtchedBorder());
        mybtn.setFocusable(false);//gets rid of border around text
        this.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        this.setLayout(null);
        this.setSize(500,500);
        this.setVisible(true);
        this.add(mybtn);
        this.add(mylabel);
    }
int click_count=0;
    @Override
    public void actionPerformed(ActionEvent e) {
        if(e.getSource()==mybtn){
            System.out.println("hi");
            System.out.println(click_count);
            mylabel.setVisible(true);
            click_count +=1;
        }
if (click_count==2){
            mybtn.setEnabled(false);//works both within n woithout the override fxn,,,im gonna leave it out fxn
            mylabel.setVisible(false);//sweet disappears after second click 
        }
    }
}


//launching new window
class myLauncher implements ActionListener{
    JFrame frame5 = new JFrame();
    JButton button1 = new JButton("New window yaaa!");
    myLauncher(){
        frame5.setSize(420,420);
        frame5.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        frame5.setLayout(null);
        button1.setBounds(100,160,200,40);
        button1.setFocusable(false);//prevents highlighting on btns
        button1.addActionListener(this);
        frame5.add(button1);
        frame5.setVisible(true);
    }
    @Override
    public void actionPerformed(ActionEvent e) {
        if(e.getSource()==button1){
            frame5.dispose();//gets rid of frame5 n keeps the launched window frame6
            new mynewWindow();
        }
    }
}
class mynewWindow{
    JFrame frame6 = new JFrame();
    JLabel label1 = new JLabel(":)");
    mynewWindow(){
        frame6.setSize(420,420);
        frame6.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        frame6.setLayout(null);
        label1.setBounds(0,0,100,50);
        label1.setFont(new Font(null, Font.PLAIN, 25));
        frame6.add(label1);
        frame6.setVisible(true);
    }
}


//Textfields
class Frame_field extends JFrame implements ActionListener{
    JButton button1;
    JTextField mytextField;
    Frame_field(){
        this.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        this.setLayout(new FlowLayout());
        button1 = new JButton("SUBMIT");
        button1.addActionListener(this);
        mytextField =new JTextField();//order of adding components matters lol
        mytextField.setPreferredSize(new Dimension(250, 250));//width then height
        mytextField.setFont(new Font("Consolas", Font.BOLD, 35));
        mytextField.setForeground(new Color(0x00FF00));
        mytextField.setBackground(Color.black);
        mytextField.setCaretColor(Color.white);//that plinky thing when u wanna...type yea 
        mytextField.setText("Student_");//has to be erased then typed again
        this.add(mytextField);//just text place; for submission button added
        this.add(button1);
        this.pack();
        this.setVisible(true);
    }
    @Override
    public void actionPerformed(ActionEvent e) {
        if(e.getSource()==button1){
           System.out.println("Hi "+ mytextField.getText()); 
           mytextField.setForeground(Color.red);
           mytextField.setEditable(false);//can't really type out no'n if false
           button1.setEnabled(false);//cant edit after submitting
        }
    }
}


//Jcheckbox
class checkFrame extends JFrame implements ActionListener{
    JButton button2;
    JCheckBox mychecks;
    ImageIcon icon4;
    ImageIcon icon5;
    checkFrame(){
        this.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        this.setLayout(new FlowLayout());
        icon4 = new ImageIcon("icon4.png");
        icon5 = new ImageIcon("icon5.png");
        button2 = new JButton();
        button2.setText("submit");
        button2.addActionListener(this);
        mychecks = new JCheckBox();//text can be passed into constructor or setText()
        mychecks.setText("I so am a robot.");
        mychecks.setFocusable(false);
        mychecks.setFont(new Font("Comic Sans", Font.PLAIN, 30));
        mychecks.setIcon(icon5);//for when blank
        mychecks.setSelectedIcon(icon4);//selected for yes/marked yea
        this.add(button2);
        this.add(mychecks);
        this.pack();
        this.setVisible(true);
    }
    @Override
    public void actionPerformed(ActionEvent e) {
        if(e.getSource()==button2){
            System.out.println(mychecks.isSelected()); //if checkbox selected then returns true
        }
    }
}


//radiobtns
class RadioFrame extends JFrame implements ActionListener{
    JRadioButton radio1;
    JRadioButton radio2;
    JRadioButton radio3;
    ImageIcon icon6;
    ImageIcon icon7;
    ImageIcon icon8;
    ImageIcon icon4;
    RadioFrame(){
        this.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        this.setLayout(new FlowLayout());
        icon4 = new ImageIcon("icon4.png");
        icon6 = new ImageIcon("icon6.png");
        icon7 = new ImageIcon("icon7.png");
        icon8 = new ImageIcon("icon8.png");
        radio1 = new JRadioButton("pizza");
        radio1.setFocusable(false);
        radio2 = new JRadioButton("hotdogs");
        radio3 = new JRadioButton("hamburgers");
        ButtonGroup limGroup = new ButtonGroup();//puts the radios in one group so that only one is selected
        limGroup.add(radio1);
        limGroup.add(radio2);
        limGroup.add(radio3);
        radio1.setIcon(icon6);
        radio2.setIcon(icon7);
        radio3.setIcon(icon8);
        radio1.setSelectedIcon(icon4);
        radio2.setSelectedIcon(icon4);
        radio3.setSelectedIcon(icon4);
        radio1.addActionListener(this);
        radio2.addActionListener(this);
        radio3.addActionListener(this);
        this.add(radio1);
        this.add(radio2);
        this.add(radio3);
        this.pack();
        this.setVisible(true);

    }

    @Override
    public void actionPerformed(ActionEvent e){
        if (e.getSource()==radio1){
            System.out.println("pizzaaa!");
        }
        else if (e.getSource()==radio2){
            System.out.println("hotdogs");
        }
        else if (e.getSource()==radio3){
            System.out.println("Burgeeerrsss");
        }
    }
}


//Comboboxes
/* class ComboFrame extends JFrame implements ActionListener{
    JComboBox combobox;
    ComboFrame(){
        this.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        this.setLayout(new FlowLayout());
        String[] animals = {"bird", "dog", "cat"};
        combobox = new JComboBox(animals);//requires array--has to be array of reference data types
        combobox.addActionListener(this);
        combobox.setEditable(true);//can type in something to look for; then submitted with enter...if not found then index=-1
        combobox.addItem("cow");//adds to the end
        combobox.insertItemAt("pig",0);//at specific index
        combobox.setSelectedIndex(0);//always selects the first
        combobox.removeItem("cow");
        combobox.removeItemAt(1);//remove item at that index
        combobox.removeAllItems();//clears
        //Integer[] numbers = {9,78, 43}; must be reference
        //dont quite workcombobox.addItem(numbers);
        System.out.println(combobox.getItemCount());//no. of items
        this.add(combobox);
        this.pack();
        this.setVisible(true);
    }

    @Override
    public void actionPerformed(ActionEvent e) {
        if(e.getSource()==combobox){
            System.out.println(combobox.getSelectedItem());
            System.out.println(combobox.getSelectedIndex());
        }
    }
} */

//Jsliders
class Sliders implements ChangeListener{
    JFrame frame;
    JPanel panel;
    JLabel label;
    JSlider slider;
    Sliders(){
        frame = new JFrame("Slider1");
        frame.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        panel = new JPanel();
        label = new JLabel();
        slider = new JSlider(0,100, 50);//can have spectrum of ranges; min, max, starting point
        slider.setPreferredSize(new Dimension(400,200));//default is horizontal
        slider.setOrientation(SwingConstants.VERTICAL);//makes it vertical now, could be horizontal too
        slider.setPaintTicks(true);//tiny markings along the bar
        slider.setMinorTickSpacing(1);//every ten units
        slider.setPaintTrack(true);
        slider.setMajorTickSpacing(10);//for larger ticks
        slider.setPaintLabels(true);//markings for major ticks
        slider.setFont(new Font("MV Boli", Font.PLAIN, 15));
        
        label.setFont(new Font("MV Boli", Font.PLAIN, 25));
        label.setText("°C = " + slider.getValue());//getvalue method doesnt really update value--has to be within setchanged fxn; but must be declared here too or itll only apppear after val_change
        slider.addChangeListener(this);//listnens for change
        panel.add(slider);
        panel.add(label);
        frame.add(panel);
        frame.setSize(420,420);
        frame.setVisible(true);

    }
    @Override
    //label
    public void stateChanged(ChangeEvent e) {
        label.setText("°C = " + slider.getValue());
    }
}


//Progress bar
class Progress_bar{
    JFrame frame = new JFrame();
    JProgressBar p_bar = new JProgressBar(20,50);//sets min n max value
    Progress_bar(){
        //p_bar.setValue(100);//value to starts --can be linked to some random task.
        p_bar.setBounds(10,100,390,50);//x,y,width,height
        frame.add(p_bar);
        p_bar.setStringPainted(true);//adds percentage to progress bar
        p_bar.setFont(new Font("MV Boli", Font.BOLD, 25));
        p_bar.setForeground(Color.green);//color of the filler
        p_bar.setBackground(Color.lightGray);//color left after filler
        frame.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        frame.setSize(420,420);
        frame.setLayout(null);
        frame.setVisible(true);
        decreaser();
    }
    public void decreaser(){
        int count = 100;
        while (count>=0){
            p_bar.setValue(count);
            try {
                Thread.sleep(50);//sleeps for 1s..requires
            } catch (InterruptedException e) {
                e.printStackTrace();
            }
            count -= 1;
        }
        p_bar.setString("Out of time :0");//prints after completion 
    }
}


//menu_bar
class Menu_frame extends JFrame implements ActionListener{
    JMenuBar menues;
    JMenu file;
    JMenu edit;
    JMenu help;
    JMenuItem load;
    JMenuItem save;
    JMenuItem exit;
    ImageIcon icon1;
    ImageIcon icon2;
    ImageIcon icon3;
    Menu_frame(){
        this.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        this.setSize(500,500);
        this.setLayout(new FlowLayout());
        icon1 = new ImageIcon("icon6.png");
        icon2 = new ImageIcon("icon7.png");
        icon3 = new ImageIcon("icon8.png");
        menues = new JMenuBar();
        file = new JMenu("Your files");//sets text within the bar
        edit = new JMenu("Editing");
        help = new JMenu("Assistance");
        load = new JMenuItem("Load file");
        save = new JMenuItem("save file");
        exit = new JMenuItem("exit--");
        load.addActionListener(this);
        save.addActionListener(this);
        exit.addActionListener(this);
        file.setMnemonic(KeyEvent.VK_P);//has to hold alt then P
        file.setIcon(icon1);
        help.setIcon(icon2);
        exit.setIcon(icon3);
        load.setMnemonic(KeyEvent.VK_L);//L for load--gotta be capital=keyboard shortcuts--if its there like L in Load the L will be underlined; can do the same for the menu
        save.setMnemonic(KeyEvent.VK_S);//L for load//the file thing menu must be open tho
        exit.setMnemonic(KeyEvent.VK_E);//L for load
        file.add(load);//display with hovering
        file.add(save);
        file.add(exit);
        menues.add(help);
        menues.add(file);
        menues.add(edit);
        this.setJMenuBar(menues);//instead of add menu bar
        this.setVisible(true);
    }

    @Override
    public void actionPerformed(ActionEvent e) {
        if(e.getSource()==load){
            System.out.println("loading some file");
        }else if(e.getSource()==save){
            System.out.println("saving some file");
        }else if(e.getSource()==exit){
            System.out.println("exiting...");
            System.exit(0);//sweeet-closes my window n terminates program
        }
    }
}


//JFileChooser
class Chooser extends JFrame implements ActionListener{
    JButton button;
    Chooser(){
        this.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        this.setLayout(new FlowLayout());
        button = new JButton("PLease choose a file");
        button.setFocusable(false);
        button.addActionListener(this);
        this.add(button);
        this.pack();
        this.setVisible(true);
    }

    @Override
    public void actionPerformed(ActionEvent e) {
        if(e.getSource()==button){
            JFileChooser mychooser = new JFileChooser();//make it show open dialog or save dialog
            mychooser.setCurrentDirectory(new File("."));//. goes to project folder
            int response = mychooser.showOpenDialog(null);
            System.out.println(response);//parent component into constructor; select file to open-takes to default directory where files r usually opened from-returns int val--0 when file selected, 1 if not; default can be set
            if (response == JFileChooser.APPROVE_OPTION){
                File new_file = new File(mychooser.getSelectedFile().getAbsolutePath());//JFileChooser.APPROVE_OPTION same as 0 when a file is actually created
                System.out.println(new_file);
            }
             mychooser.setCurrentDirectory(new File("C:\\Users\\user\\OneDrive\\Desktop\\txts"));
            int reply = mychooser.showSaveDialog(null);
            System.out.println(reply);//also 1 if cancelled
            if(reply == JFileChooser.APPROVE_OPTION){
                File new_file = new File(mychooser.getSelectedFile().getAbsolutePath());
                System.out.println("Saving "+ new_file);//just prints out, doesn't actually save coz i don't have anything to save lol
            }
        }
    }
}


//Color choosing
class Color_chooser extends JFrame implements ActionListener{
    JButton button;
    JLabel label;
    Color_chooser(){
        this.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        this.setLayout(new FlowLayout());
        button = new JButton("Pick a color");
        button.addActionListener(this);
        label = new JLabel();
        label.setBackground(Color.white);
        label.setOpaque(true);//in order to display background color; doesnt really need to be a label, this just convenient
        label.setText(" Do you like this color? ");
        label.setFont(new Font("MV Boli", Font.PLAIN, 100));
        this.add(button);
        this.add(label);
        this.pack();
        this.setVisible(true);
    }
    @Override
    public void actionPerformed(ActionEvent e) {
        if (e.getSource()==button){
            new JColorChooser();
            Color selected_color = JColorChooser.showDialog(null, "Is it font for this u want?", Color.black);//parent, title, initial color
            label.setForeground(selected_color);//changes font color
            Color back_color = JColorChooser.showDialog(null, "Backgorund like this?", Color.white);//parent, title, initial color
            label.setBackground(back_color);//changes font color
        }
    }  
}



class Rocket_keys extends JFrame implements KeyListener{
    JLabel label;
    ImageIcon icon1;
    Rocket_keys(){
        this.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        this.setSize(420,420);
        this.setResizable(true);
        this.setLayout(null);//manually moved components
        label = new JLabel();
        label.setBounds(0,0, 100, 100);
        //label.setBackground(Color.black);
        //label.setOpaque(true);
        icon1 = new ImageIcon("icon9.png");
        label.setIcon(icon1);
        this.getContentPane().setBackground(Color.black);
        this.add(label);
        this.addKeyListener(this);
        this.setVisible(true);
    }

    @Override
    public void keyTyped(KeyEvent e) {
        //invoked when key is typed, uses keychar, outputs char
        switch(e.getKeyChar()){
            case 'a': label.setLocation(label.getX()-10, label.getY());break;//x n y, long pressing it moves fast.ish..10px
            case 'd': label.setLocation(label.getX()+10, label.getY());break;//x n y
            case 'w': label.setLocation(label.getX(), label.getY()-10);break;//x n y
            case 's': label.setLocation(label.getX(), label.getY()+1);break;//x n y
        }
    }

    @Override
    public void keyPressed(KeyEvent e) {
        //invoked when key pressed down, uses keycode, int output, up down left right space 38 40 37 39 32
        switch(e.getKeyCode()){
            case 37 : label.setLocation(label.getX()-10, label.getY());break;//x n y, long pressing it moves fast.ish..10px
            case 39: label.setLocation(label.getX()+10, label.getY());break;//x n y
            case 38: label.setLocation(label.getX(), label.getY()-10);break;//x n y
            case 40: label.setLocation(label.getX(), label.getY()+10);break;//x n y
            case 32: label.setLocation(0,0);break;
        }

    }

    @Override
    public void keyReleased(KeyEvent e) {
        //called when button released
        System.out.println("Key char " + e.getKeyChar() + " released");//pressed or pressed down, case sensitive too
        System.out.println("ITs keycode: " + e.getKeyCode());//Q or q for 81; shift doesn't have any keychars, just its code
    }
}


//Mouse interface listener
class MouseFrame extends JFrame implements MouseListener{
    JLabel label;
    ImageIcon icon10;
    ImageIcon icon11;
    ImageIcon icon12;
    ImageIcon icon13;
    ImageIcon icon14;
    MouseFrame(){
      this.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
      this.setSize(500,500);
      this.setLayout(new FlowLayout());
      icon10 = new ImageIcon("C:\\-VEES\\Repet_ j\\xsecond\\icon10.png");
      icon11 = new ImageIcon("C:\\-VEES\\Repet_ j\\xsecond\\icon11.png");
      icon12 = new ImageIcon("C:\\-VEES\\Repet_ j\\xsecond\\icon12.png");
      icon13 = new ImageIcon("C:\\-VEES\\Repet_ j\\xsecond\\icon13.png");
      icon14 = new ImageIcon("C:\\-VEES\\Repet_ j\\xsecond\\icon14.png");
      label = new JLabel();
      label.setIcon(icon10);
      label.addMouseListener(this);
      this.add(label);
      //label.setBounds(0,0,100,100); for null layout
      //label.setBackground(Color.red);
      //label.setOpaque(true);
      
      //this.addMouseListener(this);
      this.pack();
      this.setLocationRelativeTo(null);//centres window at middle of screen
      this.setVisible(true);  
    }

    @Override
    public void mouseClicked(MouseEvent e) {
        //pressed and released
        System.out.println("Mouse clicked");//applies only within the label since listener added to label
        label.setIcon(icon14);
        
    }

    @Override
    public void mousePressed(MouseEvent e) {
        //just pressed or held down-like when highlighting
        System.out.println("Mouse pressed down");
       // label.setBackground(Color.yellow);
       label.setIcon(icon13);
    }

    @Override
    public void mouseReleased(MouseEvent e) {
        //when released
        System.out.println("Mouse released");
        //System.out.println(Color.blue);
        label.setIcon(icon12);
    }

    @Override
    public void mouseEntered(MouseEvent e) {
        //when mouse enters a component..like hover
        System.out.println("Label entered");
        //label.setBackground(Color.green);
        label.setIcon(icon11);

    }

    @Override
    public void mouseExited(MouseEvent e) {
        //when mouse exits component; stop hover
        System.out.println("Label left");
        //label.setBackground(Color.red);
        label.setIcon(icon10);
    }
}


//Drag and drop
class Dragpanel extends JFrame {
    Holdsimage image_holder = new Holdsimage();
    Dragpanel(){
        this.add(image_holder);
        this.setTitle("Drag n drop");
        this.setSize(600, 420);
        this.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        this.setVisible(true);
    }
}
class Holdsimage extends JPanel{
    ImageIcon icon10 = new ImageIcon("C:\\-VEES\\Repet_ j\\xsecond\\icon4.png");
    final int WIDTH = icon10.getIconWidth();
    final int HEIGHT = icon10.getIconHeight();
    Point imagecorner;
    Point previous_point;
    Holdsimage(){
        imagecorner = new Point(0,0);
        clicklistener clicker = new clicklistener();
        draglistener dragger = new draglistener();
        this.addMouseListener(clicker);
        this.addMouseMotionListener(dragger);
    }
    public void paintComponent(Graphics g){//repaaints image after repositioning it
        super.paintComponent(g);
        icon10.paintIcon(this, g, (int)imagecorner.getX(), (int)imagecorner.getY());//jpanel, graphic, int x, int y; gets new position for the image

    }
    private class clicklistener extends MouseAdapter{//waits till mouse cliked
        public void mousePressed(MouseEvent e){
            previous_point = e.getPoint();//updating previous point to where its clicked
        }
        
    }
    private class draglistener extends MouseMotionAdapter{//allows moving image with moving mouse
        public void mouseDragged(MouseEvent e){
            Point currentpt = e.getPoint();
            imagecorner.translate((int)(currentpt.getX() - previous_point.getX()), (int)(currentpt.getY() - previous_point.getY()));
            previous_point = currentpt;
            repaint();
        }
    }
}


//Key bindings
class myBindings{
    JFrame frame;
    JLabel label;
    Action up;
    Action down;
    Action left;
    Action right;
    myBindings(){
        frame = new JFrame();
        frame.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        frame.setSize(420,420);
        frame.setLayout(null);
        label = new JLabel();
        label.setBounds(100,100,100,100);
        label.setBackground(Color.CYAN);
        label.setOpaque(true);
        up = new upAction();
        down = new downaction();
        left = new leftAction();
        right = new rightAction();//for only swing components
        label.getInputMap().put(KeyStroke.getKeyStroke('s'), "down_action");//keystoke n its action
        label.getActionMap().put("down_action", down);
        label.getInputMap().put(KeyStroke.getKeyStroke("LEFT"), "left_action");//keystoke n its action
        label.getActionMap().put("left_action", left);
        label.getInputMap().put(KeyStroke.getKeyStroke('w'), "up_action");//keystoke n its action
        label.getActionMap().put("up_action",up);
        label.getInputMap().put(KeyStroke.getKeyStroke("RIGHT"), "right_action");//keystoke n its action
        label.getActionMap().put("right_action", right);
        frame.add(label);
        frame.setVisible(true);

    }
    class upAction extends AbstractAction{
        @Override
        public void actionPerformed(ActionEvent e) {
           label.setLocation(label.getX(), label.getY()-10);
        }
        
    }
    class downaction extends AbstractAction{
        @Override
        public void actionPerformed(ActionEvent e) {
           label.setLocation(label.getX(), label.getY()+10);
        }
        
    }
    class leftAction extends AbstractAction{
        @Override
        public void actionPerformed(ActionEvent e) {
           label.setLocation(label.getX()-10, label.getY());
        }
        
    }
    class rightAction extends AbstractAction{
        @Override
        public void actionPerformed(ActionEvent e) {
           label.setLocation(label.getX()+10, label.getY());
        }
        
    }
}


//2D Painting
class Canvas_paint extends JFrame{
    Draw_panel draw_panel;
    Canvas_paint(){
        this.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
       
        draw_panel = new Draw_panel();
        this.add(draw_panel);
        this.pack();
        //this.setLocationRelativeTo(null);
        this.setVisible(true);
    }//paint method invoked behind the scenes like..all the time with frames, here we override it
    /* public void paint(Graphics g){
        Graphics2D g_2d =(Graphics2D) g;//child class of graphics g..but updated; this casts it as 2d obj
        g_2d.drawLine(0,0,500,500);//x1,y1,x2,y2; not necesarrily at 0,0, coz window bar overlaps graphics area...easier to draw on panel
    } */
}
class Draw_panel extends JPanel{
    Image img;
    Draw_panel(){
        this.setPreferredSize(new Dimension(600,600));
        img = new ImageIcon("C:\\-VEES\\Repet_ j\\xsecond\\icon15.jpeg").getImage();
    }
    public void paint(Graphics g){
        Graphics2D g_2d =(Graphics2D) g;
        g_2d.drawImage(img, 0,0, null);//image, coordinates, image observer
        g_2d.setPaint(Color.red);
        g_2d.setStroke(new BasicStroke(5));//size of stroke
        g_2d.drawLine(0,0,500,500);//gottA BE AT THE END
        g_2d.setPaint(Color.pink);
        //g_2d.drawRect(0,0,100,200);//x,y,width,height
        g_2d.fillRect(0,0,100,200);//fills it
        g_2d.setPaint(Color.blue);
        g_2d.drawOval(100, 150, 300,50);
        g_2d.setPaint(Color.yellow);
        g_2d.drawArc(100,200, 100,100,0,180);//x,y,width,height,startangle,arcangle-0-180 is semicircle 180-180 flips semicircle
        g_2d.setPaint(Color.orange);
        g_2d.fillArc(90,300,100,100,25,300);//btwn 0 n 360
        g_2d.setPaint(Color.black);
        g_2d.drawArc(90,300,100,100,25,300);
        int[] xPoints = {150,250,350,450};
        int[] yPoints = {300,150,300, 150};//4 x n y points four 4 corners 
        g_2d.drawPolygon(xPoints, yPoints,4);//fillpolygon
        g_2d.setPaint(Color.magenta);
        g_2d.setFont(new Font("Bradley hand ITC", Font.BOLD, 50));
        g_2d.drawString("Quite a day", 40,80);//text,x,y at bottom left of string
        

    }
}


//2d animation
class BounceFrame extends JFrame{
    BouncePanel panel; 
    BounceFrame(){
        this.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        panel = new BouncePanel();
        this.add(panel);
        this.pack();
        this.setVisible(true);
    }
}
class BouncePanel extends JPanel implements ActionListener{
    final int panel_width = 474;
    final int panel_height = 474;//best to define this for now-bounces around within the panel
    Image burger_img;
    Image back_img;
    Timer timer;
    int speed_x=7;
    int speed_y=13;//if equal itll be diagonal
    int x = 0;
    int y = 0;
    BouncePanel(){
        this.setPreferredSize(new Dimension(panel_width, panel_height));
        this.setBackground(Color.black);
        back_img = new ImageIcon("C:\\-VEES\\Repet_ j\\xsecond\\icon15.jpeg").getImage();
        burger_img = new ImageIcon("C:\\-VEES\\Repet_ j\\xsecond\\icon8.png").getImage();
        timer = new Timer(100, this);//delay ms, action listener; after 1s it performs an action
        timer.start();//starts timer when panel instantiated
    }
    public void paint(Graphics g){
        super.paint(g);//paints background
        Graphics2D g2d = (Graphics2D) g;
        g2d.drawImage(back_img, 0, 0, null);
        g2d.drawImage(burger_img, x, y, null);
    }
    @Override
    public void actionPerformed(ActionEvent e) {
       if (x>=panel_width - burger_img.getWidth (null) || x<0){
            speed_x = speed_x*-1;//img is top left corner org
        }
        x += speed_x;
        if (y>=panel_height - burger_img.getHeight(null) || y<0){
            speed_y = speed_y*-1;//img is top left corner org
        }
        y += speed_y;
        repaint();//redraws the graphics
    }
}