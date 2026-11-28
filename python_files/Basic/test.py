digits = ["0","1","2","3","4","5","6","7","8","9",".","ln","e"]
operators = ["+", "-", "*", "/", "(", ")","="]
entire = []

one_val = 0
while one_val != "=":
    one_val = input("yo:")
    entire.append(one_val)
entire.pop()

for index, i in enumerate(entire):
    if i in operators:
        val1 = entire[:index]
        val2 = entire[index+1:]
        val1 = ''.join(val1)
        val1 = float(val1)
        val2 = ''.join(val2)
        val2 = float(val2)
        if i == "+":
            val3 = val1 + val2
        if i == "-":
            val3 = val1 - val2
        if i == "/":
            val3 = val1/val2
        if i == "*":
            val3 = val1*val2
        print(val3)