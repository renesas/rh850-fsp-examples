from scapy.all import *
ETHER_TYPE_AVTP = 0x22F0

AVTP_SUBTYPE_NTSCF = 0x82
AVTP_SUBTYPE_TSCF  = 0x05

UDP_PORT_AVTP = 17220

def create_avtp_ntscf_packet(stream_id, payload_data, verbose = True):
    """
    Create an AVTP NTSCF (Non-Time Synchronized Control Frame) packet.

    Parameters:
        stream_id (int): The 64-bit Stream ID for the AVTP packet.
        payload_data (bytearray): The payload data to include in the packet.

    Returns:
        bytearray: The constructed AVTP NTSCF packet.

    """

    # AVTP header fields
    subtype = AVTP_SUBTYPE_NTSCF  # AVTP subtype for NTSCF
    sv = 1          # Stream ID valid
    version = 0     # AVTP version
    stream_id_valid = (sv << 15)  # Stream ID valid bit in the header

    # Construct the AVTP NTSCF header (12 bytes)
    avtp_header = bytearray(12)
    avtp_header[0] = (subtype & 0xFF)  # Subtype
    avtp_header[1:3] = (stream_id_valid | version | (len(payload_data) & 0x7ff + 0)).to_bytes(2, byteorder='big')   # Stream ID valid and reserved bits
    avtp_header[3] = 0          # Reserved byte
    avtp_header[4:12] = stream_id.to_bytes(8, byteorder='big')  # Stream ID

    if not verbose:
        print("AVTP NTSCF Header: {}".format(avtp_header))
        print("AVTP NTSCF Header length: {}".format(len(avtp_header)))
        print("AVTP NSTCF Payload length: {}".format(len(payload_data)))
    # Combine the AVTP header and payload data
    avtp_packet = avtp_header + payload_data
    if len(avtp_packet) > 1500:
        raise ValueError("AVTP packet exceeds maximum Ethernet frame size (1500 bytes).")

    return avtp_packet

def create_avtp_tscf_packet(stream_id, payload_data, verbose = True):
    """
    Create an AVTP TSCF (Time-Synchronized Control Frame) packet manually.

    Parameters:
        stream_id (int): The 64-bit Stream ID for the AVTP packet.
        payload_data (bytearray): The payload data to include in the packet.

    Returns:
        bytearray: The constructed AVTP TSCF packet.

    """

   # AVTP header fields
    subtype = AVTP_SUBTYPE_TSCF  # AVTP subtype for NTSCF
    sv = 1          # Stream ID valid
    version = 0     # AVTP version
    tv = 0          # Timestamp valid
    mr = 0          # Media clock restart
    tu = 1          # Timestamp uncertain
    stream_id_valid = (sv << 7) | (version << 5)| (mr << 3) | tv  # Stream ID valid bit in the header

    # Construct the AVTP TSCF header (24 bytes)
    avtp_header = bytearray(24)
    avtp_header[0] = (subtype & 0xFF)  # Subtype
    avtp_header[1] = stream_id_valid   # Stream ID valid and reserved bits
    avtp_header[2] = (1 & 0xff)  # Sequence number (1 byte)
    avtp_header[3] = tu          # Reserved byte
    avtp_header[4:12] = stream_id.to_bytes(8, byteorder='big')  # Stream ID
    avtp_header[12:16] = RandInt().to_bytes(4, byteorder='big') # Timestamp (4 bytes, random value for example)
    avtp_header[20:22] = len(payload_data).to_bytes(2, byteorder='big')  # Length of payload (2 bytes)

    if not verbose:
        print("AVTP TSCF Header: {}".format(avtp_header))
        print("AVTP TSCF Header length: {}".format(len(avtp_header)))
        print("AVTP TSCF Payload length: {}".format(len(payload_data)))

    # Combine the AVTP header and payload data
    avtp_packet = avtp_header  + payload_data
    if len(avtp_packet) > 1500:
        raise ValueError("AVTP packet exceeds maximum Ethernet frame size (1500 bytes).")

    return avtp_packet


def can_to_byte_array(id, dlc, data, verbose = True):
    """
    Convert id, dlc, and data to a byte array.

    Parameters:
        id (int): The identifier, 4 bytes.
        dlc (int): The data length code, 4 bytes.
        data (list): The data, number of bytes equal to dlc.

    Returns:
        bytearray: The resulting byte array.
    """
    if not isinstance(data, list):
        raise ValueError("Data must be a list with length equal to dlc.")

    # Convert id and dlc to 4-byte representations
    id_bytes = id.to_bytes(4, byteorder='big', signed=False)
    dlc_bytes = dlc.to_bytes(4, byteorder='big', signed=False)

    # Convert data to bytes
    data_bytes = bytearray(data[:dlc])
    # Combine all parts into a single byte array
    result = bytearray(id_bytes + dlc_bytes + data_bytes)
    if not verbose:
        print("------------------------")
        print("CAN ID: {} , DLC: {} , Data: {}, payload".format(hex(id), dlc, data_bytes))
        print("Encode length: {}".format(len(result)))
        print("Encode bytes: {}".format(result))
    return result