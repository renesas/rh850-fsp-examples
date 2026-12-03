"""GUI tool to test the Ethernet example projects (lwIP / FreeRTOS+TCP echo server) from the PC.

Select the board address and the PC interface, then press one of the SEND_xxx buttons.
Needs: Python 3, scapy and Npcap (sending raw frames may need the rights of an administrator).
"""
import ipaddress
import queue
import socket
import threading
import time
import tkinter as tk
from tkinter import ttk

from scapy.all import ARP, ICMP, IP, UDP, Ether, Raw, conf, get_working_ifaces, sendp, srp, srp1
from scapy.contrib.igmp import IGMP

DEFAULT_MCU_IP = "192.168.10.19"
DEFAULT_TCP_PORT = "5000"
DEFAULT_UDP_PORT = "1234"
UDP_SOURCE_PORT = 12345
IGMP_GROUP = "239.255.255.250"
IGMP_GROUP_MAC = "01:00:5e:7f:ff:fa"
REPLY_TIMEOUT_S = 2
REFRESH_PERIOD_S = 1.0

# Sending and the refresh of the interface list must not run at the same time.
SCAPY_LOCK = threading.Lock()


def list_interfaces():
    """Returns a list of (name, ip, mac) of the interfaces of the PC, without the loopback."""
    result = []
    with SCAPY_LOCK:
        conf.ifaces.reload()
        for i in get_working_ifaces():
            name = getattr(i, "name", "") or ""
            desc = (getattr(i, "description", "") or "").lower()
            if "loopback" in name.lower() or "loopback" in desc:
                continue
            result.append((name, getattr(i, "ip", "") or "", getattr(i, "mac", "") or ""))
    return sorted(set(result))


def resolve_mac(iface, src_ip, dst_ip):
    """ARP request to the board. Returns its MAC address or None."""
    answer = srp1(Ether(dst="ff:ff:ff:ff:ff:ff") / ARP(psrc=src_ip, pdst=dst_ip),
                  iface=iface, timeout=REPLY_TIMEOUT_S, verbose=0)
    return answer[ARP].hwsrc if answer is not None and answer.haslayer(ARP) else None


class EpTestGui:
    def __init__(self, root):
        self.root = root
        root.title("EP Test Tool (ARP / ICMP / IGMP / TCP / UDP)")
        root.geometry("640x480")

        self.interfaces = []                 # list of (name, ip, mac)
        self.messages = queue.Queue()        # from the worker threads to the GUI
        self.iface_texts = []

        self.dst_ip = tk.StringVar(value=DEFAULT_MCU_IP)
        self.tcp_port = tk.StringVar(value=DEFAULT_TCP_PORT)
        self.udp_port = tk.StringVar(value=DEFAULT_UDP_PORT)
        self.iface_text = tk.StringVar()
        self.src_text = tk.StringVar(value="-")

        frame = ttk.Frame(root, padding=10)
        frame.pack(fill=tk.BOTH, expand=True)
        frame.columnconfigure(1, weight=1)

        ttk.Label(frame, text="Destination address (board):").grid(row=0, column=0, sticky="w", pady=3)
        ttk.Entry(frame, textvariable=self.dst_ip).grid(row=0, column=1, sticky="ew", pady=3)

        ttk.Label(frame, text="PC interface:").grid(row=1, column=0, sticky="w", pady=3)
        self.iface_box = ttk.Combobox(frame, textvariable=self.iface_text, state="readonly")
        self.iface_box.grid(row=1, column=1, sticky="ew", pady=3)
        self.iface_box.bind("<<ComboboxSelected>>", lambda _e: self.update_source())

        ttk.Label(frame, text="Source address (PC):").grid(row=2, column=0, sticky="w", pady=3)
        ttk.Label(frame, textvariable=self.src_text).grid(row=2, column=1, sticky="w", pady=3)

        ports = ttk.Frame(frame)
        ports.grid(row=3, column=0, columnspan=2, sticky="w", pady=3)
        ttk.Label(ports, text="TCP port:").pack(side=tk.LEFT)
        ttk.Entry(ports, textvariable=self.tcp_port, width=7).pack(side=tk.LEFT, padx=(4, 16))
        ttk.Label(ports, text="UDP port:").pack(side=tk.LEFT)
        ttk.Entry(ports, textvariable=self.udp_port, width=7).pack(side=tk.LEFT, padx=4)

        buttons = ttk.Frame(frame)
        buttons.grid(row=4, column=0, columnspan=2, sticky="ew", pady=8)
        for text, action in (("SEND_ARP", self.send_arp), ("SEND_ICMP", self.send_icmp),
                             ("SEND_IGMP", self.send_igmp), ("SEND_TCP", self.send_tcp),
                             ("SEND_UDP", self.send_udp)):
            ttk.Button(buttons, text=text, command=lambda a=action: self.run(a)).pack(side=tk.LEFT, padx=3)
        ttk.Button(buttons, text="Clear log", command=self.clear_log).pack(side=tk.RIGHT, padx=3)

        self.log_box = tk.Text(frame, height=14, state="disabled", wrap="word")
        self.log_box.grid(row=5, column=0, columnspan=2, sticky="nsew")
        frame.rowconfigure(5, weight=1)

        threading.Thread(target=self.refresh_worker, daemon=True).start()
        self.poll()

    # ---- interface list (refreshed every second) ----
    def refresh_worker(self):
        while True:
            try:
                self.messages.put(("ifaces", list_interfaces()))
            except Exception as err:  # keep refreshing whatever happens
                self.messages.put(("log", "Interface list error: %s" % err))
            time.sleep(REFRESH_PERIOD_S)

    @staticmethod
    def iface_label(item):
        return "%s  (%s)" % (item[0], item[1] if item[1] else "no IPv4 address")

    def apply_interfaces(self, items):
        if items == self.interfaces:
            return
        selected = self.selected()
        self.interfaces = items
        labels = [self.iface_label(i) for i in items]
        self.iface_box["values"] = labels
        if selected is not None:
            for item, label in zip(items, labels):
                if item[0] == selected[0]:
                    self.iface_text.set(label)
                    break
            else:
                self.iface_text.set("")
        self.update_source()

    def selected(self):
        for item in self.interfaces:
            if self.iface_label(item) == self.iface_text.get():
                return item
        return None

    def update_source(self):
        item = self.selected()
        self.src_text.set("-" if item is None else "%s   (MAC %s)" % (item[1] or "no IPv4 address", item[2] or "?"))

    # ---- log ----
    def log(self, text):
        self.log_box.configure(state="normal")
        self.log_box.insert(tk.END, time.strftime("%H:%M:%S  ") + text + "\n")
        self.log_box.see(tk.END)
        self.log_box.configure(state="disabled")

    def clear_log(self):
        self.log_box.configure(state="normal")
        self.log_box.delete("1.0", tk.END)
        self.log_box.configure(state="disabled")

    def poll(self):
        try:
            while True:
                kind, data = self.messages.get_nowait()
                if kind == "ifaces":
                    self.apply_interfaces(data)
                else:
                    self.log(data)
        except queue.Empty:
            pass
        self.root.after(100, self.poll)

    # ---- sending ----
    def run(self, action):
        """Checks the inputs in the GUI thread, then sends in a worker thread."""
        item = self.selected()
        if item is None or not item[1]:
            self.log("Select an interface that has an IPv4 address.")
            return
        try:
            dst = str(ipaddress.IPv4Address(self.dst_ip.get().strip()))
        except ValueError:
            self.log("The destination address is not a valid IPv4 address.")
            return

        def work():
            try:
                action(item[0], item[1], dst)
            except Exception as err:
                self.messages.put(("log", "%s failed: %s" % (action.__name__, err)))

        threading.Thread(target=work, daemon=True).start()

    def say(self, text):
        self.messages.put(("log", text))

    def send_arp(self, iface, src_ip, dst):
        self.say("ARP request: who has %s? (from %s)" % (dst, src_ip))
        with SCAPY_LOCK:
            mac = resolve_mac(iface, src_ip, dst)
        self.say("ARP reply: %s is at %s" % (dst, mac) if mac else "ARP: no reply from %s" % dst)

    def send_icmp(self, iface, src_ip, dst):
        with SCAPY_LOCK:
            mac = resolve_mac(iface, src_ip, dst)
            if mac is None:
                self.say("ICMP: no ARP reply from %s, the ping is not sent." % dst)
                return
            self.say("ICMP echo request %s -> %s" % (src_ip, dst))
            answer = srp1(Ether(dst=mac) / IP(src=src_ip, dst=dst) / ICMP(type=8, code=0) / Raw(load="Hello ICMP"),
                          iface=iface, timeout=REPLY_TIMEOUT_S, verbose=0)
        if answer is not None and answer.haslayer(ICMP) and answer[ICMP].type == 0:
            self.say("ICMP echo reply from %s" % dst)
        else:
            self.say("ICMP: no echo reply from %s" % dst)

    def send_igmp(self, iface, src_ip, dst):
        # Membership query of the group, the same frame as eth_auto.py.
        with SCAPY_LOCK:
            sendp(Ether(dst=IGMP_GROUP_MAC) / IP(src=src_ip, dst=IGMP_GROUP, ttl=1) / IGMP(type=0x11, gaddr=IGMP_GROUP),
                  iface=iface, count=1, verbose=0)
        self.say("IGMP membership query sent to %s (%s)" % (IGMP_GROUP, src_ip))

    def send_udp(self, iface, src_ip, dst):
        port = int(self.udp_port.get())
        with SCAPY_LOCK:
            mac = resolve_mac(iface, src_ip, dst)
            if mac is None:
                self.say("UDP: no ARP reply from %s, the frame is not sent." % dst)
                return
            sendp(Ether(dst=mac) / IP(src=src_ip, dst=dst) / UDP(sport=UDP_SOURCE_PORT, dport=port) /
                  Raw(load="Hello UDP"), iface=iface, count=1, verbose=0)
        self.say("UDP datagram sent %s:%d -> %s:%d" % (src_ip, UDP_SOURCE_PORT, dst, port))

    def send_tcp(self, iface, src_ip, dst):
        # Normal TCP connection (from the address of the selected interface) to the echo server of the board.
        port = int(self.tcp_port.get())
        data = b"Hello TCP echo"
        self.say("TCP connect %s -> %s:%d" % (src_ip, dst, port))
        with socket.create_connection((dst, port), timeout=3, source_address=(src_ip, 0)) as sock:
            sock.sendall(data)
            echo = b""
            while len(echo) < len(data):
                chunk = sock.recv(len(data) - len(echo))
                if not chunk:
                    break
                echo += chunk
        self.say("TCP echo OK: %r" % echo if echo == data else "TCP echo is different: sent %r, got %r" % (data, echo))


def main():
    root = tk.Tk()
    EpTestGui(root)
    root.mainloop()


if __name__ == "__main__":
    main()
