from CANPacket import CANPacket
from scapy.all import *
from utility import *
from threading import Thread
from board_cfg import *
from AsyncTransmit import AsyncTransmit


g_single_can_frame=[
    # Single CAN frames
    CANPacket(0x00, 2).to_bytes(),
    CANPacket(0x10, 2).to_bytes(),
    CANPacket(0x30, 2).to_bytes(),

    CANPacket(0x03, 8).to_bytes(),
    CANPacket(0x05, 32).to_bytes(),
    CANPacket(0x07, 64).to_bytes(),
]


g_frame_to_send={
    "IPv4 NTSCF Single CAN"     :Ether(dst = BOARD_MAC_ADDR, src = SRC_MAC_ADDR)/IP(dst=BOARD_IPV4_ADDR, src=SRC_IPV4_ADDR)/UDP(dport=UDP_PORT_AVTP, sport=UDP_PORT_AVTP)/ (RandInt().to_bytes(4, byteorder="big") + create_avtp_ntscf_packet(RandLong(), g_single_can_frame[0])),
    "IPv4 TSCF Single CAN"      :Ether(dst = BOARD_MAC_ADDR, src = SRC_MAC_ADDR)/IP(dst=BOARD_IPV4_ADDR, src=SRC_IPV4_ADDR)/UDP(dport=UDP_PORT_AVTP, sport=UDP_PORT_AVTP)/ (RandInt().to_bytes(4, byteorder="big") + create_avtp_tscf_packet(RandLong(), g_single_can_frame[1])),
    "IPv6 NTSCF Single CAN"     :Ether(dst = BOARD_MAC_ADDR, src = SRC_MAC_ADDR)/IPv6(dst=BOARD_IPV6_ADDR, src=SRC_IPV6_ADDR)/UDP(dport=UDP_PORT_AVTP, sport=UDP_PORT_AVTP)/(RandInt().to_bytes(4, byteorder="big") + create_avtp_ntscf_packet(RandLong(), g_single_can_frame[2])),
    "IPv6 TSCF Single CAN"      :Ether(dst = BOARD_MAC_ADDR, src = SRC_MAC_ADDR)/IPv6(dst=BOARD_IPV6_ADDR, src=SRC_IPV6_ADDR)/UDP(dport=UDP_PORT_AVTP, sport=UDP_PORT_AVTP)/(RandInt().to_bytes(4, byteorder="big") + create_avtp_tscf_packet(RandLong(), g_single_can_frame[3])),
    "IEEE1722 NTSCF Single CAN" :Ether(dst = BOARD_MAC_ADDR, src = SRC_MAC_ADDR, type = ETHER_TYPE_AVTP)/create_avtp_ntscf_packet(0x12314133214, g_single_can_frame[4]),
    "IEEE1722 TSCF Single CAN"  :Ether(dst = BOARD_MAC_ADDR, src = SRC_MAC_ADDR, type = ETHER_TYPE_AVTP)/create_avtp_tscf_packet(0x12314133214, g_single_can_frame[5]),

    "IPv4 NTSCF Multi CAN"      :Ether(dst = BOARD_MAC_ADDR, src = SRC_MAC_ADDR)/IP(dst=BOARD_IPV4_ADDR, src=SRC_IPV4_ADDR)/UDP(dport=UDP_PORT_AVTP, sport=UDP_PORT_AVTP)/ (RandInt().to_bytes(4, byteorder="big") + create_avtp_ntscf_packet(RandLong(), g_single_can_frame[0])),
    "IPv4 TSCF Multi CAN"       :Ether(dst = BOARD_MAC_ADDR, src = SRC_MAC_ADDR)/IP(dst=BOARD_IPV4_ADDR, src=SRC_IPV4_ADDR)/UDP(dport=UDP_PORT_AVTP, sport=UDP_PORT_AVTP)/ (RandInt().to_bytes(4, byteorder="big") + create_avtp_tscf_packet(RandLong(), g_single_can_frame[1])),
    "IPv6 NTSCF Multi CAN"      :Ether(dst = BOARD_MAC_ADDR, src = SRC_MAC_ADDR)/IPv6(dst=BOARD_IPV6_ADDR, src=SRC_IPV6_ADDR)/UDP(dport=UDP_PORT_AVTP, sport=UDP_PORT_AVTP)/(RandInt().to_bytes(4, byteorder="big") + create_avtp_ntscf_packet(RandLong(), g_single_can_frame[2])),
    "IPv6 TSCF Multi CAN":      Ether(dst = BOARD_MAC_ADDR, src = SRC_MAC_ADDR)/IPv6(dst=BOARD_IPV6_ADDR, src=SRC_IPV6_ADDR)/UDP(dport=UDP_PORT_AVTP, sport=UDP_PORT_AVTP)/(RandInt().to_bytes(4, byteorder="big") + create_avtp_tscf_packet(RandLong(), g_single_can_frame[3])),
    "IEEE1722 NTSCF Multi CAN"  :Ether(dst = BOARD_MAC_ADDR, src = SRC_MAC_ADDR, type = ETHER_TYPE_AVTP)/create_avtp_ntscf_packet(0x12314133214, g_single_can_frame[4]),
    "IEEE1722 TSCF Multi CAN"   :Ether(dst = BOARD_MAC_ADDR, src = SRC_MAC_ADDR, type = ETHER_TYPE_AVTP)/create_avtp_tscf_packet(0x12314133214, g_single_can_frame[5]),
}

def eth_receive_pkt(pkt):
    print("-----------------")
    print(pkt)
    print("Received packet: {}".format(pkt.payload.load))

sniffer_thread = AsyncSniffer(iface=IFACE, prn=eth_receive_pkt, filter="ether src {}".format(BOARD_MAC_ADDR))

transmit_thread = AsyncTransmit(iface=IFACE, frames  = g_frame_to_send)

while True:
    inp = input("Select mode to run (1: Transmit only, 2 Receive only, 3 Transmit and receive, 0 to exit) ...")
    if inp == "1":
        print("Transmit only")
        transmit_thread.start_transmit()
        input("Press Enter to stop ...")
        transmit_thread.stop_transmit()

    elif inp == "2":
        print("Receive only")
        sniffer_thread.start()
        input("Press Enter to stop ...")
        sniffer_thread.stop()

    elif inp == "3":
        print("Transmit and Receive")
        transmit_thread.start_transmit()
        sniffer_thread.start()
        input("Press Enter to stop ...")
        sniffer_thread.stop()
        transmit_thread.stop_transmit()
    else:
        transmit_thread.stop()
        print("Exiting...")
        break
