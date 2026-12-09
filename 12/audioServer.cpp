
#include <iostream>
#include <fstream>
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "Ws2_32.lib")
using namespace std;

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET server, client;
    char buffer[1024];

    server = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8084);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (sockaddr*)&addr, sizeof(addr));
    listen(server, 5);

    cout << "Waiting for client..." << endl;

    client = accept(server, NULL, NULL);

    cout << "Client connected!" << endl;

    ifstream file("audio.mp3", ios::binary);

    if (!file)
    {
        cout << "Audio file not found!" << endl;
        closesocket(client);
        closesocket(server);
        WSACleanup();
        return 1;
    }

    while (file.read(buffer, sizeof(buffer)) || file.gcount() > 0)
    {
        int size = file.gcount();
        int total = 0;

        while (total < size)
        {
            int n = send(client, buffer + total, size - total, 0);

            if (n <= 0)
                break;

            total += n;
        }

        if (total < size)
            break;
    }

    cout << "Audio file sent!" << endl;

    file.close();

    shutdown(client, SD_SEND);

    closesocket(client);
    closesocket(server);
    WSACleanup();

    return 0;
}
