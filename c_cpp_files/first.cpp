#include <iostream>
#include <cmath>
using namespace  std;

/* int main(){
    cout << "sup\n" <<endl;
    cout << "supyy" <<endl;
    cout<<"    ."<< endl;
    cout<<"   /|\\"<< endl;
    cout<<"  / | \\"<< endl;
    cout<<" /  |  \\"<< endl;
    cout<<"|   |   |"<< endl;
    cout<<"|   |   |"<< endl;
    cout<<"|___|___|"<< endl;
    return 0;
} */

/* int main(){
    string name = "Min";
    int age;
    age = 45;
    cout<<"Hello "<< name <<endl;
    name = "Elisa";
    cout<<name<< " is "<<age<< " years of age"<<endl;
    cout<<"notes";
} */

/* int main(){
    char grade = '[';
    string line = "giraffe🦒";
    int age = -90;
    float number = 6.88;
    double ret = 67.900;
    bool isMale = false;
    cout<<isMale;

    return 0;
} */

/* int main(){
    cout << "Su \np ";
    cout <<"Meow"<< endl;
    string phase = "Phase 1";
    cout << phase.length() <<endl;
    cout << phase[4] << endl;
    phase[4] = 'a';
    cout << phase[4] << endl;
    cout << phase.find("hasa", 0)<<endl;
    string phase2 = phase.substr(2,3); 
    cout << phase2 <<endl ;
    return 0;
} */


/* int main(){
    cout << (5 - 7) * 9 <<endl;
    cout << 10 % 4 <<endl;
    double num = 90;
    num++;
    cout << num <<endl;
    num--;
    cout << num <<endl;
    ++num;
    cout << num <<endl;
    num /= 98;
    cout << num <<endl;

    int num1 = 7;
    double num2 = 3.22;
    cout << num1 + num2 <<endl ;
    cout << pow(num1, 2) <<endl ;
    cout << sqrt(49) <<endl;
    cout << round(4.5) <<endl;
    cout << floor(9.6) <<endl;
    cout << ceil(2.2) <<endl;
    cout << fmax(3, 10)<<endl;
    cout << fmin(0, 8)<<endl;
    return 0;
    
} */

/* int main(){
    const int X = 8;
    const int NUM = 8;
    cout << X << endl;
    return 0;
}
 */

/* int main(){
    cout << "enter age:" <<endl;
    int age;
    cin >> age;
    cin.ignore();
    cout <<"You are "<< age << " years old." <<endl;
    string name;
    cout << "name? "<<endl;
    getline(cin, name);
    cout << "hi "<< name <<endl;
    
    return 0;
}  */



/* int main(){
    double x, y;
    cout << "numbr one: " <<endl;
    cin >> x;
    cout << "number 2: " << endl;
    cin >> y;
    cout << x + y;


    return 0;
} */

/* int main(){
    string x,y,z;
    cout<< "Gimme color" <<endl;
    getline(cin, x);
    cout << "Gimme noun" <<endl;
    getline(cin, y);
    cout<<"Gimme state" <<endl;
    getline(cin, z);
    cout<<"i live in "<<z<<" and my cat is "<<x<<" and i am in a "<<y<<endl;
}  */

/* int main(){
    int luck[] = {1, 1, 2};
    cout << luck[2]<<endl;
    luck[30] = 9;
    cout<< luck[30];

    return 0;
} */

/* void sayHi(string x, int age);

int main(){
    string name;
    cout << "Hello! You are: "<<endl;
    getline(cin, name);
    int age;
    cout<<"age:? "<<endl;
    cin>>age;
    sayHi(name, age);
    return 0;
} 
void sayHi(string x, int age){
    cout << "Sup ma dimmed "<< x <<" Youre "<< age;
}

 */

/* int cube(int x){
    return x*x*x;
}
int main(){
    int y;
    cout<<"Gimme a number: "<<endl;
    cin>>y;
    cout<<cube(y);
    return 0;
} */

/* int main(){
    bool female = false;
    bool tall = true;
    if(female && tall){
        cout << "not Male and short"<<endl;
    }else if(female || !tall){
        cout <<"Female";
    }else{
        cout << "wat r u"<<endl;
    }
    int x = -8;
    if(x){
        cout <<"x is true";
    }else if(!x){
        cout <<"x is 0";
    }
    return 0;
} */

/*int get_max(int x, int y, int z){
     int result;
    if(x > y && x > z){
        result = x;
        cout << "You is older :)" <<endl;
    }else if(y>x && y>z){
        result = y;
        cout << "Cat is older :)" <<endl;
    }else{
        cout<<"Unqualified"<<endl;
        result = z;
    }
    
    return result;
}
main(){
    int a, b, c;
    cout << "Your age: "<<endl;
    cin >> a;
    cout <<"Cat age: "<<endl;
    cin >> b;
    cout << "Cup age: "<<endl;
    cin >> c;
    cout << get_max(a, b, c) << " is greater. ";

} */

/* int main(){
    double x, y;
    char op;
    cout<< "First number: "<<endl;
    cin>>x;
    cout<< "Second number: "<<endl;
    cin>>y;
    cout<< "Operation (e.g + - / *)"<<endl;
    cin>>op;
    double result;
    if(op == '+'){
        result = x + y;
    }else if(op == '-'){
        result = x - y;
    }else if(op == '/'){
        result = x / y;
    }else if(op == '*'){
        result = x * y;
    }else{
        result = -1;
        cout<<"invalid data"<<endl;
    }
    cout << "result of "<< x <<" "<<op<<" "<< y << " : " << result <<endl;
    return 0;
}
 */

/* int main(){
    int x,y,z;
    x = 0; y = 1;
    while (x+y<100){
        z= x + y; 
        cout<<z<<endl;
        x = y;
        y = z;
    }

    return 0 ;
} */

/* string getday(int x){
    string day;
    switch (x)
    {
    case 1: day = "Sunday";
    break;
    case 2: day = "Monday";
    break;
    case 3: day = "Tuesday";
    break;
    case 4: day = "Wednesday";
    break;
    case 5: day = "Thursday";
    break;
    case 6: day = "Friday";
    break;
    case 7: day = "Saturday";
    break;
    default: day = "Oblivion day";
    break;
    }
    return day;
}
main(){
    int guess;
    cout <<"pick a number from 1 to 7"<<endl;
    cin >> guess;
    cout<< "It is " << getday(guess) << " on Neptune lol";

} */

/* main(){
    int index = 99;
    while(index<= 10){
        cout<< index<<endl;
        index++;
    }
    do{
        cout<<"hi -  ";
        index ++;
    }while (index <= 100);
} */

/* main(){
    int num = 9;
    int guess;
    int i = 3;
    do{
        cout<<"guess me age"<<endl;
        cin>>guess;
        i--;
        if(guess == num){
            break;
        }
        cout<<"Sowwy no...you now have "<< i << " trials left"<<endl;
    }while(guess!= num && i> 0);
    if(guess == num){
        cout<<"Winner!";
    }else{
        cout<<"Game over.";
    }

} */ 

/* main(){
    int rays[]= {5, 4, 3, 2, 1};
    int size = sizeof(rays) / sizeof(rays[0]);
    for(int i = 0; i< size; i++){
        cout<<rays[i]<<endl;
    }
}  */

/* int powering(int base, int power){
    int result = 1;
    for(int i = 1; i <= power; i++){
        result *= base;
    }
    return result;
}
main(){
    cout<< powering(2, 3);
}
 */

/* main(){
   int rays[][2] = {
    {9,8},{5,6},{4,3}
   };
    string wenas[3][2]={
    {"Seat", "cows"}, {"goils", "yepti"}, {"iolpu", "iujmi"}
   };
   for(int i=0; i<3; i++){
    for(int j = 0; j<2; j++){
        cout << rays[i][j]<<endl;
    }
   }
} */

/* int main(){
    int age = 8;
    double gpa = 6.99;
    string name = "Kit";

    cout <<"age: "<<&age<<endl;
    cout <<"gpa: "<<&gpa<<endl;
    cout <<"name: "<<&name<<endl;

    int *pAge = &age;
    double *pGpa = &gpa;
    string *name_p = &name;
    cout << pAge <<endl;
    cout << pGpa <<endl;
    cout <<name_p <<endl;

    cout << *pAge <<endl;
    cout << &*pAge <<endl;
    cout << &pAge <<endl;
    return 0;
}
 */

/* class Book{
    public:
    string title;
    string author;
    int pages;
};
main(){
    Book firstbook;
    firstbook.title = "Stories of a story";
    firstbook.author = "Reflector";
    firstbook.pages = 49;
    Book cook2;
    cook2.title = "Heima";
    cout<<firstbook.title<<endl;
    cout<<cook2.title<<endl;
} */

/* class Cat{
    public:
    string name ;
    int age;
    string color;
    Cat(){
    name = "tbd";
    age = 9;
    color ="white";
    }

    Cat(string a_name, int a_age, string a_color){
        name = a_name;
        age = a_age;
        color = a_color;
    }
    
};

main(){
    Cat cat1("Kit", 8, "gray");
    cout<<"Cat name: "<< cat1.name<<endl;

    Cat cat2;
    cout<<cat2.name; 
} */ 

/* int main(){
    float x, y;
    cout<<"Enter first number: ";
    cin>>x;
    cout<<"Enter second number: ";
    cin>>y;
    float product = x*y;
    cout<<"Product: "<<product;
    return 0;
} */

/* class Student{
    public:
    string name;
    double gpa;
    Student(){
        name = "null";
        gpa = 0;
    }
    Student(string x, double y){
        name = x;
        gpa = y;
    }
    bool hasPassed(){
        if(gpa >= 5){
            return true;
        }
        return false;
    }
} ;
main(){
    Student subject1("Kitana", 4.7);
    Student subject2("Eloisa", 9.7);
    Student subject3;
    cout<<subject2.hasPassed();
    cout<<subject3.name;
    cout<<subject3.hasPassed();
} */

/* class Movie{
    private:
    double rating;
    public:
    string title;
    double length;
    Movie(string x, double y, double z){
        title = x;
        length = y;
        setter_rating(z);
    }
    void setter_rating(double a){
        if(a >=0 && a<=10){
            rating = a;
        }else{
            rating = -1;
        }
        
    }
    double return_rating(){
        return rating;
    } 
};

int main(){
    Movie alice("Still ALice", 2.18, 81.9);
    //alice.setter_rating(9.8);
    cout << alice.return_rating()<<endl;
    return 0;
} */

/* class Chef{
    public:
    void chicken(){
        cout<<"Chiken moode"<<endl;
    }
    void beef(){
        cout<<"Beef moode"<<endl;
    }
    void pasta(){
        cout<<"pasta moode"<<endl;
    }
};

class Italiano : public Chef{
    public:
    void pizza(){
        cout<<"pizza too yo"<<endl;
    }
    void pasta(){
        cout<<"italiano make better pasta"<<endl;
    }
};

main(){
    Chef gustav;
    gustav.chicken();
    Italiano italian_gustav;
    italian_gustav.beef();
    italian_gustav.pizza();
    italian_gustav.pasta();
}
 */

/* class Sum{
    private:
    int x,y;
    public:
    Sum(int a, int b){
        x = a;
        y = b;
    }
    int final(){
        int result = x + y;
        return result;
    }
};

main(){
    int x, y;
    cout<<"First integer: "<<endl;
    cin>>x;
    cout<<"Second integer: "<<endl;
    cin>>y;
    Sum input(x, y);
    cout<< input.final();
} */

/* int main(){
    int x;
    cout<<"First integer: "<<endl;
    cin>>x;
    double remainder = x % 2;
    if (remainder == 0){
        cout<< "even, : "<<remainder<<endl;
    }else{
        cout<<remainder;
    }
    return 0;
} */

/* int main(){
    int x=150;
    while(x<=150 && x>=100){
        if(x%2 == 0){
          cout<<x<<endl;  
        }
        x-=1;
    }
    return 0;
} */

/* int main(){
    int age = 5;
    
    cout<<age;
    return 0;
} */