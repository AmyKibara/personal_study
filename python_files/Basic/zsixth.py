from threading import Thread, Lock, current_thread
from queue import Queue
import time
def myworker(x, lock):
    while True:
        value = x.get()#gets first value of queue
        with lock:
            print(f"we be in {current_thread().name} that has {value}")
        x.task_done()
if __name__ == "__main__":
    x = Queue()
    lock = Lock()
    num_threads = 8
    for i in range(num_threads):
        thread1 = Thread(target=myworker, args = (x,lock))
        thread1.daemon = True #dies when the main thread dies, good with them infinite loops maybe?
        thread1.start()
    for i in range(1,21):
        x.put(i)
    x.join()
    print("compleshen")

# q = Queue()#queue object
#     q.put(1)
#     q.put(3)
#     q.put(5)
#     first = q.get()
#     print(first)#1, queue left with 3 n 5 only now
#     second = q.get() + q.get()
#     print(second) #8
#     print(q.empty())#True
#     q.join()#blocks main thread till all of them queue elements r processes
#     q.task_done()#done with that