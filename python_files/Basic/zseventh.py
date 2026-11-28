from multiprocessing import Process, Value, Array, Lock
#don't share memory space, hence they don't have access to the same global data, can share with memory objects
import os
import time
def addhundred(x, lock):
    for i in range(100):
        time.sleep(0.01)
        lock.acquire()
        x.value += 1
        lock.release()#avoids modification by multiple processes, one at a time, then releases it for next process...meh its faster i think
def arradder(x,lock):
    for i in range(100):
        time.sleep(0.01)
        for y in range(len(x)):#cant really just use it as a normal arry coz, for i in x....wont work..idk y it just wont in this case
            with lock:
                x[y] += 1
if __name__ == "__main__":
    locker = Lock()
    sharedvar = Value('i', 0)# i for int
    print("starting: ", sharedvar.value)
    process1 = Process(target = addhundred, args = (sharedvar,locker))#target value is fxn to execute and args are always tuples
    process2 = Process(target = addhundred, args= (sharedvar,locker))
    process1.start()
    process2.start()
    process1.join()
    process2.join()
    print("finally: ", sharedvar.value)#hmm mightnt always be 200, coz race condition,,,loses some operations dadada; use lock
    sharedarr = Array('d', [4.5, 8.9, 2.1])#d for double
    print("start arr: ", sharedarr[:])#colon for all indices, some.n bout slicing
    process3 = Process(target = arradder,args=(sharedarr, locker))
    process4 = Process(target = arradder,args=(sharedarr, locker))
    process3.start()
    process4.start()
    process3.join()
    process4.join()
    print("end arr: ", sharedarr[:])#colon for all indices, some.n bout slicing

