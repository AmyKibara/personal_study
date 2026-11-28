from threading import Thread
import os
import time
def squarer():
    for i in range(100):
        i * i
        time.sleep(0.1)
if __name__ == '__main__':
    threads = []
    num_threads = os.cpu_count()#no. of cores in system   
    print(num_threads)#8 lol
    for _ in range(num_threads):
        t = Thread(target = squarer)
        threads.append(t)
    for x in threads:
        x.start()#starts thread
    for t in threads:#its in task manager as thread yea
        t.join()#waits for thread to finish
    print('all threads done')