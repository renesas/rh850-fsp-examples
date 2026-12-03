from scapy.all import *
from threading import Thread

class AsyncTransmit(Thread):
    def __init__(self, iface, frames):
        super().__init__(target = self._run)
        self.iface = iface
        self.frames = frames
        self.__running = True
        self.__transmit = False
        super().start()

    def _run(self):
        while True:
            if self.__running:
                for name, frame in self.frames.items():
                    if self.__transmit:
                        print("Transmitting frame: {}".format(name))
                        sendp(frame, iface = self.iface , verbose=False)
                    time.sleep(0.5)
            else:
                break

    def start_transmit(self):
        self.__transmit = True

    def stop_transmit(self):
        self.__transmit = False

    def stop(self):
        self.__running = False
        self.join()