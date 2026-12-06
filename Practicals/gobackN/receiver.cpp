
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

    int expected = 0;
    int total = 5;
    char frame, ack;
    int len = sizeof(client);

    for (int i = 0; i < total; i++) {
        recvfrom(s, &frame, 1, 0,
                 (sockaddr*)&client, &len);

        int seq = frame - '0';

        if (seq == expected) {
            cout << "Received Frame: " << seq << endl;
            expected++;
        } else {
            cout << "Discarded Frame: " << seq << endl;
        }

        ack = '0' + expected;

        sendto(s, &ack, 1, 0,
               (sockaddr*)&client, len);

        cout << "Sent ACK: " << ack << endl;
    }

    closesocket(s);
    WSACleanup();
    return 0;
}
//g++ receiver.cpp -o receiver.exe -lws2_32
