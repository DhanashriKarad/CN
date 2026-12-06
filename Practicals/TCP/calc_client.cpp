

#include <iostream>
#include <cstring>
#include <winsock2.h>
using namespace std;

#pragma pack(push, 1)
struct Request {
    char operation[16];
    double num1;
    double num2;
};
#pragma pack(pop)

bool sendAll(SOCKET s, char* data, int size) {
    int total = 0;
    while (total < size) {
        int n = send(s, data + total, size - total, 0);
        if (n <= 0) return false;
        total += n;
    }
    return true;
}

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

    cout << "\n1. Arithmetic Calculator";
    cout << "\n2. Trigonometry Calculator";
    cout << "\nEnter choice: ";

    int choice;
    cin >> choice;

    Request req{};

    if (choice == 1) {
        cout << "Enter first number: ";
        cin >> req.num1;

        cout << "Enter operator (+, -, *, /): ";
        cin >> req.operation;

        cout << "Enter second number: ";
        cin >> req.num2;
    }
    else if (choice == 2) {
        cout << "Enter angle in degrees: ";
        cin >> req.num1;

        cout << "Enter operation (sin, cos, tan): ";
        cin >> req.operation;

        req.num2 = 0;
    }
    else {
        cout << "Invalid choice!" << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    if (sendAll(clientSocket, (char*)&req, sizeof(req))) {
        double result;

        if (receiveAll(clientSocket, (char*)&result, sizeof(result))) {
            cout << "\nResult received from server: " << result << endl;
        }
    }

    closesocket(clientSocket);
    WSACleanup();

    return 0;
}

//g++ client.cpp -o client.exe -lws2_32