
#include <iostream>
#include <fstream>
#include <winsock2.h>
using namespace std;

bool receiveAll(SOCKET s, char* data, int size) {
    int total = 0;

    while (total < size) {
        int n = recv(s, data + total, size - total, 0);
        if (n <= 0) return false;
        total += n;
    }

    return true;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));
    listen(serverSocket, 1);

    cout << "Server waiting for client..." << endl;

    SOCKET clientSocket = accept(serverSocket, NULL, NULL);
    cout << "Client connected!" << endl;

    char filename[256] = {};

    if (receiveAll(clientSocket, filename, sizeof(filename))) {
        string outputFile = "received_" + string(filename);

        ofstream file(outputFile, ios::binary);

        if (!file) {
            cout << "Unable to create file!" << endl;
        } else {
            char buffer[4096];
            int bytesReceived;

            while ((bytesReceived = recv(clientSocket, buffer,
                                         sizeof(buffer), 0)) > 0) {
                file.write(buffer, bytesReceived);
            }

            file.close();
            cout << "File received successfully: "
                 << outputFile << endl;
        }
    }

    closesocket(clientSocket);
    closesocket(serverSocket);
    WSACleanup();

    return 0;
}
