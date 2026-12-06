
#include <iostream>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(5000);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    int seq = 0;
    char frame, ack;
    int len = sizeof(server);

    for (int i = 0; i < 5; i++) {
        frame = '0' + seq;

        cout << "Sending Frame: " << frame << endl;

        sendto(s, &frame, 1, 0,
               (sockaddr*)&server, sizeof(server));

        recvfrom(s, &ack, 1, 0,
                 (sockaddr*)&server, &len);

        cout << "Received ACK: " << ack << endl;

        seq = 1 - seq;
    }

    closesocket(s);
    WSACleanup();
    return 0;
}
