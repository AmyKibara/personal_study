#ROCK.PAPER.SCISSORS
""" import random
def get_choice():
    player_choice = input("ROCK/ PAPER/ SCISSORS: ")
    options = ["rock", "paper", "scissors"]
    comp_choice = random.choice(options)
    selects = {"player": player_choice, "computer": comp_choice}
    return selects
def get_winner(x, y):
    print(f"You: {x} Computer: {y}")
    if x == y:
        return "TIE"
    elif x == "rock":
        if y == "scissors":
            return "You win"
        else:
            return  "Computer wins"
    elif x == "paper":
        if y == "rock":
            return "You win"
        else:
            return "Computer wins"
    elif x  == "scissors":
        if y == "paper":
            return "You win"
        else:
            return "Computer wins"
    else:
        return "TYPO"
guesses = get_choice()
result = get_winner(guesses["player"], guesses["computer"])
print (result) """


""" 
age = "meow"
print(age)
print(type(age) == str)
choice = 2.
print(type(choice))
print(isinstance(choice, int))
realtor = bool(89.08)
print(isinstance(realtor, bool))
value = str("kloi")
print(isinstance(value, int))

print(69%7)#6
print(69.999//7)#floor
agen = 67
agen %= 9
print(agen)

first = 0
second = []
third = False
print(not second)#is second false....returns either true or false
print(first and second and third)#first false value,if all true otherwise last value
print(first or second)#first true value, if both false, then last value returned

def checker(x):
    if x<18:
        return "Go HOME KID"
    else:
        return "Avoid DUI's"
print(checker(78))

def bar(x):
    return "Yaaarrr" if x==60 else "naaarrr"
print(bar(60))

age = 45
status = "Adult" if age == 45 else "Minor"
print(status)

statement = "kit is five"
statement += "0789"
print(statement.upper())
print(statement.title())
print(statement.islower())
print(statement.startswith("hello kit"))
print(statement.replace("kit", "luna"))
print(statement.strip())
print(statement.find("li"))
print(statement.isalpha())
print(statement.isalnum())
print(statement.isdecimal())
print(statement.split())
print(statement.join("luna"))
print((statement))
print("five" in statement)
print(WE 
ARE
ANCIENT)

print("\"Klio\"")
print('"K\tlios\'"')
heta = "Klio"
print(heta[1:7])
done = -1
print("yes" if done == 9 else "nope")

book1 = 0
book2 = 789
book3 = any([book1, book2])
book4 = all([book1, book2])
print(book4)

common = 2+3j
num = complex(2,3)
print(common.real, common.imag)
print(num.real, num.imag)
print(type(num))

print(abs(-8.9))
print(round(4.69, 2))

from enum import Enum
class x(Enum):
    INACTIVE = 0
    ACTIVE = "Kit"
print(x.ACTIVE.value)
print(x("Kit"))
print(x['ACTIVE'])
print(list(x))
print(len(x))

#agens = input("What is your age_")

cats = ["Kit", 3, "typo", 34.98, True]
print("kit" in cats)
print(cats[2])
print(cats[:2])
cats.append("kiolp")
print(cats)
cats.extend(["oikop", 8, "kiolplki"])
print(cats)
cats += ["newlist", 9.9]
print (cats)
cats.remove("Kit")
print(cats)
cats.pop()
print(cats)
cats.insert(2, "inserted")
print(cats)
cats[1:1] = [9, 878.9]
print(cats)

#lists
dogs = ["kenai", "Keeta", "Buckie", "glasgow", "toka"]
dogslist1 = dogs[:]
dogs.sort(key=str.lower)
print(dogs)
print(dogslist1)
print(sorted(dogslist1, key=str.lower))

#tuples
cats = ("kit", "gumball", "darwin", "anais")#cant sort tuple
print(cats[1:3])
print(cats.index("anais"))

#dicts(sets with keys)
cows = {"name" : "Daisee", "age" : "8"}
print(cows["age"])
print(cows.get("color", "brown"))
print(list(cows.keys()))
print(list(cows.values()))
print(list(cows.items()))
cows["food"] = "grass"
print(cows)
new_cow = cows.copy()
del cows["food"]
print(cows)
print(cows.pop("name"))
print(cows)
print(cows.popitem())
print(cows)

#sets
names = {"Kit", 9, "Sets", 9}
names2 = {"Sets"}
meetingpoint = names & names2
print(meetingpoint)
print(names | names2)
print(names - names2)
print(names > names2)
print(names < names2)
print(list(names))

def timing(x = "user"):
    print(f"Hello {str(x)} 😀")
timing("Tim")
timing(14)
timing()

#dicts can be changed
def changer(x):
    x["start"] = "yes"
drive = {"start": "no"}
changer(drive)
print(drive)

def hello(x):
    if not x:
        return "bye", 90, "yada "
    print("hello " + x)
print(hello(0))

def luna(colors):
    def dominant(y):
        print(f"I see {y} now but it.s totes grey")
    list = colors.split()
    for x in list:
        dominant(x)  
luna("KIT SCRATCHY THE FIRST")   

def  cal():
    x = 0
    def add():
        nonlocal x
        x += 2
        print(x)
    add()
cal()

def rasp():
    x = 0
    def resp():
        nonlocal x
        x += 3
        return x
    return resp
new_fxx = rasp()

print(new_fxx())
print(new_fxx())
print(new_fxx())
 """


#objects
""" 
age = 8875
print(age.real)
print(age.imag)
print(age.bit_length())

items = [1, 2]
items.append(5)
print(items)
print(id(items))#location """


#loops
""" 
passed = True
while passed == True:
    print("Yooooo")
    passed = 0
item = [4, 8, "kit", 5]
for x in enumerate(item):#gives index too
    print(x)

for y in range(1,10,2):
    print(y) """

""" item = [1,2,3,4,5,6]
for x in item:
    if x == 3:
        #continue...skips 3
        break
    print(x) """


#classes
""" class Animal:
    def walk(self):
        print("walking.....la.dee.daaa")

class Cat(Animal):
    def __init__(self, x, y): #constructor
        self.name = x
        self.age = y
        
    def meow(self):
        print("meow!")

Kit = Cat("Luna", 67)
print(Kit.name)
print(Kit.age)
Kit.meow()
Kit.walk() """


#imports
""" import thorn.newlib.second as second
#second.bark()
from thorn.newlib.second import bark
bark()
second.scratchy()
 """

""" from newlib import second
second.bark()
from newlib.second import scratch
scratch()
import math #or from math import sqrt
print(math.sqrt(4))
 """


#sys arguments
""" import sys
name = sys.argv[0]
print(f"Hello {name}")#Hello c:/-VEES/thorn/first.py
print(type(name))#str """

""" import argparse
Parser = argparse.ArgumentParser(
    description= 'This accepts cat names'
)
Parser.add_argument('-c', '--color', metavar='color', required=True, choices={'red', 'blue'}, help='color to search for' )
args = Parser.parse_args()
print(args.color) """


#lambda fxns
""" function1 = lambda num: num * 2
print(function1(7))
function2 = lambda a,b : a*b
print(function2(3, 7))

list1 = [1,2,3]
list2 = map(lambda a : a * 2, list1)
print(dict(list2)) """

""" list1 = [4,3,2,1]
list2 = filter(lambda y : y % 2 != 0, list1)
print(list(list2)) """

""" from functools import reduce
costs = [(60, 50), (98, 709)]
sum = reduce(lambda a,b: a[1 ]+ b[0], costs)
#for x in costs:
#   sum += x[1]#Takes final value in first....tuple whatever its called
print(sum) """


#recursion-fxn calling itself...base case n recursive thing
""" def factorial(x):
    if x == 1: return 1
    return x * factorial(x-1)
print(factorial(3)) """


#decorators
""" def mydeco(x):
    def enclosed():
        print("hola")
        mainone = x()
        print("ciao")
        return mainone
    return enclosed
@mydeco
def sup():
    print("sup")
sup() """


#docstrings...""" comment more or less """
""" class Dog:
    def __init__(self, x, y):
        //Make a dog
        self.name = x
        self.age = y
    def bark(self):
        //dog is alaiveee
        print("bark.")
print(help(Dog))#we get them comments instead of fxn """


#annotations-accepts only ints and returns only ints, otherwise just skipped.....k this one is just a suggestion rn
""" def add(x : int) -> int:
    return x+1
add(8.9098)
count : int = 4.90988
add(count) """


#exceptions
""" try:
    result = 2/0
except ZeroDivisionError:
    print("dividing by zero...")
finally:
    result = "infinity"
print (result)

try:
    raise Exception('My error.')
except Exception as y:
    print(y)

class DognotFound(Exception):
    print("nope just checkin")
    pass#no code in this class
try:
    raise DognotFound()
except DognotFound:
    print("no.dog")
 """

#with and exceptions and files...with automatically closes
""" file1 = "C:/Users/user/OneDrive/Desktop/txts/fungi.txt"
try:
    file2 = open(file1, 'r')
    content = file2.read()
    print(content)
finally:
    file2.close()

with open(file1, 'r') as file3:
    contemt = file3.read()
    print(contemt) """


#list compressions
""" numbers = [1,2,3,4,5,6]
numbers_power_2 = [n**2 for n in numbers]
print(numbers_power_2)

numbers2 = []#or using for loop
for x in numbers:
    numbers2.append(x**7)
print(numbers2)

numbers3 = list(map(lambda x: x**3, numbers))#or with lambda
print(numbers3) """


#polymorphism...same method,fxn in separate classes
""" class Dog:
    def eat(self):
        print("Dog food yo!")
class Cat:
    def eat(self):
        print("Cat food yo!")
pet1 = Cat()
pet2 = Dog()
pet1.eat()
pet2.eat() """


#operator overloading
""" class Cow:
    def __init__(self, x, y):
        self.name = x
        self.age = y
    def __gt__(self,z):#greater than i think...to make it respond to > 
        return True if self.age > z.age else False
    def __add__(self, res):
        return self.age + res.age
Roger = Cow("Roger", 90)
syd = Cow("syd", 900)

print(Roger > syd)
print(Roger + syd) """

#BLACKJAK
#list is [], sets {}, dicts{} have keys and values, the key acts like an index more or less
#insert requires index and item, append uses item strictly to the end and extends adds to the end, an entire list, like breaks down strings into lists,ideal for adding more than one item; pop accepts index, remove accepts item
#x is not a number in for loop, tis each item in the list, range starts from 0
#random has various methods, like choice for one in a list or shuffle to change the order
#words or and not for || && 
#class made like a variable, object like var to fxn call no brackets and i think all its fxns have to have self(references an instance), and constructors called __init__, for var in a class to be accessed by multiple fxns has to be like self.cards, doesn't have to be self if its just used by one fxn
#  instance created like fxn call2, maybe when to make a class return something it has to be in a fxn
#int() to make sure its an int
#enumerate returns card and index together like (0, 4), if for i, x in enumerate(stufffs) it separates index and item


""" suit = suits[1]
rank = 'K'
value = 10
print(f"Your card is: {rank} of {suit} 😀")
print("Available suits:")
suits.append("snakes")
suits.pop(-1) """

""" hand = deal(5)
single = hand[0]
rank = single[1]
if rank == 'A':
    value = 11
elif rank == 'K' or rank == 'Q' or rank == 'J':
    value = 10
else:
    value = rank
rank_dict = {"rank" : rank, "value" : value}
print(rank_dict['rank'], rank_dict['value']) """

import random
class Deck:
    def __init__(self):
        suits = ["spades", "hearts", "clubs", "diamonds"]
        ranks = [
            {"rank": "A", "value": "11"},
            {"rank": "2", "value": "2"},
            {"rank": "3", "value": "3"},
            {"rank": "4", "value": "4"},
            {"rank": "5", "value": "5"},
            {"rank": "6", "value": "6"},
            {"rank": "7", "value": "7"},
            {"rank": "8", "value": "8"},
            {"rank": "9", "value": "9"},
            {"rank": "10", "value": "10"},
            {"rank": "J", "value": "10"},
            {"rank": "Q", "value": "10"},
            {"rank": "K", "value": "10"},
        ]

        """ Merging the suits, ranks and values"""
        self.cards = []
        for x in suits:
            for y in ranks:
               """ Linking card properties class and the entire deck"""
               self.cards.append(Card(x,y))
    def shuffle(self):
        if len(self.cards) > 1:
            random.shuffle(self.cards)
    """ Dealing a specified number of cards """
    def deal(self, num):
        cards_dealt = []
        if len(self.cards) == 0 or num > len(self.cards) :
            return f"Cannot draw {num} cards"
        else:
            for _ in range(num):
                card = self.cards.pop()
                cards_dealt.append(card)
            return cards_dealt

""" Card properties, suit and rank """
class Card:
    def __init__(self, suit, rank):
        self.suit = suit
        self.rank = rank["rank"]
        self.card_value = int(rank["value"])
    def __str__(self):#returns a string i think when card instance is printed out
        return (f"{self.rank} of {self.suit}")

class Hand:
    """ Making dealer """
    def __init__(self, dealer=False):
        self.cards_hand = []
        self.value = 0
        self.dealer = dealer
    """ Getting them cards..for dealer idk """
    def get_hand_cards(self, card_list):
        self.cards_hand.extend(card_list)
    def calc_value(self):
        self.value = 0
        has_ace = False
        for x in (self.cards_hand):
            self.value += x.card_value
            if x.rank == 'A':
                has_ace=True
        if has_ace and self.value > 21:
            self.value -= 10
    def get_value(self):
        self.calc_value()
        return self.value
    def blackjack(self):
        return self.get_value() == 21
    def display(self, show_dealer = False):
        print(f'''{"Dealer's" if self.dealer else "your"} hand:''')
        for index, x in enumerate(self.cards_hand):
            if index == 0 and self.dealer and not show_dealer and not self.blackjack():
                print("hidden")
            else:
                print(x)
        if not self.dealer:
            print("Value: ", self.get_value())
        print()


class Game:
    def play(self):
       game_number = 0
       games_to_play = 0
       while games_to_play<=0:
        try:
                games_to_play = int(input("How many games u wanna play?"))
        except:
            print("You must enter an integer")
        while game_number<games_to_play:
            game_number += 1
            deck = Deck()
            deck.shuffle()

            player = Hand()
            dealer = Hand(dealer=True)
            #two cards to each player
            for x in range(2):
                player.get_hand_cards(deck.deal(1))
                dealer.get_hand_cards(deck.deal(1))
            print()
            print("*" * 30)
            print(f"Game {game_number} outta {games_to_play}")
            print("*" * 30)
            player.display()
            dealer.display()

            if self.winner(player, dealer):
                continue #increments to next game
            choice = ""
            while player.get_value() < 21 and choice not in ["s", "stand"]: # if choice isn't s or stand  
                choice = input("Hit or Stand: "). lower()
                print()
                while choice not in["s", "stand", "h", "hit"]:
                    choice = input("h or hit or s or stand please").lower()
                    print()
                if choice in ["h", "hit"]:
                    player.get_hand_cards(deck.deal(1))
                    player.display()

            if self.winner(player, dealer):
                continue

            player_value = player.get_value()
            dealer_value = dealer.get_value()

            while dealer_value < 17:
                dealer.get_hand_cards(deck.deal(1))
                dealer_value = dealer.get_value()
            dealer.display(show_dealer=True)

            if self.winner(player, dealer):
                continue

            print("Finally:")
            print("PLyar:", player_value)
            print("DLar:", dealer_value)
            self.winner(player, dealer, game_over=True)
        print("\nBuh bye")

    def winner(self, player_hand, dealer_hand, game_over = False):
        if not game_over:
            if player_hand.get_value()>21:
                print("Bust!")
                return True
            elif dealer_hand.get_value()>21:
                print("Dealer bust u win!")
                return True
            elif dealer_hand.blackjack() and player_hand.blackjack():
                print("Tie...")
                return True
            elif player_hand.blackjack():
                print("Blackjack!!")
            elif dealer_hand.blackjack():
                print("Blackjack!!not yours tho sowwy")
        else:
            if player_hand.get_value()>dealer_hand.get_value():
                print("Victory!")
            elif player_hand.get_value() == dealer_hand.get_value():
                print("Tie")
            else:
                print("Dealer wins")
            return True
        return False
g = Game()
g.play()