
from scapy.all import *
class CANPacket ():
    """
    CANPacket class to represent a CAN packet with ID, DLC, and data.
    It provides methods to convert the packet to bytes and to print its details.
    """

    def __init__(self, id:int = 0 , length :int = 0, data :bytearray = None, bytearr :bytearray = None):
        """
        Initialize the CANPacket with ID, length, and data.
        :param id: CAN ID (integer)
        :param length: Length of the data (integer)
        :param data: Data (bytearray)
        """
        if bytearr is not None:
            self.id = int.from_bytes(bytearr[0:4], byteorder='big', signed=False)
            self.dlc = int.from_bytes(bytearr[4:8], byteorder='big', signed=False)
            self.data = bytearr[8:self.dlc + 8]
            return

        self.id = id
        self.dlc = self.__len_to_fd_dlc(length)
        if data is None:
            self.data = bytearray(range(0, self.dlc))
            self.data[0] = self.dlc.to_bytes(1, byteorder='big', signed=False)[0]


    def __len_to_fd_dlc(self, length:int) -> int:
        """
        Convert length to FD DLC (Data Length Code).
        :param length: Length of the data
        :return: DLC value
        """
        dlc_to_bytes = [0, 1, 2, 3, 4, 5, 6, 7, 8, 12, 16, 20, 24, 32, 48, 64]
        if length < 0:
            raise ValueError("DLC cannot be negative")
        if length < 8:
            return dlc_to_bytes[length]
        if length <= 24:
            return  dlc_to_bytes[8 + ((length - 8) // 4)]
        return dlc_to_bytes[0xD + ((length // 16) - 2)]
    def to_bytes(self, verbose=True):

        # Convert CAN ID and DLC to bytes
        id_bytes = self.id.to_bytes(4, byteorder='big', signed=False)
        dlc_bytes = self.dlc.to_bytes(4, byteorder='big', signed=False)

        # Convert data to bytes
        data_bytes = bytearray(self.data[0:self.dlc])

        # Combine all parts into a single byte array
        result = bytearray(id_bytes + dlc_bytes + data_bytes)
        if not verbose:
            print("------------------------")
            print("CAN ID: {} , DLC: {} , Data: {}, payload".format(hex(self.id), self.dlc, data_bytes))
            print("Encode length: {}".format(len(result)))
            print("Encode bytes: {}".format(result))
        return result

    def __str__(self):
        return "CAN ID: {}, DLC: {}, Data: {}".format(hex(self.id), self.dlc, self.data.hex())

    def __repr__(self):
        return "CAN ID: {}, DLC: {}, Data: {}".format(hex(self.id), self.dlc, self.data.hex())
