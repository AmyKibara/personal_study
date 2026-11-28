from multiprocessing import Process
import os
import time
def squarer():
    for i in range(100):
        i * i
        time.sleep(0.1)
if __name__ == '__main__':
    processes = []
    num_processes = os.cpu_count()#no. of cores in system   
    print(num_processes)#8 lol
    for i in range(num_processes):
        p = Process(target = squarer)
        processes.append(p)
    for x in processes:
        x.start()#starts process
    for p in processes:
        p.join()#waits for process to finish
    print('all processes done')

