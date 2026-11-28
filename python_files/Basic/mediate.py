#lists-square brackets, allows multiple data types n duplicate elements
list1 = [1, 2, 3, 4, 5,"apple", "apple", "apple", "green", 1, "green", "green", "orange"]
print(list1)
list2 = list() #creates an empty list for later appending
print(list2)
print(list1[-1])#last element
for i in list1:
    print(i) #prints each element in the list
if "apples" in list1: #checks if item in list
    print("yep")
else:
    print("nope")
print(len(list2)) #length of list = 0; empty
list2.append("lemon")#takes only one argument
print(list2)
list1.insert(1,"blueberry") # specify index and item to insert
print(list1) 
item = list1.pop()#returns n remove last item
print(item) 
print(list1)
list1.remove("apple") #removes first instance of item
print(list1)
while 1 in list1:#removes all instances of 1
    list1.remove(1)
print(list1) 
list2.pop(0)
list2.extend(["apple", "green"])#adds multiple items as long as they're in a list
print(list2)
for i in list2: #removes multiple instances of two items, like 23, but for each item now instead of specifying 1 the for loop calls the item
    while i in list1:
        list1.remove(i)
print(list1) #prints list1 after removing items in list2
list2.clear()
print(list2)#empty
list1.reverse() #list1 in reverse order(returns none)
print(list1)
list2.extend([-2,7,9,4,-45,23,99])
list2.sort() #cant mix ints and strings
print(list2) #[-45, -2, 4, 7, 9, 23, 99]
list2.sort(key=abs) #sorts by absolute value
print(list2) #[-2, 4, 7, 9, 23, -45, 99]
list2.sort(reverse=True) #sorts in reverse order
print(list2) #[99, 23, 9, 7, 4, -2, -45]
newlist2 = sorted(list2, key=abs) #new sorted list, leaves original intact
print(list2)
print(newlist2) 
list3 = [77] * 8 #creates a list with 8 instances of 77
print(list3) 
list4 = list2 + list3
print(list4) #combines two lists
list5 = list4[1:] #from index 1, just before index 7, 2:4 gives item 2 and 3, can :7 to go all from 0 to before 7 or 1: to go all to end
print(list5)
list6 = [1,2,3,4,5,6,7,8,9,10]
list7 = list6[2::3], #::3 from 1, then one.two.three, every third item, 2::3 from index two, then one.two.three, third item, ::-1 reverses list
print(list7) 
list8 = ["redder", "brown", "blue"]
red, brown, blue = list8 #unpacking
print(red)
list9 = list8 #not a good copy method as it modifies original list too
print(list9)
list9.append("orange")
print(list9)
print(list8)
list10 = list8.copy()#creates a decent copy where changes on it dont affect original one, list(list8) also works, or list8(:) from beginning to end
list10.append("lime")
print(list10)
print(list8)
list11 = [2,4,6,8,10]
list12 = [x*x for x in list11] # squares them numbers
list13 = [i+2 for i in list12] #adds two to each item
print(list11)
print(list12)
print(list13)
list14 =list("apples") #breaks it down
print(list14)
print(list14.count('p')) #counts instances of item
print("*"*30)


#tuples-parentheses, not necessary tho well well, cant be changed after creation, no add subtract or change
tuple1 = "max", 35, 78, "Yasmina" 
print(tuple1)
tuple2 = "kleo", # with one element its not tuple, just str or int, need comma after item
print(type(tuple2))
tuple3 = tuple([1,2,3]) #can convert list to tuple
item = tuple3[-2]
print(item)
for i in tuple3:
    print(i)
if "max" in tuple1:
    print("yep")
else:
    print("nope")
tuple4 = ('a','p','p','l','e','s')
print(tuple4.count('p')) #2
print(tuple4.index('p'))#first instance of item, otherwise gives value error tuple.index(x): x not in tuple
print(len(tuple4))
tuple5 = tuple(range(1,10)) #from 1 to 9
print(tuple5)
tuple6 = tuple("samantha")#also breaks it down 
print(tuple6)
list15 = list(tuple1)#convert tuple to list to modify
print(type(list15))
list15.append("cherry")
tuple7 = tuple(list15)#back to tuple
print(tuple7)
tuple8 = (1,3,5,7,9,11,13,15)
tuple9 = tuple8[1:6:2]#from index 1 to before index 6, every second item with the first being zero then one.two one.two
print(tuple9) 
tuple10 = tuple8[::-1]#reverses tuple
tuple10_1 = tuple8[::2]#from start to end, every second element\, if -2 then reverses then skips from reverse
print(tuple10_1 )
print(tuple10)
tuple11 = tuple8[3::3]#(7, 13)
print(tuple11)
tuple12 = "Cow", "cheese", 45
animal, fear, height = tuple12 #unpacking
print(animal)
i1, i2, *i3, i4 = tuple8 #unpacking with star, i3 gets all middle items as a list
print(i2)
print(i3)
print(i4)
import sys
print(list14); print(tuple4)
print(sys.getsizeof(list14), "bytes") #size in memory
print(sys.getsizeof(tuple4), "bytes") #tuples are smaller in size
import timeit
print(timeit.timeit(stmt="[1,2,3,4,5]", number=1000000)) #time to create list 
print(timeit.timeit(stmt="(1,2,3,4,5)", number=1000000)) #time to create tuple, tuples are faster
print("*"*30)


#dicts-curly braces, key-value pairs separated by colon, no duplicate keys, with keys like indexes in arrays, in quotes if str, no quotes if int, unordered, ergo doest have start or end thus no insert at start, mutable
dict1 = {"name":"kit", "age":798, "vehicle":"bus", 78:"house"}
print(dict1)
dict2 = dict(name="Villa", age=89, persona="first") #no quotes for keys
print(dict2)
item = dict2["persona"]
item2 = dict1[78]
item3 = dict1.get("name") #safer way to get value of key, returns none if key not found instead of error
print(item, item2, item3)
dict2["age"] = 90 #change value of key
dict2["email"] = "sanjay.patel"
print(dict2)
del dict2["persona"] #removes key and value
print(dict2)
dict1.pop("vehicle") #also deletes key with its value
print(dict1)
dict1.popitem() #removes last inserted key-value pair
print(dict1)
dict3 = {"cow":1, "sheep":7, "hen":45, "dog":543}
if "cow" in dict3: #checks if key in dict then prints its value
    print(dict3["cow"])
try: #like a fancy if else, tries to run code in try block, if error runs except block
    print(dict3["goat"])
except:
    print("error")
for i in dict3: #takes i for keys
    print(f"{i} : {dict3[i]}")
for x in dict3.keys(): #keys method, same as above
    print(x)    
for y in dict3.values(): #values method
    print(y)
for x,y in dict3.items(): #items method, x for key, y for value
    print(f"{x} : {y}")
dict4 = dict3 #modifying copy also modify original 
dict4["cat"] = 99
print(dict3)
print(dict4)
dict5 = dict3.copy() #better copy method
dict5["fish"] = 44
print(dict3)
print(dict5)
dict6 = dict(dict3) #also works as copy method without modifying original
dict6["lizard"] = 2
print(dict3)
print(dict6) 
print(dict1)
print(dict2) 
dict2.update(dict1)#,merge n overwrite 1 with 2
print(dict2)
dict7 ={"name":"sanjay", "age":45, "email":"sanjay.patel"}
dict8 ={"name":"mary", "age": 27, "city":"boston"}
dict7.update(dict8)
print(dict7)
dict9 = {x:x*2 for x in range(1,11)} #x is key, x*2 is value, for x in range 1 to justbefore 11
print(dict9)
tuple13 = (78, "georgia", 90) #immutable, and can be used as key
dict10 = {tuple13: 8907}
print(dict10) #{(78, 'georgia', 90): 8907}
print("*"*30)

#sets-curly braces, no duplicate elements, unordered, mutable
set1 = {1,2,3,4,4,5}
print(set1)
set2 = set("yollo")
print(set2) #breaks it down in no particular order
set3 = set() #empty set; cant do set3 = {} as that creates an empty dict
set3.add(7) #adds one item only
set3.add(8)
set3.update(x for x in range(3,6)) #adds multiple items
set3.remove(7) #removes item, raises error if item not found
print(set3)
set3.discard(10) #removes item,no error if item not found
print(set3)
set1.clear() #empties set
item = set3.pop() #removes and returns random item
print(item)
print(set3)
set4 = {"kit", "luna", "kenai", "keeta"}
for i in set4:
    print(i)
if "3" in set4:
    print("looona")
odd = {1,3,5,7,9}
even = {"kit",0,2,"koilie",4,6,8}
prime = {2,3,"mema",5,7, "maxie"}
u = odd.union(even)#combines elements of two sets without duplication
print(u)
i = odd.intersection(prime) #common elements in both sets
print(i)
d = odd.difference(prime)
print(d) #in odd but not in prime
s = odd.symmetric_difference(prime) #all the different elements in both sets
print(s)
prime.update(even)
print(prime) #adds elements of even to prime
set5 = {"kit", "keila", "kenai", "keeta"}
set6 = {"kit", "luna", "gumball", "darwin", "anais"}
#set5.intersection_update(set6) #modifies set5 to keep only items also in set6--kit
print(set5)
set5.difference_update(set6) #removes items found in another set.6, leaves set5 intact--just keeta,keila,kenai
print(set5) #kit removed
set5.symmetric_difference_update(set6) #modifies set5 to keep all differences
print(set5) #keila,kenai,keeta,luna,gumball,darwin,anais
set7 = {1,2,3}
set8 = {1,2,3,4,5,6}
print(set7.issubset(set8)) #true
print(set8.issuperset(set7)) #true 
print(set7.isdisjoint(set8)) #false, as they have items in common
set9 = frozenset([1,2,3,4]) #immutable set, cant add or remove items
#set9.add(5) #error
print(set9)
print(type(set9))#frozenset
print("*"*30)


#strings-immutable, all its methods temporary unless reassigned
string1 = "peo\"le peeeeople"
string2 = """ people \
morepeorple """ #\ ignores new line and continues string
print(string1)
print(string2)
string3 = """we want
to eat"""
print(string3[6])
print(string3[7])
print(string3[8])
print(string3[9])
string4= "we still want to eat"
string5 = string4[14::2]
print(string5) #from index 14 to end
string6 = "palindrome"
string7 = string6[::-1] #reverses string
print(string7)
string8= string7 + " is not a" + string6 
print(string8)
for i in string8: #prints each char in string
    print(i)
if "palindorme" in string8:
    print("no...")
else:
    print("what?")
string9 ="Let's pretend that it's a holiday.ay.ay"
string10="    you know it's   only temporary   "
print(string10.strip())#yea this is also only temporary
print(string10) #original string intact
string11 = string10.strip()
print(string10.lstrip()) #removes leading spaces
print(string10.rstrip()) #removes trailing spaces
print(string9.lower()) #all lowercase
print(string9.upper()) #all lowercase
print(string11.capitalize()) #first letter uppercase, rest lowercase
print(string9.title()) #first letter of each word uppercase
print(string9.count("ay")) #2, counts instances of substring
print(string9.find("holiday")) #index of first letter of substring, -1 if not found, index raises value error
print(string9.startswith("let's"))#false, case sensitive
print(string9.endswith("ay")) #true
print(string9.replace("prekktend", "assume")) #replaces all instances of substring
string12=""" " thats some,sentence right
 there   lol" """
list16 = string12.split() #splits at spaces, returns list
print(list16)#['"', 'thats', 'some', 'sentence', 'right
string13 = '@'.join(list16) #joins list elements into string with '@' in between each element
print(string13) #"thatsomesentenceright
from timeit import default_timer as timer
list17=['a']*800
start = timer()
string14 = "".join(list17)
stop = timer()
print(stop - start)
start = timer()
string15 = ''
for x in list17: #terrible terrible way to concatenate strings
    string15 += x
stop = timer()
print(stop - start) #really really slow
string16 ="apple"
string17 = "we like %s" % string16 #old way of formatting strings for string, d for int, f for float, six digits at end
var1 = 67.890756
string18 = "the variable is %.4f" % var1 #rounds to two decimal places
print(string18)
string19 = "we like {}".format(string16) #new way of formatting strings
print(string19)
string20 = "the variable is {:.3f} and {}".format(var1, string16) #rounds to two decimal places  
print(string20)
print(f"we like {string16} and the variable is {var1 * 2:.2f}") #f string way, python 3.6 and up
print("*"*30)


#collections module
from collections import Counter
string20 = "aaaaabbbbbbccccddddde"
counter1 = Counter(string20)#counts instances of each char in string, stores in dict format with char as key n count as value
print(counter1)
print(counter1.items())#dict_items([('a', 5), ('b', 5), ('c', 4), ('d', 5), ('e', 1)])
print(counter1.keys())#dict_keys(['a', 'b', 'c', 'd', 'e'])
print(counter1.values())#dict_values([5, 5, 4, 5, 1])
print(counter1.most_common(2))#two most common elements within tuple with element and its count within a list
print(counter1.most_common(2)[1])#('a', 5)...in the list of two [('b', 6), ('a', 5)]
print(counter1.most_common(2)[1][0])#'a'...in the tuple ('a', 5)
list18 = ["apple", "banana", "orange", "apple", "banana", "apple"]
counter2 = Counter(list18)
print(counter2)
print(counter2.most_common(1))#[('apple', 3)]
print(list(counter2.elements()))#returns all elements in counter, with each element repeated as per its count

from collections import namedtuple #kinda like classes and objects, creates custom tuple types with named fields, no. of fields must be specified
Setter = namedtuple("Setter", "name age height ") #or point
setter1 = Setter("kit", 45, 55.9)
setter2 = Setter("luna", 12, 23.4)
print(setter1)
print(setter2.age)
print(setter1[0]) #indexing works...kit

from collections import OrderedDict
#like dict but maintains order of insertion, buuuuttt python 3.7+ dicts also maintain insertion order too
dict11 = OrderedDict()#could also just  {}
dict11["d"] = 4
dict11["a"] = 1
dict11["b"] = 2 
dict11["c"] = 3
print(dict11) #prints in order..i guess instead of randomly

from collections import defaultdict#default values for missing keys, takes a callable as argument that provides default value for nonexistent keys, like int for 0, list for empty list, str for empty string, float for 0.0
dict12 = defaultdict(str)#empty dict
dict12["a"] = 1
dict12["b"] = 2
print(dict12['c']) #instead of key err

from collections import deque#list in deque, allows access from both ends
deque1 = deque() 
deque1.append(1) #adds to right end
deque1.append(2)
deque1.appendleft(-9) #adds to left end
print(deque1) #deque([-9, 1, 2])
deque1.pop() #removes from right end
print(deque1) #deque([-9, 1])   
deque1.popleft() #removes from left end
print(deque1) #deque([1])
deque1.clear()
deque1.extend([4,5,6]) #adds multiple elements to right end
print(deque1) #deque([4, 5, 6])
deque1.extendleft([7,8,9]) #adds multiple elements to left end in reverse order coz yea adds to left
print(deque1) #deque([9, 8, 7, 4, 5, 6])...note the reverse order of addition
deque1.rotate(1)
print(deque1) #deque([6, 9, 8, 7, 4, 5])...brings last element to start
deque1.rotate(2)
print(deque1) #deque([4, 5, 6, 9, 8, 7])..takes last two as they are-not-individually-to start
deque1.rotate(-3)   
print(deque1) #deque([9, 8, 7, 4, 5, 6])
deque1.rotate(-2)
print(deque1) #deque([8, 7, 4, 5, 6, 9])
print("*"*30)


#itertools module
from itertools import product
prod1 = [1,2,3]
prod2 = ['x','y','z','i']
result1 = product(prod1, prod2)
#print(list(result1))#all possible cominations in pairs/;[(1, 'x'), (1, 'y'), (2, 'x'), (2, 'y')]
prod3=(4,5)
prod4=('a','b')
result2 = product(prod1, prod2, prod3, prod4) #four iterables
#print(list(result2)) #all possible combinations in quadruples
result3 = product(prod3, prod4, repeat=3) #the repeat be like 1 for pairs, 2 for quadruples, 3 for a tuple with six, etc of the same iterable
#print(list(result3)) 

from itertools import permutations
perm1 = ['a','b','c']
result4 = permutations(perm1) #all possible arrangements of iterable, default is length of iterable
#print(list(result4)) #[('a', 'b', 'c'), ('a', 'c', 'b'), ('b', 'a', 'c'), ('b', 'c', 'a'), ('c', 'a', 'b'), ('c', 'b', 'a')]
result5 = permutations(perm1, 2) #specify length of each arrangement
#print(list(result5)) #[('a', 'b'), ('a', 'c'), ('b', 'a'), ('b', 'c'), ('c', 'a'), ('c', 'b')]

from itertools import combinations, combinations_with_replacement
comb1 = [1,2,3,4]
result6 = combinations(comb1, 3) #all possible combinations of iterable, must specify length 
#print(list(result6)) #[(1, 2), (1, 3), (1, 4), (2, 3), (2, 4), (3, 4)]
comb2 = 'abcd'
result7 = combinations_with_replacement(comb2, 2)#allows combination of same elements, must specify length 
#print(list(result7)) #[('a', 'a'), ('a', 'b'), ('a', 'c'), ('a', 'd'), ('b', 'b'), ('b', 'c'), ('b', 'd'), ('c', 'c'), ('c', 'd'), ('d', 'd')]

from itertools import accumulate
acc1 = [1,2,3,4]
result8 = accumulate(acc1) #running totals of iterable
#print(list(result8)) #[1, 3, 6, 10], 0+1, 1+2,1+2+3, 1+2+3+4
acc2 = ['a','b','c','d']
result9 = accumulate(acc2) 
print(list(result9)) #['a', 'ab', 'abc', 'abcd']
acc3 = [1,2,3,4]
import operator
result10 = accumulate(acc3, func=operator.mul) #running multiplication of iterable
print(list(result10)) #[1, 2, 6, 24], 1
#1*2, 1*2*3, 1*2*3*4
acc4=[1,2,5,3,7,8,2,9,0]
result11=accumulate(acc4, func=max) #step,bystep comparing which is larger then returns larger one
print(list(result11)) #[1, 2, 5, 5, 7, 8, 8, 9, 9]

from itertools import groupby
def smaller_than_3(x):
    return x<3 #function that returns true or false
group1 = [1,4,8,2,9,2,3,1]
result12 = groupby(group1, key=smaller_than_3) #groups elements based on function, must be sorted first, can use lambda instead of defining function, key must be a function that returns true or false
for key, value in result12:
    print(key, list(value)) #True [1],false [4, 8],true [2], False [9], True [2] ,False [3], True [1]
group2 = sorted(group1) #sort first
result13 = groupby(group2, key=lambda x: x<3) #using lambda
for x,y in result13:
    print(x, list(y)) # True [1, 1, 2, 2], False [3, 4, 8, 9]
group3=[{"city":"boston", "temp": 70}, {"city":"new york", "temp":  75}, {"city":"seattle", "temp": 70}, {"city":"LA", "temp":60}, {"city":"miami", "temp": 70}]
result14=groupby(group3, key=lambda x: x["temp"])#sorts in order of temp, creates group for each temp, if they are to be in same group they should be next to each other, or sorted first
#for x,y in result14:
#    print(x, list(y))
group4 = sorted(group3, key=lambda x: x["temp"]) #sort first
result15=groupby(group4, key=lambda x: x["temp"])
#for x,y in result15:  
#    print(x, list(y))

from itertools import count, cycle, repeat
for i in count(10):
   print("wooo" ,i ) #counts up from 10 to infinity, no end
   if i == 15:
       break   
cycle1 = cycle(["on", "off"]) #cycles through iterable infinitely
for i in cycle1:
    print(i)
    if i == "off":
        break
repeat1 = repeat(2, 5) #repeats object specified number of times, if no num specified then infinitely
for i in repeat1:
    print(i) #2 five times
repeat2 = [1,2,3]
result16 = repeat(repeat2,9) #repeats entire iterable imes
for i in result16:
    print(i)
print("*"*30)


#lambda fxn-  lambda argument:expression, anonymous fxn, can take any no. of arguments but only one expression
adder = lambda x: x + 10 #still gotta be called like this
print(adder(5)) #15
multi = lambda x,y:x*y
print(multi(4,5)) #20
full_name = lambda x, y: x.strip().title() + " " + y.strip().title() #strips n title cases first n last name then combines
print(full_name("   saNjay", "patel   ")) #Sanjay Patel
list19 = [(1,2,3), (-15, 3, -9), (4,0, 22), (9,-8, 8.9)]
list20 = sorted(list19)
list21 = sorted(list19, key=lambda x: x[1]) #sorts by second item in each tuple
print(list20)
print(list21)
def sort_by_z(z):#alternate way of sorting
    return z[2]
list22 = sorted(list19, key=sort_by_z) #sorts by third item in each tuple
print(list22)
list23 = sorted(list19, key=lambda x: x[0] + x[1] + x[2]) #sorts by sum of all three items in each tuple
print(list23)
list24 =[1,2,3,4,5]
list25 = list(map(lambda x: x*2, list24))#returns map object, map takes fxn and iterable as arguments, applies fxn to each item in iterable
print(list(list25)) #[2, 4, 6, 8, 10, 12, 14, 16, 18, 20]
list26 = [x*3 for x in list25] #list comprehension way
print(list26)
list27 = list(filter(lambda x: x%4 == 0, list26)) #filter fxn returns true items that satisfy condition, false ones are removed
print(list27) #[12, 24]
list28 = [x for x in list26 if x%5 == 0] 
print(list28)
from functools import reduce
list29=[1,2,3,4,5,6,7,8,9,10]
prod5 = reduce(lambda x,y: x*y, list29)#multiplies through each value, reduce always takes two arguments
print(prod5)
prod6 = reduce(lambda x,y: x+y, list29)
print(prod6)
print("*"*30)


###Errors and exceptions
#improt Counter - SyntaxError
#err1 = 5 + 'respo' - TypeError coz different data types
#import bleach - ModuleNotFoundError
#var2 = a - NameError coz a not defined
#file = open("somefile.txt") - FileNotFoundError
#var3 = [1,2,3,4]; var3.remove(8); print(var3) - ValueError coz its not present in variable
#var4 = [9,9,9,9]; print(var4[9]) - IndexError out of range
#var5 = {'name':'max'}; print(var5['age']) - KeyError
var6 = -5
#if var6 < 0:
#    raise Exception("no!")#can be blank too
#assert (var6 >= 0), 'also no!' - AssertionError, like other errs but you specify conditon
try: #doesnt halt the entire program like other exceptions
    var7 = 5/0
except Exception as e: #if exception raised
    print("there's err: ", e)# e is division by zero
print("proceeding tho")
try:
    var8 = 5/0
    var9 = 'a'/10
except ZeroDivisionError as e:#looks out for zero division, takes first except then breaks
    print(e, "first err")
except TypeError as e:#looks out for typeerrs
    print(e, "second err")
try:
    var10 = 5/0
    var11 = var10 + 9
except ZeroDivisionError as e:
    print(e)
except TypeError as e:
    print(e)
else:#continues when no err found
    print('alright muchachos')
finally:#runs always...like for cleanup
    var10 = 5
    print(var10, "try again")
class TooHighError(Exception):#defining own err
    pass
def check_val(x):
    if x>100:
        raise TooHighError("youre way high")
try:
    check_val(678)
except TooHighError as e:
    print(e)#youre way high
class lowValueError(Exception):
    def __init__(self, x, y):
        self.message = x
        self.value= y
def chek_val2(y):
    if y < 20:
       raise lowValueError("too tiny brav", y) 
try:
    chek_val2(3)
except TooHighError as e:
    print(e)
except lowValueError as e:
    print(e.message, e.value) # gives a way to access the value passed
print("*"*30)


#logging
import logging #so max of five,,i think, custom order of debug, info, warning, error, critical, setting level from debug allows all to be displayed
#logging.basicConfig(level=logging.DEBUG, format='%(asctime)s - %(name)s - %(levelname)s - %(message)s || 🙂', datefmt='%d/%m/%Y %H:%M:%S')
#import loggerhelp #loggerhelp comes with its own info's
##these guys r root
#logging.debug("debug message")
#logging.info("basic info") #debug n info not printed by default
#logging.warning("warning message")
#logging.error("err message")
#logging.critical("critical message")
import logging.config
logging.config.fileConfig('/-VEES/thorn/loghelp2.ini')#from ur own logging file
logger1 = logging.getLogger('__kit__')#see now unlike root it has ur name and format, if higher level demanded nothing gets printed....WITHOUT A NAME ITS ROOT, WITH __name__ its main and with kit is kit, he used name in cofig file tho..example-logger
logger1.error("errr")
import traceback#for unknown errs
try:
    list30 = [1,2,3,4]
    var12 = list30[3]
    var13 = 'ee' + list30[2] 
except IndexError as e:
    logger1.error(e, exc_info = True) #logging uses root user but has the same format as defined
except:
    logger1.error(f"err be {traceback.format_exc()}")
finally:
    print("it okay.😅")
from logging.handlers import RotatingFileHandler
#myhandler = RotatingFileHandler('rotate.log',maxBytes=5,backupCount=5)#1 has 9998 and 5 has 9994
#logger1.addHandler(myhandler)
#for i in range(10000):
   # logger1.info(i)
    #if i == 10:
    #    break#now 1 has 9 and 5 has 5
from logging.handlers import TimedRotatingFileHandler
#myhandler2 = TimedRotatingFileHandler('timed.log',when='s',interval=10, backupCount=5)#when is either s,m,h,d,midnight,w0 monday,w1 tuesday, every 5 secs a new file made
#logger1.addHandler(myhandler2)
import time
#for i in range(30):
   # logger1.info(i)#prints after every 2 secs, hence file created after 5 
   # time.sleep(2)
print("*"*30)


#JSON - like a dict basically
import json
person1 = {"name":"Gumball", "age" :78, "color":"grey", "alive":True}#boolean capitalized T in py, small in json
person2 = json.dumps(person1, indent=4, sort_keys=True)
print(person2)#json file
with open('person2.json', 'w') as x:
    json.dump(person1, x, indent=4, sort_keys=True) #separators=(';', ' = ');  c:/-VEES/thorn/second.json
person3 = json.loads(person2)#loads from a stringified json, like person2
print(person3)
with open('/-VEES/thorn/newlib/second.json', 'r') as file:
    person4 = json.load(file)
    print(person4)
class User:
    def __init__(self, name, age:int):
        self.firstname = name
        self.currentage = age
        print(self.currentage, self.firstname)
user1 = User("Gil", 89)
def myencoder(x):
    if isinstance(x, User):#if x is instance of class
        return {"name": x.firstname, "age":x.currentage,x.__class__.__name__:True}#turns class into a dict with the last one being the class name
    else:
        raise TypeError("non-serializable still☹️")
    
user1_1 = json.dumps(user1, default=myencoder)#conversion
print(user1_1)
user2 = 456
user2_2 = json.dumps(user2)#int natively supported, like dict,list,tule,str,int,bools,nulls, others like classes require default fxns
print(user2_2)
#user3 = {"kit", "leana", "yemaika", 90}
#user3_3 = json.dumps(user3, default=myencoder)#sets raise type.err
#print(user3_3)
def myOtherEncoder(o):
    if isinstance(o, set):
        list31 = list(o)#make into list
        dict13 = {}
        for index, item in enumerate(list31, start=1):
            dict13[index] = item
        return dict13
    else:
        raise TypeError("something went wrong")
user3 = {"kit", "leana", "yemaika", 90}
user3_3 = json.dumps(user3, default=myOtherEncoder)
print(user3_3)
from json import JSONEncoder
class myuserEncoder(JSONEncoder):
    def default(self, o):
        if isinstance(o, User):
            return{"name": o.firstname, "age": o.currentage, o.__class__.__name__:True}
        else:
            return JSONEncoder.default(self, o)
user4 = User("jimbo", 90)
user4_4 = json.dumps(user4, cls = myuserEncoder)#another conversion way
print(user4_4)
user5 = User("Timmy", 12)
user5_5 = myuserEncoder().encode(user5)
print(user5_5)
user6 = json.loads(user5_5)
print(user6)#normal dict here
def myUserDecoder(mydict):
    if User.__name__ in mydict:
        return User(name = mydict['name'], age = mydict['age'])
    else:
        print("nooot")
    return mydict
user7 = json.loads(user5_5, object_hook=myUserDecoder)#nowaclass
print(user7.firstname)
#user8 = [1,2,3,4,5]
#user8_8 = json.dumps(user8)
#print(type(user8_8))
#user9 = json.loads(user8_8, object_hook=myUserDecoder)#object_hook for those decoded into dicts, not lists,ints,str,bools, null
#print(type(user9))
#import os
#import time
#time.sleep(0.5)
#os.remove('/-VEES/person2.json')
print("*"*30)


#random numbers
import random
rand1 = random.random()#random float btwn 0-1
print(rand1)
rand2 = random.uniform(1,10)#btwn 1 n 10
print(rand2)
rand3 = random.randint(1,10)#includes 10
print(rand3)
rand4 = random.randrange(1,10)#doesnt include 10
print(rand4)
rand5 = random.normalvariate(0,1)#idk statistics...-3 n 3 or somewhere thereabout
list32 = list("wewaringtoday")
rand6 = random.choice(list32)
print(rand6)
rand7 = random.sample(list32, 2)#random 2 different items
print(rand7)
rand8 = random.choices(list32, k=5)#can pick same item 
print(rand8)
random.shuffle(list32)
print(list32)
random.seed(1)
rand9 = random.randint(1,10)
rand10 = random.randint(1,10)
random.seed(1)#same random numbers as up
rand11 = random.randint(1,10)
rand12 = random.randint(1,10)
random.seed(2)
rand13 = random.randint(1,10)
rand14 = random.randint(1,10)
print(rand9, rand10, rand11, rand12, rand13, rand14)
import secrets#for passwords n such
rand15 = secrets.randbelow(10)#random int btwn 0 n 10 not inclusive of 10
print(rand15)
rand16 = secrets.randbits(4)#4 binary digits, highest is 1111, which is 15, so upto 15 including 15, 2 bits highest is 11, i.e 3
print(rand16)
list31 = list("partytime")
rand17 = secrets.choice(list31)
print(rand17)#random non.reproducible choice
import numpy as np
rand18 = np.random.rand(3)#3 random floats 1D array
print(rand18)
rand19 = np.random.rand(3,2)#2D array with 3 elements; 3 rows n 2 cols
print(rand19)
rand20 = np.random.randint(0,10, 3)#10 excluded, 1d array with ints
print(rand20)
rand21 = np.random.randint(0,10,(3,4))#3r4c
print(rand21)
rand22 = np.array([[1,2,3], [4,5,6],['a','b','c']])
print(rand22)
np.random.shuffle(rand22)
print(rand22)#doesnt really shuffle the elements within
np.random.seed(1)
print(np.random.randint(0,10,3))
np.random.seed(1)
print(np.random.randint(0,10,3))
print("*"*30)


#decorators #allows addition of new functionality to an existing fxn without modifying the first; can count or time, can add debug info, can add basic info, check requirements of args
import functools
def mydecorator1(func):
    def wrapper():
        print("🛞")
        func()
        print("🥂")
    return wrapper
@mydecorator1
def namer():
    print("Seilani")
#namer = mydecorator1(namer) replaced with @
namer()
def mydec2(x):
    @functools.wraps(x)
    def wrap(*args, **kwargs):#if fxn got args then the function call also has to have args
        print("miu")
        result = x(*args, **kwargs)
        print("mew")
        return result
    return wrap
@mydec2
def adder1(x):
    return x+5
value = adder1(20)
print(value)
print(adder1.__name__)#with functools its adder1 fxn
print(namer.__name__)#without functools its wrapper
def dec3(repeater):
    def dec3_repeat(x):
        @functools.wraps(x)
        def mywrapper(*args, **kwargs):
            for _ in range(repeater):
                result = x(*args, *kwargs)
            return result
        return mywrapper
    return dec3_repeat
@dec3(repeater = 5)#decorators with args -- two inner fxns, the wrapper n dec3_repeat
def greet(x):
    print(f"oi {x}")
greet("Kit")#prints thrice, decorator instead of adding data it executes it repeatedly
def dec4_basic(y):
    @functools.wraps(y)
    def mywrapper(*args, **kwargs):
        print("🦒: start")
        returned = y(*args, **kwargs)
        print("🌑:end")
        return returned
    return mywrapper
def dec5_debug(z):
    @functools.wraps(z)
    def mywrapper(*args,**kwargs):
        myarg = [repr(x) for x in args]
        mykwarg = [repr(x) for x in kwargs.items()]
        allargs = ", ".join(myarg + mykwarg)
        print(f"Calin' {z.__name__}::{allargs}")
        returned = z(*args, **kwargs)
        print(f"finalized and {z.__name__!r} returned {returned!r}")
        return returned 
    return mywrapper
@dec4_basic
@dec5_debug
def greet2(y):
    salutes = f"sup {y}"
    print(salutes)
    return salutes 
greet2("pooh")#calls the first until its time to retun the fxn then starts the sec, then finishes the second then finishes the first; debug within basic
class Dec6:
    def __init__(self, z):
        self.x = z
        self.counter = 0
    def __call__(self, *args, **kwargs):
        print("hi there🙂")
        self.counter += 1
        print(f"called {self.counter} times")
        return self.x(*args, **kwargs)
@Dec6#class decorator
def greet3(): 
    print('ola')
greet3()
greet3()
print('*'*30)


#generators
def Gen1():
    yield 4 #like return, can be multiple
    yield 9
    yield 6
gen1_1 = Gen1()
#print(list(gen1_1))...exhausts generator lol so it wouldnt yield anymore, raises a stopiteration
genval1 = next(gen1_1)#next fxn gives values one at a time
print(genval1)
genval2 = next(gen1_1)
print(genval2)
gen1_2 = Gen1()
print(sum(gen1_2))#sums up, exhausts it too gotta create new object each time
gen1_3 = Gen1()
print(sorted(gen1_3))#returns sorted list [4, 6, 9]
def mine(k = str):
    print(k)
    return 56
printer = mine("we want to eat")#prints it, returns 56 assigned to printer
print(printer)#just 56
def Gen2(x):
    print("start")
    while x > 0:
        yield x
        x -= 1
counter3 = Gen2(5)#nothing happening yet till next called
genval3 = next(counter3)#start and yields 5
genval4 = next(counter3)#4
print(genval4)
print(next(counter3))#3
print(next(counter3))#2
import sys
def sequencer(x): 
    nums = []
    num = 0
    while num <= x:
        nums.append(num)
        num += 1
    return nums #creating list with no. from 0 to x, takes a lot of memory if x is large
print(sequencer(10))#[0, 1, 2, 3,
def Gen3(x):
    num = 0
    while num < x:
        yield num
        num += 1
gen3_1 = Gen3(10)
print(list(gen3_1))#[0, 1, 2, 3,,,,same list
print(sys.getsizeof(sequencer(1000000)))#takes 8448728 bytes
print(sys.getsizeof(Gen3(1000000)))#just 192 bytes
def nacci(x):
    a, b = 0, 1
    while a < x:# for _ in range(x) executes x times, 30 times lol
        yield a #returns 0 then a becomes 1, b becomes 2, next round a becomes 2, b 3, a 3, b 5
        a, b = b, a + b
fibo = nacci(30)
for i in fibo:
    print(i)
gen_4 = (x*3 for x in range(10) if x*3 % 2 != 0)#generator expression, like list comprehension but with () instead of []; also smaller memory than normal list comprehension
print(list(gen_4))
for i in gen_4:
    print(i)
print("*"*30)


#threading and multiprocessing# process like running one browser-man instance of a program,separate meory space and uses more memory and inter-process communication not easy , thread within process, all share the same memory, not interruptable, less memory; global interpreter lock- only one thread can execute at a time even on multi core processors, so multithreading not true parallelism, multiprocessing is true parallelism ; refer to zthird.py


#Functional arguments
def print_name(x):#x is parameter
    print(x)
print_name("Alex")#arguments
def foo(x,y,z=990,d=-90):#default value can be reassigned later, must be at the end 
    print(x,y,z,d,u)
foo(1,2,3)#positional args
foo(x=1, z=3, y=8)#keyword args, order/position doesnt matter
foo(1,z=9, y=8)#cant use positional after keyword tho, and cant reassign it
foo(8,4)
def rumi(a,b, *myarg, **mykwarg):
    print(a,b)
    for i in myarg:#as many positional args as posibble, stored in tuple, wont raise err if absent
        print(i)
    for key in mykwarg:#as many possible keyword args, stored in dict
        print(key, mykwarg[key])
rumi(7,9, 89, 76, 45, six=6, seven=7)
def mira(a,b,*args,c,d):#or just *
    print(a,b,c,d)#c and d must be keyword args
    for i in args:
        print(i)
#mira(1,2,3,4) dont work
mira(1,2,c=3,d=4)
mira(20,40,60,c=80,d=90)
def zoey(a,b,c):
    print(a,b,c)
list33 = [0,1,2]
zoey(*list33)#unpacks respectively, works with tuple too, lenght of list must be same as lenght of parameters, dicts keys must be the same name as the paramters, unpacked with two stars
dict13 = {'a':1, 'b':3, 'c':0}
zoey(**dict13)
var14 = 0
def globular():
    global var14
    var15 = var14#still 0
    var14 = 56
    print("var15 inside fxn:", var15)
globular()
print(var14)#56
var16 = 78
var17 = 99
def modifyier():
    var16 = 67#local var only lives in fxn, cannot modify outer var
    global var17
    var17 = 20
modifyier()
print(var16)#still 78
print(var17)#20
def appender(mylist):
    #mylist = [2,3,4]#this now is what it works with, my list34 will still remain 1234 n not be affected
    mylist.append(-6898)
    mylist[0] = 900#also changes item
    mylist+=["aila", "lia"]#gets added
    mylist = mylist + ['*', '&', '%']#doesnt get added
list34 = [1,2,3,4]
appender(list34)#actually modifies the original list ..coz its mutable, if it were immutable, like an int or str it goes straight back to the global n local var issues
print(list34)
print("*"*30)


#Asterisk operator
var18 = 5*7#multiplication
print(var18)
var19 = 5**3#5 to power 3
print(var19)
list35 = [9] * 10 #list with 10 elements each of em 9
tuple14 = (2,3,"poi","uipo") * 3#tuple with these elements 3 times
print(tuple14)
def tewnty(a,b,c,*,y):#three positional n 1 keyword
    print(a,b,c,y)
#tewnty(4,5,6,7,8,y=9)
#argument unpacking too
tuple15 = (2,3,4,9)
dict14 = {'a':4,'b':9,'c':7,'y':33}
#tewnty(*tuple15)unpcking like this wont really work with this way
tewnty(**dict14)#works yay
list36 = range(10)#from 0 to 9
*x,y = list36
print(x)#from 0 to 8
print(y)#9
*x,y,z = tuple15
print(x)#2,3..as a list; cant unpack a dict
print(y)#4
print(z)#9
x,*y,z = list36#now y gets all the extra detail
print(x,y,z)
tuple16=(1,2,3)
set10 = {4,5,6}
list37 = [*tuple16, *set10]#merges to list
print(list37)
tuple16 = (*set10, *tuple16)#merges to tuple
print(tuple16)
dict15 = {**dict14, **dict1}#dict unpackin
print(dict15)
dict16 = {'a':1,'b':2,'c':3}
dict17 = {'d':4, 'e':5, 'a':-199}
dict18 = {**dict16,**dict17}#a becomes -199
print(dict18)
print("*"*30)


#Shallow and Deep Copying
var20 = 778
var21 = var20#not quite true copy, more like same reference, can always reassign var21 to another value coz its immutable
var21= 998
print(var20, var21)
list38 = [4,3,2,1]
list39 = list38
list39[0] = -100#changes both original and copy
print(list38)
print(list39)
import copy
list40 = [9,8,7,6]
list41 = copy.copy(list40)#this y we imports, also a shallow copy and works for dicts, tuples etc
list41[0] = -9999#doesnt affect original one 
list42 = list41.copy()
list43 = list(list42)#also
list44 = list43[:]
print(list40)
print(list41)
print(list42)
list45 = [[1,2,3], [4,5,6], [7,8,9]]
list46 = list45.copy()
#list46[0][1]= -100 #changes the 2
list47 = copy.deepcopy(list45)#unaffected
list47[1][1] = -900
print(list45)
#print(list46)
print(list47)
class Rena:
    def __init__(self, x, y):
        self.name = x
        self.age = y
class Couch:
    def __init__(self, x,y):
        self.boss = x
        self.worker = y
girl1 = Rena('Alex', 56)
girl2 = girl1
girl2.age = 28#affects both
print(girl2.age)
print(girl1.age)
girl3 = Rena("Kit", 566)
girl4 = copy.copy(girl3)#shallow copy
girl4.age = 90
print(girl3.age)
print(girl4.age)
girl5 = Rena("Joe", 89)
girl6 = Rena ("Lia", 12)
work1 = Couch(girl5, girl6)
work2 = copy.copy(work1)
work2.boss.age = 90#shallow, age is 2nd level
print(work2.boss.age)
print(work1.boss.age)
work3 = copy.deepcopy(work1)
work3.worker.age = 27
print(work1.worker.age)#12
print(work3.worker.age)#27


#Context manangers-for allocation n releasing resources
with open('note.txt', 'w') as file:
    file.write("NEw file made here")
#otherwise without context manager
file = open('text.txt', 'w')
try:
    file.write("actual long code")
finally:
    file.close()
#from threading import Lock
#lock = Lock()
#lock.acquire, lock.release or with lock:
class Managed:
    def __init__(self, name):
        print("init")
        self.filename = name
    def __enter__(self):#called after object created
        print("allocates resources, like entry point for any context manager")
        self.file = open("self.filename", "w")
        return self.file
    def __exit__(self, exc_type, exc_value,exc_traceback):
        if self.file:
            self.file.close()
        if exc_type is not None:
            print("exception handling")
        print("exception:", exc_type,exc_value)#prints my rrs
        print("closing...")
        return True#to avoid err to crash program
with Managed('manager.txt') as file:
    print("somthing goin on")
    file.write("writing into file.")
    file.playing()
print("no err found, if found, file still closed..but this line not quite reached..but with return true it iss")
from contextlib import contextmanager
@contextmanager
def open_file_generator(x):
    myfile = open('x','w')
    try:
        yield myfile#allocates resource...temporarily leaves fxn
    finally:
        myfile.close#exits
with open_file_generator("newfile") as filemane:
    filemane.write("mygaad")
print("*"*30)