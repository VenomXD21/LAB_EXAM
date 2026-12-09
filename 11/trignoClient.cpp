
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
    int choice;
    double angle, result;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(8083);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(sock, (sockaddr*)&server, sizeof(server));

    cout << "Trigonometry Calculator" << endl;
    cout << "1. Sin" << endl;
    cout << "2. Cos" << endl;
    cout << "3. Tan" << endl;

    cout << "Enter your choice: ";
    cin >> choice;

    cout << "Enter angle in degrees: ";
    cin >> angle;

    send(sock, (char*)&choice, sizeof(choice), 0);
    send(sock, (char*)&angle, sizeof(angle), 0);

    recv(sock, (char*)&result, sizeof(result), 0);

    cout << "Result = " << result << endl;

    closesocket(sock);
    WSACleanup();

    return 0;
}
