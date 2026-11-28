""" import csv
item1 = "phone"
item1_price = 100
item1_quantity = 5
item1_total_price = item1_quantity*item1_price
class Store_item:
    #method with __ is magic special method, init is called upon object..instance creation
    def __init__(self):
        print("I've been made")
    #pypy passes object as argument to the method class, thats y we start with self, can be called whatevs, but self works 
    def total_price(self, x, y):
        return x*y
item2 = Store_item()
item2.name = "Phone"
item2.price = 100
item2.quantity = 5 #now these variables are related, unlike the previous vars which are standalone
print(item2.total_price(item2.price, item2.quantity))#lol not quite a..number coz one of the variables was a string
class Item_store:
    pay_rate = 0.9#outside initializer if going to be called with or without object creation--class attribute
    all_inst_list = []
    def __init__(self, name: int, age: int, color="black"):
        assert name != "KIt", f"really gotta be not {name} lolol"#assertion error like excepetion message when name = KIt, good for bug catching
        print("i am: ", name, age)
        print(type(age))
        self.name = name#dynamic attribute assignment
        Item_store.all_inst_list.append(self)
    def printer(self):
        return self.price*self.quantity - self.pay_rate #class att.s must be referenced to class if its to remain constant, changing to self reads from instance level, which is more flexible
    def __repr__(self):
        #returns str responsible for reepresenting an instance
        return f"Item('{self.name}')"
    @classmethod #makes t not an instance method but a class method-passes class refence as an arg
    def instantiator_csv(cls):
        with open("thorn/basic/poop.csv") as filer:
            reader = csv.DictReader(filer)#reads file as dict, data passed as strings, can convert when float(i.get(no))
            read_list = list(reader)
        for i in read_list:
            print(i)
            name = i.get("name")
            age = i.get("age")
item1 = Item_store("KIti", "owi")
item2 = Item_store("Kear", "meopow")
item3 = Item_store("KIii", "ow")
item4 = Item_store("lioi", "mii")
item1.height = 56#can still add more attributes outside the init,
print(Item_store.pay_rate)
print(list(Item_store.__dict__))#class level attributes
print(list(item1.__dict__))#instance level att-name, height
item1.pay_rate = 908
print(item1.pay_rate)
print(Item_store.all_inst_list)#for elements for forinstances
for i in Item_store.all_inst_list:
    print(i.name)
Item_store.instantiator_csv() """


""" class Pet:
    pets = []#[Kit, 45, 23.8, Luna, 17, 20.1]
    def __init__(self, name, age:int, height:float):
        assert type(age) == int
        assert type(height) == float
        self._name = name
        self.age = age
        self.height = height 
        Pet.pets.append(self)
    def __repr__(self):
        return f"{self.__class__.__name__}({self.age}, {self._name}, {self.height})"#that long self.calss prints outwhat class it is
    @staticmethod#dont send in class refence like all other methods, self not required for static methods; static methods for things not unique per instance,  class methods are used to manipulate different structures of data to instantiate objects, like with a csv; i think both em can be called from instance level, but thaat's like rare. 
    def is_int(num):
        if isinstance(num, float):
            return num.is_integer()#only for ints...returns false
        elif isinstance(num, int):
            return True
        else:
            return False
    @property
    def const_name(self):
        return self._name #now its non-modifiable coz of the single underscore..apparently        
class Cat(Pet):
    def __init__(self, x, y, r, furs):
        super().__init__(x, y, r)#initializes from parent class instead of copying the same code from the first class here to initialize it..must initalize all of em
        self.furs = furs
    @property#read-only, cant be modified
    def my_rom(self):
        return self._name
Kit = Cat("Kit", 45, 23.8, 5)
print(Kit)
print(Pet.is_int(90.9))
Luna = Cat("Luna", 17, 20.1, 3)
print(Luna.furs)
print(Pet.pets)
print(Kit.my_rom)
print(Luna.const_name)
Luna.name = "Gummy"
print(Luna.const_name)#nice, without underscore its modifiable, with underscore its not; using __name makes it private and unaccessible apparently, even by child classes
"""

class Cows:
    def __init__(self, x, y):
        self.__jina = x#encapsulated and only seen with getters n setters; abstraction hides unnecasry details, like all the lots of processses in sending automatc mail, can make method with -- to make it __private; only called in classs; thats abstractions; inheritance is the making of the children; polymorphism is ability to deal with diff data types....like the len fxn; k here in poop a fxn in superclass can b applided with child classes ig
        self.mwaka = y
    @property
    def name_rom(self):
        print("getting...")
        return self.__jina # getter
    @name_rom.setter
    def name_rom(self, y):
        if len(y)>10:
            raise Exception("name too long")
        else:
            print("setting...")
            self.__jina = y
cow1 = Cows("Randy", 46)
#print(cow1.__jina)--inaccessible
print(cow1.name_rom)#actually gets my name
cow1.name_rom = "Fisco"
print(cow1.name_rom)#now name is the changed;  