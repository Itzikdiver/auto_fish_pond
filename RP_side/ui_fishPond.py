import typing
from PyQt5 import QtWidgets, uic, QtGui
from PyQt5.QtCore import QThread
from PyQt5.QtGui import QFont
import os
import sys
import os.path
import json
from src.process import Worker

# Change the version according to the build number
try:
    from version import __version__
except:
    __version__ = "unknown version"

class Ui_main(QtWidgets.QMainWindow):
    def __init__(self, parent=None):
        super(Ui_main, self).__init__()
        # Fixing Ui to work in the same resolution in every pc
        bundle_dir = getattr(
            sys, '_MEIPASS', os.path.abspath(os.path.dirname(__file__)))
        currenr_dir = os.getcwd()
        dst = os.path.abspath(os.path.join(currenr_dir, "main.ui"))
        src = os.path.abspath(os.path.join(bundle_dir, "main.ui"))
        # Set icon for the application.
        icon_dir = getattr(sys, '_MEIPASS', os.path.abspath(
            os.path.dirname(__file__)))
        set_icon = os.path.abspath(os.path.join(icon_dir, "regular.ico"))
        icon = QtGui.QIcon.fromTheme(set_icon)
        self.setWindowIcon(icon)
        self.lastPath = os.getcwd() ############################################################################## need to set as bundle_dir 
        # Show the Ui while runing the code.
        try:
            uic.loadUi(src, self)
        except:
            uic.loadUi(dst, self)
        self.setWindowTitle(f"Fish pond controller - {__version__}")
        self.show()
        
        self.Button_run.clicked.connect(lambda: self.prepare)
        self.Button_run.clicked.connect(lambda: self.threader(1))
    
    def prepare(self):
        board_list = [self.check_A.isChecked(), self.check_B.isChecked(), self.txt_session.text(), self.check_dump.isChecked(),]
        task_list = [self.check_feed.isChecked(), self.check_water.isChecked(), self.check_buzzer.isChecked(),
                    self.check_connect.isChecked(), self.check_stepper.isChecked()]
        
        with open('utils/task.json', 'r+') as f:
            data = json.load(f)
            for board_idx, key in enumerate(data['system'].keys()):
                data['system'][key] = board_list[board_idx]
            for task_idx, key in enumerate(data['task'].keys()):
                data['task'][key] = task_list[task_idx]
            f.seek(0)
            json.dump(data, f, indent=6)
            f.truncate()
       
        
    def log_print(self, msg):
        self.logger.append(msg)

    def threader(self, type): 
        self.thread = QThread() #Create a thread.
        self.worker = Worker() # Create an object of Worker class.
        self.worker.moveToThread(self.thread)
        self.thread.started.connect(self.worker.recorder) # Run the main process in separate thread.
        self.worker.finished.connect(self.thread.quit) # Define what the "finished" signal sould do.
        self.worker.finished.connect(self.worker.deleteLater)
        self.thread.finished.connect(self.thread.deleteLater)
        self.worker.message.connect(self.log_print) # Define function which will be called every time the message "message" is received.
        # Start the thread
        self.thread.start()         
    
def main():
    os.environ["QT_AUTO_SCREEN_SCALE_FACTOR"] = "1"
    app = QtWidgets.QApplication(sys.argv)

    global window 
    window = Ui_main()
    window.setFixedSize(721, 671)
    app.setStyle('windowsvista')
    sys.exit(app.exec_())
       
if __name__ == "__main__":
        main()
        