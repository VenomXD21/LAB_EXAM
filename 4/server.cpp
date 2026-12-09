
#include <iostream>
#include <winsock2.h>
#include <string>
using namespace std;

// Receive complete message
int receiveFrame(SOCKET c, char msg[], int size)
{
    int total = 0;

    while(total < size)
    {
        int n = recv(c, msg + total, size - total, 0);

        if(n <= 0)
            return n;

        total = total + n;
    }

    return total;
}

// CRC checking function
string checkCRC(string frame, string generator)
{
    int g = generator.length();
    int m = frame.length() - g + 1;

    for(int i = 0; i < m; i++)
    {
        if(frame[i] == '1')
        {
            for(int j = 0; j < g; j++)
            {
                if(frame[i+j] == generator[j])
                    frame[i+j] = '0';
                else
                    frame[i+j] = '1';
            }
        }
    }

    return frame.substr(m);
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&server, sizeof(server));
    listen(s, 1);

    cout << "Server waiting..." << endl;

    SOCKET c = accept(s, NULL, NULL);

    // Receive generator length
    int g;

    if(receiveFrame(c, (char*)&g, sizeof(g))
       != sizeof(g))
    {
        closesocket(c);
        closesocket(s);
        WSACleanup();
        return 0;
    }

    g = ntohl(g);

    if(g < 2 || g > 100)
    {
        cout << "Invalid generator length!";
        closesocket(c);
        closesocket(s);
        WSACleanup();
        return 0;
    }

    // Receive generator
    char gen[101] = {0};

    if(receiveFrame(c, gen, g) != g)
    {
        closesocket(c);
        closesocket(s);
        WSACleanup();
        return 0;
    }

    string generator = gen;

    cout << "Generator: " << generator << endl;

    int r = g - 1;
    int frameSize = 8 + r;

    // Receive frame
    char msg[108] = {0};

    int n = receiveFrame(c, msg, frameSize);

    if(n == frameSize)
    {
        string frame = msg;

        cout << "Received Frame: " << frame << endl;

        string remainder = checkCRC(frame, generator);

        cout << "CRC Remainder: " << remainder << endl;

        if(remainder == string(r, '0'))
        {
            cout << "No Error Detected!" << endl;
            cout << "Correct Data: "
                 << frame.substr(0, 8) << endl;

            send(c, "A", 1, 0);
        }
        else
        {
            cout << "Error Detected!" << endl;

            send(c, "N", 1, 0);

            // Receive retransmitted frame
            char newMsg[108] = {0};

            n = receiveFrame(c, newMsg, frameSize);

            if(n == frameSize)
            {
                string newFrame = newMsg;

                cout << "Retransmitted Frame: "
                     << newFrame << endl;

                string newRemainder =
                    checkCRC(newFrame, generator);

                if(newRemainder == string(r, '0'))
                {
                    cout << "Error Corrected by Retransmission!"
                         << endl;

                    cout << "Correct Data: "
                         << newFrame.substr(0, 8) << endl;

                    send(c, "A", 1, 0);
                }
                else
                {
                    cout << "Error Still Present!" << endl;

                    send(c, "E", 1, 0);
                }
            }
        }
    }
    else
    {
        cout << "Data reception failed!" << endl;
    }

    closesocket(c);
    closesocket(s);
    WSACleanup();

    return 0;
}
