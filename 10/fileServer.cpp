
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

    SOCKET server, client;
    char buffer[1024];

    // Open file
    ifstream file("sample.txt", ios::binary);

    if(!file)
    {
        cout << "File not found!" << endl;
        WSACleanup();
        return 1;
    }

    // Create TCP socket
    server = socket(AF_INET, SOCK_STREAM, 0);

    if(server == INVALID_SOCKET)
    {
        cout << "Socket creation failed!";
        WSACleanup();
        return 1;
    }

    sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8081);
    addr.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    if(bind(server, (sockaddr*)&addr,
            sizeof(addr)) == SOCKET_ERROR)
    {
        cout << "Bind failed!" << endl;
        closesocket(server);
        WSACleanup();
        return 1;
    }

    // Listen for client
    if(listen(server, 5) == SOCKET_ERROR)
    {
        cout << "Listen failed!" << endl;
        closesocket(server);
        WSACleanup();
        return 1;
    }

    cout << "Waiting for client..." << endl;

    // Accept connection
    client = accept(server, NULL, NULL);

    if(client == INVALID_SOCKET)
    {
        cout << "Connection failed!" << endl;
        closesocket(server);
        WSACleanup();
        return 1;
    }

    cout << "Client connected!" << endl;

    bool success = true;
    long long totalBytes = 0;

    // Read and send file
    while(file.read(buffer, sizeof(buffer)) ||
          file.gcount() > 0)
    {
        int total = 0;
        int size = file.gcount();

        // Send complete chunk
        while(total < size)
        {
            int n = send(client, buffer + total,
                         size - total, 0);

            if(n == SOCKET_ERROR || n == 0)
            {
                success = false;
                break;
            }

            total += n;
            totalBytes += n;
        }

        if(!success)
            break;
    }

    if(file.bad() || (file.fail() && !file.eof()))
        success = false;

    file.close();

    // Indicate end of transmission
    if(shutdown(client, SD_SEND) == SOCKET_ERROR)
        success = false;

    if(success)
    {
        cout << "File sent successfully!" << endl;
        cout << "Total bytes sent: "
             << totalBytes << endl;
    }
    else
    {
        cout << "File transfer failed!" << endl;
    }

    closesocket(client);
    closesocket(server);

    WSACleanup();

    return success ? 0 : 1;
}
