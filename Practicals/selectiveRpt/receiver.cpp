
#include <iostream>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in server{}, client{};
    server.sin_family = AF_INET;
    server.sin_port = htons(5000);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&server, sizeof(server));

    int total = 5;
    int window = 3;
    int received[5] = {0};

    char frame, ack;
    int len = sizeof(client);

    for (int i = 0; i < total; i++) {
        recvfrom(s, &frame, 1, 0,
                 (sockaddr*)&client, &len);

        int seq = frame - '0';

        if (seq >= 0 && seq < total && !received[seq]) {
            received[seq] = 1;
            cout << "Received Frame: " << seq << endl;
        }

        // Send individual ACK
        ack = '0' + seq;

        sendto(s, &ack, 1, 0,
               (sockaddr*)&client, len);

        cout << "Sent ACK: " << ack << endl;
    }

    closesocket(s);
    WSACleanup();
    return 0;
}
//g++ receiver.cpp -o receiver.exe -lws2_32
