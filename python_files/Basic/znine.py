from multiprocessing import Pool
def cuber(num):
    return num*num*num
if __name__ == "__main__":
    numbers = range(10)#0 to 9
    mypool = Pool()
    result = mypool.map(cuber, numbers)#splits this data to multiple processors
    #result2 = mypool.apply(cuber, numbers[0])..im not sure where he was going with this
    mypool.close()#when done, called before join
    mypool.join()
    print(result)#list