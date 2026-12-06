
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

    int window = 3;
    int total = 5;
    char frame, ack;
    int len = sizeof(server);

    for (int i = 0; i < total; i += window) {

        // Send frames in window
        for (int j = i; j < i + window && j < total; j++) {
            frame = '0' + j;
            cout << "Sending Frame: " << j << endl;

            sendto(s, &frame, 1, 0,
                   (sockaddr*)&server, sizeof(server));
        }

        // Receive ACKs
        for (int j = i; j < i + window && j < total; j++) {
            recvfrom(s, &ack, 1, 0,
                     (sockaddr*)&server, &len);

            cout << "Received ACK: " << ack << endl;
        }
    }

    closesocket(s);
    WSACleanup();
    return 0;
}
