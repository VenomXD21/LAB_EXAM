
#include <iostream>
#include <fstream>
#include <winsock2.h>
#include <ws2tcpip.h>
using namespace std;

int main()
{
    WSADATA wsa;

    if(WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
    {
        cout << "Winsock initialization failed!";
        return 1;
    }

    SOCKET sock;
    char buffer[1024];
    int n;

    // Create TCP socket
    sock = socket(AF_INET, SOCK_STREAM, 0);

    if(sock == INVALID_SOCKET)
    {
        cout << "Socket creation failed!" << endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in server = {};
    server.sin_family = AF_INET;
    server.sin_port = htons(8081);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    if(connect(sock, (sockaddr*)&server,
               sizeof(server)) == SOCKET_ERROR)
    {
        cout << "Connection failed!" << endl;
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    cout << "Connected to server!" << endl;

    // Create file to store received data
    ofstream file("received.txt", ios::binary);

    if(!file)
    {
        cout << "Unable to create file!" << endl;
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    long long totalBytes = 0;
    bool success = true;

    // Receive file contents
    while((n = recv(sock, buffer,
                    sizeof(buffer), 0)) > 0)
    {
        file.write(buffer, n);

        if(!file)
        {
            success = false;
            break;
        }

        totalBytes += n;
    }

    // Check receiving error
    if(n == SOCKET_ERROR)
        success = false;

    file.close();

    if(!file)
        success = false;

    if(success && n == 0)
    {
        cout << "File received successfully!" << endl;

        cout << "Total bytes received: "
             << totalBytes << endl;

        cout << "File saved as received.txt" << endl;
    }
    else
    {
        cout << "File receiving failed!" << endl;
    }

    closesocket(sock);
    WSACleanup();

    return (success && n == 0) ? 0 : 1;
}
