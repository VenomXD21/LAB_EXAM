
#include <iostream>
#include <winsock2.h>
using namespace std;

bool receiveAll(SOCKET s, char data[], int size)
{
    int total = 0;

    while(total < size)
    {
        int n = recv(s, data + total, size - total, 0);
        if(n <= 0) return false;
        total += n;
    }

    return true;
}

bool sendAll(SOCKET s, const char data[], int size)
{
    int total = 0;

    while(total < size)
    {
        int n = send(s, data + total, size - total, 0);
        if(n <= 0) return false;
        total += n;
    }

    return true;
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

    char count;

    if(!receiveAll(c, &count, 1))
        return 0;

    int totalFrames = count - '0';

    int lostFrame;
    cout << "Enter frame number to lose (0-7), or -1 for no loss: ";
    cin >> lostFrame;

    if(totalFrames < 1 || totalFrames > 8) { closesocket(c); closesocket(s); WSACleanup(); return 1; }
    bool received[8] = {false};
    char message[9] = {0};
    bool lost = false;
    int windowSize = 4;
    for(int base = 0; base < totalFrames; base += windowSize)
    {
        int end = base + windowSize;
        if(end > totalFrames) end = totalFrames;
        for(int i = base; i < end; i++)
        {
            char frame[2];
            if(!receiveAll(c, frame, 2) || frame[0] != '0' + i)
            { closesocket(c); closesocket(s); WSACleanup(); return 1; }
            cout << "Received Frame " << i << " Data: " << frame[1] << endl;
            char reply = '0' + i;
            if(i == lostFrame && !lost)
            {
                lost = true;
                reply = 'N';
                cout << "Frame " << i << " lost!" << endl;
                cout << "NACK " << i << " sent!" << endl;
            }
            else
            {
                received[i] = true;
                message[i] = frame[1];
                cout << "Frame accepted and stored!" << endl;
                cout << "ACK " << i << " sent!" << endl;
            }
            if(!sendAll(c, &reply, 1)) { closesocket(c); closesocket(s); WSACleanup(); return 1; }
        }
        for(int i = base; i < end; i++)
        {
            if(!received[i])
            {
                char frame[2];
                if(!receiveAll(c, frame, 2) || frame[0] != '0' + i)
                { closesocket(c); closesocket(s); WSACleanup(); return 1; }
                received[i] = true;
                message[i] = frame[1];
                cout << "Retransmitted Frame " << i << endl;
                cout << "Frame accepted!" << endl;
                char ack = '0' + i;
                if(!sendAll(c, &ack, 1)) { closesocket(c); closesocket(s); WSACleanup(); return 1; }
                cout << "ACK " << i << " sent!" << endl;
            }
        }
    }
    cout << "\nAll frames received successfully!" << endl;
    cout << "Received message: " << message << endl;

    closesocket(c);
    closesocket(s);

    WSACleanup();

    return 0;
}
