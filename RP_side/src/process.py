from PyQt5.QtCore import QThread, QObject, pyqtSignal
from time import sleep
import logging
from datetime import datetime
from pathlib import Path
import os
import subprocess as sb
import threading
import io
import json

def mkdir_log(num):
    global result_folder
    global name
    global logger
    name = datetime.now().strftime("%d.%m.%Y_%H.%M.%S")
    # Set std files directory.
    result_folder = Path().cwd() / 'results' / f'{name}_{num}'
    result_folder.mkdir(parents=True, exist_ok=True)

    filename = f'{result_folder}\Pond_test_{name}_{num}.log'
    # Create a custom logger
    logger = logging.getLogger(filename)

    # Create handlers
    log_handler = logging.FileHandler(filename)
    logger.setLevel(logging.INFO)

    # Create formatters and add it to handlers
    log_format = logging.Formatter('%(asctime)s %(levelname)s %(message)s')
    log_handler.setFormatter(log_format)

    # Add handlers to the logger
    logger.addHandler(log_handler)


class Worker(QObject):
    def __init__(self, parent=None):
        super(Worker, self).__init__()
    message = pyqtSignal(str)
    finished = pyqtSignal()
    
    def messenger(self, msg):
        self.messenger(msg)
    
    def runner(self):
        self.messenger("Servo test..")
        self.messenger("Up servo rotate to 90 degrees")
        sleep(2)
        self.messenger("Up servo rotate to 0 degrees\n")
        self.messenger("Down servo rotate to 90 degrees")
        sleep(2)
        self.messenger("Down servo rotate to 0 degrees\n")
        
        self.messenger("Water dropping for 5 seconds..")
        sleep(5)
        self.messenger("Water pump has stopped\n")
        self.messenger("Buzzer test..")
        sleep(2)
        self.messenger("Buzzer test done successfully\n")
        self.messenger("Stepper test..")
        self.messenger("rotate 200 steps CW")
        sleep(2)
        self.messenger("rotate 200 steps CCW")
        sleep(2)
        self.messenger("Stepper is running successfully\n")
        
        self.messenger("Transmission message to B board")
        sleep(1)
        self.messenger("Responce message from A board: 'Ok'") 
    
    def recorder(self, task = None):
        if task is None:
            module = 0x19
            mode  = 'rf_receiver.py'
        else:
            module = 0x1b
            mode = 'rf_transmitter.py'
        try:
            process = sb.Popen(f"python {mode} -g {module}", stdout=sb.PIPE)
            process.wait(timeout= 20)
            for line in io.TextIOWrapper(process.stdout, encoding="utf-8"):
                msg = (f"Packets from RF module: {float(line.rstrip()):.2f}")
                logger.info(msg)
                self.messenger(msg)
        except sb.TimeoutExpired: # If timeout for process is done with no success
            process.kill()
            msg = (f"can't read data from the module: {int(module)}, failed to connect")
            logger.error(msg)
    
    def task(self):
        # Parsing the tasks and test arguments from the task.json file.
        with open('task.json', 'r+') as f:
            data = json.load(f)
            a = data['system']['A']
            b = data['system']['B']
            session_name = data['system']['session name']
            dump = data['system']['dump']
            feed = data['task']['feed']
            water = data['task']['water']
            buzzer = data['task']['buzzer']
            connect = data['task']['connect']
            stepper = data['task']['stepper']
        
        task_list = [feed, water, buzzer, connect, stepper]
        
        for idx_task, task in enumerate(task_list):
            if task:
                task_list[task] = idx_task
            else:
                task_list[task] = None
        if dump:       
            mkdir_log(session_name)
            
        t1 = threading.Thread(target = self.recorder, args = task_list )
        t2 = threading.Thread(target = self.recorder)
        
        # Start the threads
        t1.start()
        t2.start()
        
        # Wait until the threads are finish to execute.
        t1.join()
        t2.join()
        