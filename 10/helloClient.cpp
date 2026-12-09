
#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "Ws2_32.lib")
using namespace std;

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock;
    char msg[100] = {0};

    sock = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(sock, (sockaddr*)&server, sizeof(server));

    string message = "Hello Server!";
    send(sock, message.c_str(), message.length() + 1, 0);

    recv(sock, msg, sizeof(msg) - 1, 0);
    cout << "Server: " << msg << endl;

    closesocket(sock);

    WSACleanup();

    return 0;
}
