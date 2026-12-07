
import os

filename = os.path.join(
    os.path.dirname(os.path.abspath(__file__)),
    "packets.txt"
)

if not os.path.exists(filename):
    print("Error: packets.txt file not found!")
    print("Please export packet details from Wireshark")
    print("and save packets.txt in the same folder.")
    exit()

with open(filename, "r", errors="ignore") as file:
    data = file.read()

packets = data.split("\n\n")

for packet in packets:

    if not packet.strip():
        continue

    print("\n--------------------------")
    print("PACKET ANALYSIS")

    # Ethernet
    if "Ethernet II" in packet:
        print("\nETHERNET HEADER")

        for line in packet.splitlines():
            if "Source:" in line or "Destination:" in line:
                print(line.strip())

    # IP
    if "Internet Protocol Version 4" in packet:
        print("\nIP HEADER")

        for line in packet.splitlines():
            if any(x in line for x in [
                "Source:", "Destination:", "Time to Live:"
            ]):
                print(line.strip())

    # TCP
    if "Transmission Control Protocol" in packet:
        print("\nTCP HEADER")

        for line in packet.splitlines():
            if any(x in line for x in [
                "Source Port:", "Destination Port:",
                "Sequence Number:"
            ]):
                print(line.strip())

    # UDP
    if "User Datagram Protocol" in packet:
        print("\nUDP HEADER")

        for line in packet.splitlines():
            if any(x in line for x in [
                "Source Port:", "Destination Port:", "Length:"
            ]):
                print(line.strip())

print("\nPacket Analysis Completed!")
# eth.type == 0x0800 && (ip.proto == 6 || ip.proto == 17)