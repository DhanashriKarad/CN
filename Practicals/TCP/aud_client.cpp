
#include <iostream>
#include <fstream>
#include <cstring>
#include <winsock2.h>
using namespace std;

bool sendAll(SOCKET s, char* data, int size) {
    int total = 0;

    while (total < size) {
        int n = send(s, data + total, size - total, 0);
        if (n <= 0) return false;
        total += n;
    }

    return true;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);

    string ip;
    cout << "Enter server IP (127.0.0.1 for same PC): ";
    cin >> ip;

    serverAddr.sin_addr.s_addr = inet_addr(ip.c_str());

    if (connect(clientSocket, (sockaddr*)&serverAddr,
                sizeof(serverAddr)) == SOCKET_ERROR) {
        cout << "Connection failed!" << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    char filename[256] = {};

    cout << "Enter audio/video filename: ";
    cin >> filename;

    ifstream file(filename, ios::binary);

    if (!file) {
        cout << "File not found!" << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    // Send filename to server
    if (!sendAll(clientSocket, filename, sizeof(filename))) {
        cout << "Filename sending failed!" << endl;
        file.close();
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    // Send file data in chunks
    char buffer[4096];

    while (file.read(buffer, sizeof(buffer)) || file.gcount() > 0) {
        if (!sendAll(clientSocket, buffer, (int)file.gcount())) {
            cout << "File transfer failed!" << endl;
            break;
        }
    }

    file.close();

    // Tell server that file sending is complete
    shutdown(clientSocket, SD_SEND);

    cout << "File sent successfully!" << endl;

    closesocket(clientSocket);
    WSACleanup();

    return 0;
}
//g++ client.cpp -o client.exe -lws2_32