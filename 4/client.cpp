
#include <iostream>
#include <winsock2.h>
#include <string>
using namespace std;

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    string data, temp, generator;

    cout << "Enter 8-bit binary data: ";
    cin >> data;

    cout << "Enter generator: ";
    cin >> generator;

    // Validate data
    if(data.length() != 8 ||
       data.find_first_not_of("01") != string::npos)
    {
        cout << "Invalid binary data!";
        WSACleanup();
        return 0;
    }

    // Validate generator
    if(generator.length() < 2 ||
       generator.length() > 100 ||
       generator.find_first_not_of("01") != string::npos ||
       generator[0] != '1' ||
       generator[generator.length()-1] != '1')
    {
        cout << "Invalid generator!";
        WSACleanup();
        return 0;
    }

    int m = data.length();
    int g = generator.length();
    int r = g - 1;

    // Append r zeros
    temp = data + string(r, '0');

    // XOR division
    for(int i = 0; i < m; i++)
    {
        if(temp[i] == '1')
        {
            for(int j = 0; j < g; j++)
            {
                if(temp[i+j] == generator[j])
                    temp[i+j] = '0';
                else
                    temp[i+j] = '1';
            }
        }
    }

    string crc = temp.substr(m);

    cout << "CRC: " << crc << endl;

    string frame = data + crc;

    cout << "Final Frame: " << frame << endl;

    char choice;
    cout << "Introduce error? (y/n): ";
    cin >> choice;

    string sendData = frame;

    if(choice == 'y')
    {
        if(sendData[0] == '0')
            sendData[0] = '1';
        else
            sendData[0] = '0';
    }

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if(connect(s, (sockaddr*)&server,
               sizeof(server)) == SOCKET_ERROR)
    {
        cout << "Connection failed!";
        closesocket(s);
        WSACleanup();
        return 0;
    }

    // Send generator length
    int len = htonl(g);
    send(s, (char*)&len, sizeof(len), 0);

    // Send generator
    send(s, generator.c_str(), g, 0);

    // Send frame
    send(s, sendData.c_str(), sendData.length(), 0);

    cout << "Frame sent: " << sendData << endl;

    char reply;
    int n = recv(s, &reply, 1, 0);

    if(n == 1 && reply == 'N')
    {
        cout << "Error detected! Retransmitting..."
             << endl;

        send(s, frame.c_str(), frame.length(), 0);

        n = recv(s, &reply, 1, 0);
    }

    if(n == 1 && reply == 'A')
        cout << "Data received successfully!" << endl;
    else
        cout << "Data transmission failed!" << endl;

    closesocket(s);
    WSACleanup();

    return 0;
}
