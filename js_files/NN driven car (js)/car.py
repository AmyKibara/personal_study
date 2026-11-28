import sys
from PyQt6.QtWidgets import QApplication, QGraphicsView, QGraphicsScene, QGraphicsRectItem, QMainWindow, QWidget, QVBoxLayout, QHBoxLayout
from PyQt6.QtGui import QBrush, QColor
from PyQt6.QtCore import Qt
class Gameview(QGraphicsView):
    def __init__(self):
        super().__init__()
        self.scene = QGraphicsScene(0,0,500,300)
        self.setBackgroundBrush(QBrush(QColor("papayawhip")))
        self.setScene(self.scene)
        self.setFixedSize(600,600)
        self.setHorizontalScrollBarPolicy(Qt.ScrollBarPolicy.ScrollBarAlwaysOff)
        self.setVerticalScrollBarPolicy(Qt.ScrollBarPolicy.ScrollBarAlwaysOff)
        self.rect = QGraphicsRectItem(0,0,60,40)
        self.rect.setBrush(QBrush(QColor("teal")))
        self.scene.addItem(self.rect)
        self.scene.setSceneRect(0,0,0,0)#xpos, ypos
        self.speed = 10
        self.setFocusPolicy(Qt.FocusPolicy.StrongFocus)
    def keyPressEvent(self, event):
        x = self.rect.x()
        y = self.rect.y()
        if event.key() == Qt.Key.Key_Left:
            self.rect.setPos(x-self.speed,y)
        elif event.key() == Qt.Key.Key_Right:
            self.rect.setPos(x + self.speed, y)
        elif event.key() == Qt.Key.Key_Down:
            self.rect.setPos(x, y+self.speed)
        elif event.key() == Qt.Key.Key_Up:
            self.rect.setPos(x, y-self.speed)
class Mainwindow(QMainWindow):
    def __init__(self):
        super().__init__()
        self.setWindowTitle("Car js")
        self.resize(900, 500)
        central = QWidget()
        self.setCentralWidget(central)
        central.setStyleSheet("QWidget{background-color:aquamarine;}")
        main_layout = QHBoxLayout()
        main_layout.setAlignment(Qt.AlignmentFlag.AlignCenter)
        central.setLayout(main_layout)
        self.view = Gameview()
        main_layout.addWidget(self.view)
        self.view.setFocus()

app = QApplication(sys.argv)
window = Mainwindow()
window.show()
sys.exit(app.exec())
