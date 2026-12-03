from scapy.all import *
IFACE = "Ethernet" # Change this to your network interface name


# Boarrd MAC and IP addresses
BOARD_MAC_ADDR = "74:90:50:00:00:00"
BOARD_IPV4_ADDR = "192.168.0.2"
BOARD_IPV6_ADDR = "2001:0db8:85a3:0000:8a2e:0370:7334:0002"


SRC_IPV4_ADDR = "192.168.0.10"
SRC_IPV6_ADDR = "2001:0db8:85a3:0000:8a2e:0370:7334:1234"
SRC_MAC_ADDR = get_if_hwaddr(IFACE)

ETHER_TYPE_AVTP = 0x22F0

UDP_PORT_AVTP = 17220
