
#include <iostream>
#include <fstream>
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "Ws2_32.lib")
using namespace std;

struct Packet
{
    int fileNo, seq, size, last;
    char data[1024];
};

struct Ack
{
    int fileNo, seq;
};

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET server;
    server = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in addr, client;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8086);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (sockaddr*)&addr, sizeof(addr));

    cout << "Server waiting for client..." << endl;

    string names[] = {
        "received_script.cpp",
        "received_text.txt",
        "received_audio.mp3",
        "received_video.mp4"
    };

    int clientLen = sizeof(client);

    for(int f = 0; f < 4; f++)
    {
        ofstream file(names[f], ios::binary);
        int expected = 0;
        bool done = false;

        while(!done)
        {
            Packet p;

            int n = recvfrom(server, (char*)&p, sizeof(p), 0,
                (sockaddr*)&client, &clientLen);

            if(n != sizeof(p) || p.fileNo != f)
                continue;

            if(p.seq == expected)
            {
                if(p.size > 0 && p.size <= 1024)
                    file.write(p.data, p.size);

                expected++;

                if(p.last == 1)
                    done = true;
            }

            if(p.seq < expected)
            {
                Ack ack;
                ack.fileNo = f;
                ack.seq = p.seq;

                sendto(server, (char*)&ack, sizeof(ack), 0,
                    (sockaddr*)&client, clientLen);
            }
        }

        file.close();
        cout << names[f] << " received successfully!" << endl;
    }

    cout << "All files received!" << endl;

    closesocket(server);
    WSACleanup();

    return 0;
}
