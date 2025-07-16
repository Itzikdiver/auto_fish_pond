#!/usr/bin/env python3 // In case we want to run it from terminal

import argparse
import logging

from rpi_rf import RFDevice

logging.basicConfig(level=logging.INFO, datefmt='%Y-%m-%d %H:%M:%S',
                    format='%(asctime)-15s - [%(levelname)s] %(module)s: %(message)s',) # Using the handle that already running from the main code
def main():
    parser = argparse.ArgumentParser(description='Sends a decimal code via a 433/315MHz GPIO device')
    parser.add_argument('code', metavar='CODE', type=int,
                        help="Decimal code to send")
    parser.add_argument('-g', dest='gpio', type=int, default=25,
                        help="GPIO pin (Default: 17)")
    parser.add_argument('-t', dest='tasks', type=list, default=None,
                        help="Task to perform")
    args = parser.parse_args()

    rfdevice = RFDevice(args.gpio)
    rfdevice.enable_tx()
    rfdevice.tx_repeat = args.repeat

    if args.protocol:
        protocol = args.protocol
    else:
        protocol = "default"

    logging.info(str(args.code) +
                " [protocol: " + str(protocol) +
                ", repeat: " + str(rfdevice.tx_repeat) + "]")

    rfdevice.tx_code(args.code, args.protocol, args.tasks)
    rfdevice.cleanup()
    
if __name__ == "__main__":
    main()