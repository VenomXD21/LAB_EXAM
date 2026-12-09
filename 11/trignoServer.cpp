
#include <iostream>
#include <cmath>
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "Ws2_32.lib")
using namespace std;

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET server, client;
    int choice;
    double angle, result;

    server = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8083);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (sockaddr*)&addr, sizeof(addr));
    listen(server, 5);

    cout << "Waiting for client..." << endl;

    client = accept(server, NULL, NULL);

    cout << "Client connected!" << endl;

    recv(client, (char*)&choice, sizeof(choice), 0);
    recv(client, (char*)&angle, sizeof(angle), 0);

    // Convert degrees into radians
    angle = angle * 3.14159 / 180.0;

    switch(choice)
    {
        case 1:
            result = sin(angle);
            break;

        case 2:
            result = cos(angle);
            break;

        case 3:
            result = tan(angle);
            break;

        default:
            result = 0;
    }

    cout << "Result: " << result << endl;

    send(client, (char*)&result, sizeof(result), 0);

    closesocket(client);
    closesocket(server);
    WSACleanup();

    return 0;
}
