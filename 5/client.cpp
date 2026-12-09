
#include <iostream>
#include <winsock2.h>
#include <string>
using namespace std;

// Send all bytes
bool sendAll(SOCKET s, const char data[], int size)
{
    int total = 0;

    while(total < size)
    {
        int n = send(s, data + total, size - total, 0);

        if(n <= 0)
            return false;

        total += n;
    }

    return true;
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    string message;

    cout << "Enter message: ";
    getline(cin, message);

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if(connect(s, (sockaddr*)&server,
               sizeof(server)) == SOCKET_ERROR)
    {
        cout << "Connection failed!" << endl;
        closesocket(s);
        WSACleanup();
        return 0;
    }

    char seq = '0';
    bool success = true;

    for(int i = 0; i < message.length(); i++)
    {
        char frame[2];

        frame[0] = seq;
        frame[1] = message[i];

        cout << "\nSending Frame: " << seq
             << " Data: " << message[i] << endl;

        bool acknowledged = false;

        for(int attempt = 0; attempt < 5; attempt++)
        {
            if(!sendAll(s, frame, 2))
            {
                cout << "Sending failed!" << endl;
                break;
            }

            // Wait for ACK
            fd_set readSet;
            FD_ZERO(&readSet);
            FD_SET(s, &readSet);

            timeval timeout;
            timeout.tv_sec = 2;
            timeout.tv_usec = 0;

            int result = select(0, &readSet,
                                NULL, NULL, &timeout);

            if(result == 0)
            {
                cout << "ACK lost! Timeout."
                     << " Resending frame..." << endl;
                continue;
            }

            if(result == SOCKET_ERROR)
            {
                cout << "Socket error: "
                     << WSAGetLastError() << endl;
                break;
            }

            char ack;
            int n = recv(s, &ack, 1, 0);

            if(n <= 0)
            {
                cout << "Connection closed or failed!"
                     << endl;
                break;
            }

            if(ack == seq)
            {
                cout << "ACK " << ack
                     << " received!" << endl;

                acknowledged = true;
                break;
            }

            cout << "Unexpected ACK received!" << endl;
        }

        if(!acknowledged)
        {
            success = false;
            break;
        }

        // Alternate sequence number
        if(seq == '0')
            seq = '1';
        else
            seq = '0';
    }

    if(success)
        cout << "\nMessage sent successfully!" << endl;
    else
        cout << "\nMessage transmission failed!" << endl;

    closesocket(s);
    WSACleanup();

    return 0;
}
