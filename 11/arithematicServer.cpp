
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
    char op;
    double a, b, result;

    server = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8082);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (sockaddr*)&addr, sizeof(addr));
    listen(server, 5);

    cout << "Waiting for client..." << endl;

    client = accept(server, NULL, NULL);

    cout << "Client connected!" << endl;

    recv(client, &op, sizeof(op), 0);
    recv(client, (char*)&a, sizeof(a), 0);
    recv(client, (char*)&b, sizeof(b), 0);

    switch(op)
    {
        case '+': result = a + b; break;
        case '-': result = a - b; break;
        case '*': result = a * b; break;

        case '/':
            if(b != 0)
                result = a / b;
            else
                result = 0;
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
