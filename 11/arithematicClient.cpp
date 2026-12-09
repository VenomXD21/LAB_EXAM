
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
    char op;
    double a, b, result;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(8082);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(sock, (sockaddr*)&server, sizeof(server));

    cout << "Enter first number: ";
    cin >> a;

    cout << "Enter second number: ";
    cin >> b;

    cout << "Enter operator (+, -, *, /): ";
    cin >> op;

    send(sock, &op, sizeof(op), 0);
    send(sock, (char*)&a, sizeof(a), 0);
    send(sock, (char*)&b, sizeof(b), 0);

    recv(sock, (char*)&result, sizeof(result), 0);

    if(op == '/' && b == 0)
        cout << "Division by zero is not allowed!" << endl;
    else
        cout << "Result = " << result << endl;

    closesocket(sock);
    WSACleanup();

    return 0;
}
