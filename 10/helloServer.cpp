
#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "Ws2_32.lib")
using namespace std;

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET server, client;
    char msg[100] = {0};

    server = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (sockaddr*)&addr, sizeof(addr));

    listen(server, 5);

    cout << "Waiting for client..." << endl;

    client = accept(server, NULL, NULL);

    cout << "Client connected!" << endl;

    recv(client, msg, sizeof(msg) - 1, 0);
    cout << "Client: " << msg << endl;

    string reply = "Hello Client!";
    send(client, reply.c_str(), reply.length() + 1, 0);

    closesocket(client);
    closesocket(server);

    WSACleanup();

    return 0;
}
