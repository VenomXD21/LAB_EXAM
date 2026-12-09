
#include <iostream>
#include <winsock2.h>
#include <string>
using namespace std;

// Receive complete frame
bool receiveAll(SOCKET s, char data[], int size)
{
    int total = 0;

    while(total < size)
    {
        int n = recv(s, data + total, size - total, 0);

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

    SOCKET s, c;

    s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    if(bind(s, (sockaddr*)&server,
            sizeof(server)) == SOCKET_ERROR)
    {
        cout << "Bind failed!" << endl;
        closesocket(s);
        WSACleanup();
        return 0;
    }

    // Take choice before accepting client
    char choice;

    cout << "Simulate loss of first ACK? (y/n): ";
    cin >> choice;

    bool dropACK = (choice == 'y' || choice == 'Y');

    if(listen(s, 1) == SOCKET_ERROR)
    {
        cout << "Listen failed!" << endl;
        closesocket(s);
        WSACleanup();
        return 0;
    }

    cout << "Server waiting..." << endl;

    c = accept(s, NULL, NULL);

    if(c == INVALID_SOCKET)
    {
        cout << "Connection failed!" << endl;
        closesocket(s);
        WSACleanup();
        return 0;
    }

    char expected = '0';
    string message = "";

    while(true)
    {
        char frame[2];

        if(!receiveAll(c, frame, 2))
            break;

        char seq = frame[0];
        char data = frame[1];

        cout << "\nReceived Frame: " << seq
             << " Data: " << data << endl;

        if(seq == expected)
        {
            cout << "New frame received successfully!"
                 << endl;

            // Store only new data
            message += data;

            cout << "Received Data: " << data << endl;

            // Change expected sequence number
            if(expected == '0')
                expected = '1';
            else
                expected = '0';
        }
        else
        {
            cout << "Duplicate frame received!" << endl;
        }

        // Lose first ACK only once
        if(dropACK)
        {
            cout << "First ACK lost!" << endl;
            dropACK = false;
            continue;
        }

        // Send acknowledgement
        if(send(c, &seq, 1, 0) != 1)
        {
            cout << "ACK sending failed!" << endl;
            break;
        }

        cout << "ACK " << seq << " sent!" << endl;
    }

    cout << "\nComplete received message: "
         << message << endl;

    closesocket(c);
    closesocket(s);
    WSACleanup();

    return 0;
}
