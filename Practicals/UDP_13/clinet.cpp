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

bool sendReliable(SOCKET sock, Packet &packet,
                  sockaddr_in &serverAddr) {

    Ack ack{};
    int addrLen = sizeof(serverAddr);

    for (int attempt = 0; attempt < 10; attempt++) {

        sendto(sock, (char*)&packet, sizeof(packet), 0,
               (sockaddr*)&serverAddr, addrLen);

        int n = recvfrom(sock, (char*)&ack, sizeof(ack), 0,
                         NULL, NULL);

        if (n == sizeof(ack) && ack.seq == packet.seq)
            return true;
    }

    return false;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET clientSocket = socket(AF_INET, SOCK_DGRAM, 0);

    DWORD timeout = 1000;

    setsockopt(clientSocket, SOL_SOCKET, SO_RCVTIMEO,
               (char*)&timeout, sizeof(timeout));

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);

    string ip;
    cout << "Enter server IP: ";
    cin >> ip;

    serverAddr.sin_addr.s_addr = inet_addr(ip.c_str());

    char filename[256] = {};

    cout << "Enter filename: ";
    cin >> filename;

    ifstream file(filename, ios::binary);

    if (!file) {
        cout << "File not found!" << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    int seq = 0;
    Packet packet{};

    strcpy(packet.filename, filename);

    while (file.read(packet.data, sizeof(packet.data)) ||
           file.gcount() > 0) {

        packet.seq = seq;
        packet.size = (int)file.gcount();

        if (!sendReliable(clientSocket, packet, serverAddr)) {
            cout << "Packet delivery failed!" << endl;
            file.close();
            closesocket(clientSocket);
            WSACleanup();
            return 1;
        }

        seq++;
    }

    // Send end-of-file packet
    packet.seq = seq;
    packet.size = 0;

    if (sendReliable(clientSocket, packet, serverAddr)) {
        cout << "File transferred successfully!" << endl;
    }
    else {
        cout << "File transfer failed!" << endl;
    }

    file.close();
    closesocket(clientSocket);
    WSACleanup();

    return 0;
}
//g++ server13.cpp -o server13.exe -lws2_32
//g++ client13.cpp -o client13.exe -lws2_32
