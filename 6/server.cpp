
#include <iostream>
#include <winsock2.h>
using namespace std;

// Receive complete data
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

// Send complete data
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

    // Create server socket
    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    // Bind and listen
    bind(s, (sockaddr*)&server, sizeof(server));
    listen(s, 1);

    cout << "Server waiting..." << endl;

    // Accept client
    SOCKET c = accept(s, NULL, NULL);

    int lostFrame;

    cout << "Enter frame number to lose (0-7), or -1 for no loss: ";
    cin >> lostFrame;

    bool lost = false;
    int expected = 0;

    while(true)
    {
        // Receive number of frames
        char count;

        if(!receiveAll(c, &count, 1))
            break;

        int totalFrames = count - '0';

        // Receive all frames in the window
        for(int i = 0; i < totalFrames; i++)
        {
            char frame[2];

            if(!receiveAll(c, frame, 2))
            {
                closesocket(c);
                closesocket(s);
                WSACleanup();
                return 0;
            }

            int seq = frame[0] - '0';
            char data = frame[1];

            cout << "\nReceived Frame: " << seq
                 << " Data: " << data << endl;

            // Simulate loss of one frame
            if(seq == lostFrame && !lost)
            {
                cout << "Frame " << seq << " lost!" << endl;
                lost = true;
            }
            else if(seq == expected)
            {
                cout << "Frame accepted!" << endl;
                cout << "Data: " << data << endl;

                expected++;
            }
            else
            {
                cout << "Out of order frame rejected!" << endl;
            }
        }

        // Send cumulative ACK
        char ack = '0' + expected;

        sendAll(c, &ack, 1);

        cout << "\nACK " << expected << " sent!" << endl;
    }

    closesocket(c);
    closesocket(s);
    WSACleanup();

    return 0;
}
