from multiprocessing import Process, Queue
import time
def square(mylist, que):
    for i in mylist:
        que.put(i*i)
def negative(mylist, que):
    for i in mylist:
        que.put(-1 * i) 
if __name__ == "__main__":
    queue1 = Queue()
    numbers = range(1,6)
    process1 = Process(target = square, args =(numbers, queue1))
    process2 = Process(target = negative, args =(numbers, queue1))
    process1.start()
    process2.start()
    process1.join()
    process2.join()
    while not queue1.empty():
        print(queue1.get())