from threading import Thread, Lock

import time
#same memory space, hence they all have access to the same global data
globalvar = 0
def increaser(locker):
    global globalvar #making it global
    locker.acquire()#locked the state and allows modification of variable, instead of acquire and release can have with lock: ...doesnt need release
    localvar = globalvar #creating copy
    localvar += 1
   
    time.sleep(0.1)
    globalvar = localvar
    locker.release()#acquire n release the lock
if __name__ == "__main__":
    lock = Lock()
    print("first value: ", globalvar)
    thread1 = Thread(target=increaser, args = (lock,))#args are alsways tuples, thus the '
    thread2 = Thread(target=increaser, args = (lock,))
    thread1.start()
    thread2.start()
    thread1.join()
    thread2.join()
    print("final value: ", globalvar)
    print("complete.d")
#two threads trynna access same variable...we get race condition err, the time-sleep pauses thread 1 and starts thread2 and globalvar still 0, then 2 pauses, then 1 proceeds, resulting to 1 and then completes, same for thread2, final value 1, lol moving the globalvar = localvar before the time.sleep makes it 2, but yeah there's other methods yea