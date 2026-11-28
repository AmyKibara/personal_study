from PyQt6.QtWidgets import QApplication, QWidget, QPushButton, QLabel
from PyQt6.QtCore import Qt
import sys


def input_display(question):
    digits = ["0","1","2","3","4","5","6","7","8","9",".","ln","e"]
    operators = ["+", "-", "x", "/", "(", ")","="]
    current_text = input_area.text()
    val = current_text + question
    input_area.setText(val)
    first = []
    val1 = []
    val2 = []
    for i in val:
        first.append(i)
    for index, i in enumerate(first):
        if i in operators:
            val1 = first[0:index]
            val2 = first[(index+1):]
            if i is "=":
                if i == "+":
                    val3 = val1 + val2
            else:
                continue
    input_area.setAlignment(Qt.AlignmentFlag.AlignLeft | Qt.AlignmentFlag.AlignTop)
    input_area.setContentsMargins(10,10,0,0)

def output_display(answer):
    current_text = input_area.text()
    new_text = current_text + answer
    output_area.setAlignment(Qt.AlignmentFlag.AlignRight | Qt.AlignmentFlag.AlignBottom)
    output_area.setContentsMargins(0,0,10,10)
def button(value, x, y, width, height, bg_color, color):
    btn  = QPushButton(value, window)
    btn.setStyleSheet(f"background-color:{bg_color}; color:{color}; font-size:24px; font-family:'Comic Sans MS'")
    btn.move(x,y)
    btn.resize(width, height)
    return btn
def mathlations(value):
    digits = ["0","1","2","3","4","5","6","7","8","9",".","ln","e"]
    operators = ["+", "-", "x", "/", "(", ")","="]
    if value in digits:
        input_display(value)
    elif value in operators:
        input_display(value)

app = QApplication(sys.argv)
window = QWidget()
window.setWindowTitle("Mathlator")
window.setMinimumSize(400, 600)
window.setStyleSheet("background-color:'lightgray'")
button_area = QWidget(window)
button_area.setStyleSheet("background-color:'teal'")
button_area.setMinimumSize(260, 450)
button_area.move(0,150)
op_area = QWidget(window)
op_area.setStyleSheet("background-color:'#FFE135'")
op_area.setMinimumSize(140, 450)
op_area.move(260,150)

button_list = [["9", "8", "7"], ["4", "5", "6"], ["1", "2", "3"], ["0", "ln", "e"]]
padding = 5
x_start = 5
y_start = 156
x = 80
y = 105
bg_color = "pink"
color = "black"
number_buttons= []
for i in range(4):
    for j in range(3):
        btn_val = button_list[i][j]#0, 0; 0, 150, 50, 50
        btns = button(btn_val, x_start, y_start, x, y, bg_color, color)
        btns.clicked.connect(lambda checked, val = btn_val:mathlations(val))
        number_buttons.append(btns)
        x_start = x_start + x + padding #55
        
        
    x_start = 5
    y_start = y_start + y + padding


clear_btn_list = ["DEL", "C"]
op_pad = 5
op_x_start = 260
op_y_start = 153
x = 67
y = 85
for i in clear_btn_list:
    btn_val = i
    btns = button(i, op_x_start, op_y_start, x, y, "gray", "white")
    print(op_x_start)
    op_x_start = op_x_start + x + op_pad


op_btn_list = [["(", ")"], ["x", "/"], ["+", "-"] , [".", "="]]
op_x_start = 260
op_y_start = op_y_start + y + op_pad
for i in range(4):
    for j in range(2):
        btn_val = op_btn_list[i][j]#0, 0; 0, 150, 50, 50
        btns = button(btn_val, op_x_start, op_y_start, x, y, "gray", "white")
        btns.clicked.connect(lambda checked, val = btn_val:mathlations(val))
        op_x_start = op_x_start + x + op_pad
    op_x_start = 260
    op_y_start = op_y_start + y + op_pad


input_area = QLabel(window)#without layouts, when making the label a parent (window) must be passed lest it fails to show
input_area.setMinimumSize(400, 100)
input_area.move(0,0)
output_area = QLabel(window)
output_area.setMinimumSize(400, 50)
output_area.move(0, 100)
input_area.setStyleSheet("font-size:20px; font-family:'Cambria Math'; color:'white'; background-color:'#1E1E1E'")
output_area.setStyleSheet("font-size:20px; font-family:'Cambria Math'; color:'white'; background-color:'#1E1E2E'")

window.show()
sys.exit(app.exec())
