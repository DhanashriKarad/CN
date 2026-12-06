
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

    SOCKET client = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);

    string ip;
    cout << "Enter server IP: ";
    cin >> ip;

    addr.sin_addr.s_addr = inet_addr(ip.c_str());

    if (connect(client, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR) {
        cout << "Connection failed!" << endl;
        closesocket(client);
        WSACleanup();
        return 1;
    }

    cout << "\n1. Say Hello";
    cout << "\n2. File Transfer";
    cout << "\nEnter choice: ";

    int choice;
    cin >> choice;

    send(client, (char*)&choice, sizeof(choice), 0);

    if (choice == 1) {
        string message;

        cout << "Enter message: ";
        getline(cin >> ws, message);

        send(client, message.c_str(), message.length(), 0);

        char buffer[1024] = {};
        int n = recv(client, buffer, sizeof(buffer) - 1, 0);

        if (n > 0) {
            buffer[n] = '\0';
            cout << "Server: " << buffer << endl;
        }
    }
    else if (choice == 2) {
        char filename[256] = {};

        cout << "Enter filename: ";
        cin >> filename;

        ifstream file(filename, ios::binary);

        if (!file) {
            cout << "File not found!" << endl;
        }
        else {
            sendAll(client, filename, sizeof(filename));

            char buffer[4096];

            while (file.read(buffer, sizeof(buffer)) || file.gcount() > 0) {
                if (!sendAll(client, buffer, (int)file.gcount()))
                    break;
            }

            file.close();
            shutdown(client, SD_SEND);

            cout << "File sent successfully!" << endl;
        }
    }

    closesocket(client);
    WSACleanup();

    return 0;
}

//g++ server.cpp -o server.exe -lws2_32
//g++ client.cpp -o client.exe -lws2_32
