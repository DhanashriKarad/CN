#include <iostream>
#include <fstream>
#include <cstring>
#include <winsock2.h>
using namespace std;

struct Packet {
    int seq;
    int size;
    char filename[256];
    char data[1024];
};

struct Ack {
    int seq;
};

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSocket = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));

    cout << "UDP Server waiting for files..." << endl;

    ofstream file;
    bool receiving = false;
    int expected = 0;
    int lastCompleted = -1;

    while (true) {
        Packet packet{};
        sockaddr_in clientAddr{};
        int addrLen = sizeof(clientAddr);

        int n = recvfrom(serverSocket, (char*)&packet,
                         sizeof(packet), 0,
                         (sockaddr*)&clientAddr, &addrLen);

        if (n != sizeof(packet))
            continue;

        Ack ack{};

        if (!receiving && packet.seq == lastCompleted &&
            packet.size == 0) {
            ack.seq = packet.seq;

            sendto(serverSocket, (char*)&ack, sizeof(ack), 0,
                   (sockaddr*)&clientAddr, addrLen);
            continue;
        }

        if (!receiving && packet.seq == 0) {
            string output = "received_" + string(packet.filename);

            file.open(output, ios::binary);

            if (!file) {
                cout << "Unable to create file!" << endl;
                continue;
            }

            receiving = true;
            expected = 0;

            cout << "\nReceiving: " << output << endl;
        }

        if (receiving) {
            if (packet.seq == expected) {

                if (packet.size == 0) {
                    file.close();
                    receiving = false;
                    lastCompleted = packet.seq;

                    cout << "File received successfully!" << endl;
                }
                else if (packet.size > 0 &&
                         packet.size <= 1024) {
                    file.write(packet.data, packet.size);
                    expected++;
                }
                else {
                    continue;
                }

                ack.seq = packet.seq;

                sendto(serverSocket, (char*)&ack, sizeof(ack), 0,
                       (sockaddr*)&clientAddr, addrLen);
            }
            else if (packet.seq < expected) {
                // Acknowledge duplicate packet
                ack.seq = packet.seq;

                sendto(serverSocket, (char*)&ack, sizeof(ack), 0,
                       (sockaddr*)&clientAddr, addrLen);
            }
        }
    }

    closesocket(serverSocket);
    WSACleanup();

    return 0;
}
