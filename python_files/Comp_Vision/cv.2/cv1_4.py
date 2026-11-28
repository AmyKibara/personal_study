import sys
from PyQt6.QtWidgets import QApplication, QWidget, QLabel, QPushButton, QVBoxLayout
from PyQt6.QtCore import Qt
from PyQt6.QtGui import QFont
from PyQt6.QtWidgets import QApplication, QWidget ,QLabel, QVBoxLayout,QHBoxLayout,QPushButton,QRadioButton,QToolButton, QCheckBox
from PyQt6.QtWidgets import*
from PyQt6.QtCore import Qt
from PyQt6.QtGui import QFontDatabase,QIcon
import sys
app = QApplication(sys.argv)
window = QWidget()           # Create the main widget
window.setWindowTitle("Open eed YYoo") #set the title of the widget
window.setGeometry(200, 200, 400, 300)  # x, y, width, height
main_title=QLabel("Wazup peeps")
main_title.setAlignment(Qt.AlignmentFlag.AlignCenter)
main_title.setStyleSheet("color:'pink'; background-color:rgb(77, 165, 255); border-radius:12px; font-size:20px")
title2=QLabel("<font color='red'>My btns</font >")
title3=QLabel("<font color='orange'>My txts</font >")
btn1=QPushButton("Click click")
btn1.setStyleSheet("color:'black'; background-color:rgb(77, 165, 255)")
btn2 = QToolButton()
btn2.setText("Toolers")
btn2.setStyleSheet("color:'black'; background-color:rgb(255, 165, 255)")
btn3 = QRadioButton("1.pick me!")
btn4 = QCheckBox("2.no pick me!")
btn5 = QCommandLinkButton("I will be pickdd", "itsy text bit")
btn5.setStyleSheet("color:'black'; background-color:rgb(155, 221, 20)")
line = QLineEdit()
multi_line = QTextEdit()
multi_line.setFixedHeight(150)
multi_line.setPlaceholderText("TALK talk a lot...")
multi_line.setStyleSheet("border:2px solid goldenrod; border-radius:12px; ")
line.setPlaceholderText("heylo...")
line.setStyleSheet("border:2px solid red; border-radius:5px;")
line.setFixedHeight(50)
foot_text = QLabel("Bye!")
foot_text.setAlignment(Qt.AlignmentFlag.AlignCenter | Qt.AlignmentFlag.AlignBottom)
foot_text.setStyleSheet("font-style:italic; margin-bottom:10px; color:'orange'")
main_layout = QVBoxLayout()
window.setLayout(main_layout)
main_layout.addWidget(main_title)
main_layout.addWidget(title2)
main_layout.addWidget(title3)
main_layout.addWidget(btn1)
main_layout.addWidget(btn2)
main_layout.addWidget(btn3)
main_layout.addWidget(btn4)
main_layout.addWidget(btn5)
main_layout.addWidget(line)
main_layout.addWidget(multi_line)
main_layout.addWidget(foot_text)
#main_layout.setSpacing(30)
#main_layout.setContentsMargins(30,15,10,5) #set margins (left,top,right,bottom)
window.show()
sys.exit(app.exec())


""" 
myapp = QApplication([])
mywindow = QWidget()
mywindow.setWindowTitle("IT actually openneedd!")
mywindow.resize(400, 300)
mywindow.show()
sys.exit(myapp.exec()) """

""" myapp = QApplication(sys.argv)
mywindow = QWidget()
mywindow.setWindowTitle("YEp eeeeppp yep")
mywindow.resize(400, 300)
mylabel = QLabel("Yo peep")
def click_btn():
    mylabel.setText("You clicked the button!")
btn1 = QPushButton("Pressss")
btn1.clicked.connect(click_btn)
layout = QVBoxLayout()
layout.addWidget(mylabel)
layout.addWidget(btn1)
mywindow.setLayout(layout)
mywindow.show()
sys.exit(myapp.exec()) """

""" myapp = QApplication([])
mywindow = QWidget()
mywindow.setWindowTitle("Not Final one l o l")
mylabel = QLabel("Peeepol", mywindow)
mylabel.move(150, 100)
btn1 = QPushButton("BUttooooNNN", mywindow)
btn1.move(150, 150)
mywindow.show()
myapp.exec() """

""" count = 0
app = QApplication([])
window = QWidget()
window.setWindowTitle("Button Click Counter")
window.resize(300, 200)
mylabel = QLabel("Button not clicked yet", window)
btn1 = QPushButton("Click Me", window)
def counter():
    global count
    count += 1
    mylabel.setText(f"Button clicked {count} times")
main_layout = QVBoxLayout()
center_layout = QVBoxLayout()
center_layout.addStretch()
center_layout.addWidget(btn1, alignment=Qt.AlignmentFlag.AlignCenter)
center_layout.addWidget(mylabel, alignment=Qt.AlignmentFlag.AlignCenter)
center_layout.addStretch()
main_layout.addLayout(center_layout)
main_layout.addStretch()
window.setLayout(main_layout)
btn1.clicked.connect(counter)
window.show()
sys.exit(app.exec()) """

""" class app1(QWidget):
    def __init__(self):
        super().__init__()
        self.setStyleSheet("color:red;")
        self.setWindowTitle("Tutorial 1")
        self.resize(500,500)
        self.label = QLabel("Sup all we wanna to do is run run so far so so far pretty farrrr far waaayyy oh so so so very much so much faaarrrr far away!")
        self.label.setWordWrap(True)
        self.label.setStyleSheet("color:yellow; font-size:30px; background-color:'blue'; font-family:'Bradley Hand ITC'")#changes entire text
        
        #self.label.setFont(QFont("Comic Sans MS", 9))#font type and size using QFont import
        self.btn = QPushButton("Click me")
        self.btn.clicked.connect(self.change_text)
        self.btn.setStyleSheet("color:orange; font-size:60px; background-color:'lime'; font-family:''")
        layout = QVBoxLayout()
        layout.addWidget(self.label)
        layout.addWidget(self.btn)
        self.setLayout(layout)
    def change_text(self):
            self.label.setText("Coolest font evrrrr <font color='lightgrey'>yo</font>")#color change of one tiny specific part of text text
            print("hi")              
app = QApplication(sys.argv)
window = app1()
#window.change_text()
window.show()
sys.exit(app.exec()) """



        



