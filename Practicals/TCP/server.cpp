#include <iostream>
#include <fstream>
#include <cstring>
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

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (sockaddr*)&addr, sizeof(addr));
    listen(serverSocket, 1);

    cout << "Server waiting..." << endl;

    SOCKET client = accept(serverSocket, NULL, NULL);
    cout << "Client connected!" << endl;

    int choice;
    recv(client, (char*)&choice, sizeof(choice), 0);

    if (choice == 1) {
        char buffer[1024] = {};
        int n = recv(client, buffer, sizeof(buffer) - 1, 0);

        if (n > 0) {
            buffer[n] = '\0';
            cout << "Client: " << buffer << endl;
        }

        string reply;
        cout << "Enter reply: ";
        getline(cin >> ws, reply);

        send(client, reply.c_str(), reply.length(), 0);
    }
    else if (choice == 2) {
        char filename[256] = {};

        if (receiveAll(client, filename, sizeof(filename))) {
            ofstream file("received_" + string(filename), ios::binary);

            char buffer[4096];
            int n;

            while ((n = recv(client, buffer, sizeof(buffer), 0)) > 0) {
                file.write(buffer, n);
            }

            file.close();
            cout << "File received successfully!" << endl;
        }
    }

    closesocket(client);
    closesocket(serverSocket);
    WSACleanup();

    return 0;
}
