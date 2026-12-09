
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

    SOCKET sock;
    char buffer[1024];
    int n;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(8084);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(sock, (sockaddr*)&server, sizeof(server));

    ofstream file("received_audio.mp3", ios::binary);

    while ((n = recv(sock, buffer, sizeof(buffer), 0)) > 0)
    {
        file.write(buffer, n);
    }

    cout << "Audio file received successfully!" << endl;

    file.close();

    closesocket(sock);
    WSACleanup();

    return 0;
}
