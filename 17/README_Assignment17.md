# Assignment 17 -- Packet Analysis using Wireshark

## 1. Compile in PowerShell

``` powershell
g++ "server(2).cpp" -o server.exe -lws2_32
g++ "client(2).cpp" -o client.exe -lws2_32
```

## 2. TCP Communication

Terminal 1:

``` powershell
.\server.exe
```

Terminal 2:

``` powershell
.\client.exe
```

Select 1 on both terminals. Enter a message on the client.

Example server output:

``` text
1. TCP Communication
2. UDP Communication
Enter choice: 1
Waiting for client...
Received: Hello
```

Example client output:

``` text
1. TCP Communication
2. UDP Communication
Enter choice: 1
Enter message: Hello
Server: TCP ACK
```

## 3. UDP Communication

Terminal 1:

``` powershell
.\server.exe
```

Terminal 2:

``` powershell
.\client.exe
```

Select 2 on both terminals. Enter a message on the client.

Example server output:

``` text
1. TCP Communication
2. UDP Communication
Enter choice: 2
Waiting for client...
Received: Hello
```

Example client output:

``` text
1. TCP Communication
2. UDP Communication
Enter choice: 2
Enter message: Hello
Server: UDP ACK
```

## 4. Wired network setup (for actual Ethernet capture)

-   Connect two computers to the same wired Ethernet network.
-   On the server computer, run:

``` powershell
ipconfig
```

-   Note the Ethernet IPv4 address. In the client code, replace
    `127.0.0.1` with that address and recompile the client.
-   Allow the server through Windows Firewall on the private network if
    prompted.
-   Run the server on one computer and the client on the other.

## 5. Wireshark steps

1.  Open Wireshark and select the active Ethernet adapter.
2.  Start capture before running the server and client.
3.  Perform both TCP and UDP communication as shown above.
4.  Apply these display filters one at a time:

  -------------------------------------------------------------------------------------------------
  Packet                  Filter                                            Fields to observe
  ----------------------- ------------------------------------------------- -----------------------
  Ethernet                `eth && (tcp.port == 5000 or udp.port == 5000)`   Source MAC, destination
                                                                            MAC, EtherType

  IP                      `ip && (tcp.port == 5000 or udp.port == 5000)`    Source IP, destination
                                                                            IP, TTL, protocol

  TCP                     `tcp.port == 5000`                                Ports, sequence number,
                                                                            ACK number, flags

  UDP                     `udp.port == 5000`                                Ports, length, checksum
  -------------------------------------------------------------------------------------------------

5.  Click a packet and expand Ethernet II, Internet Protocol Version 4,
    and TCP or UDP in Packet Details.
6.  For TCP, observe SYN, SYN-ACK, ACK, data and connection termination.
    For UDP, observe message and reply without a handshake.
7.  Stop capture and save as `PacketAnalysis.pcapng`.

**Note:** For testing on one computer with the original localhost code,
select Adapter for loopback traffic capture instead. This shows IP, TCP
and UDP but not actual wired Ethernet MAC headers. The displayed TCP ACK
and UDP ACK messages are application replies.
