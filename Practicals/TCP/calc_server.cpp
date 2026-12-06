

#include <iostream>
#include <cmath>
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

bool receiveAll(SOCKET s, char* data, int size) {
    int total = 0;
    while (total < size) {
        int n = recv(s, data + total, size - total, 0);
        if (n <= 0) return false;
        total += n;
    }
    return true;
}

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

    Request req{};

    if (receiveAll(clientSocket, (char*)&req, sizeof(req))) {
        double result = 0;
        double radians = req.num1 * 3.14159265 / 180.0;

        if (strcmp(req.operation, "+") == 0)
            result = req.num1 + req.num2;
        else if (strcmp(req.operation, "-") == 0)
            result = req.num1 - req.num2;
        else if (strcmp(req.operation, "*") == 0)
            result = req.num1 * req.num2;
        else if (strcmp(req.operation, "/") == 0) {
            if (req.num2 == 0) {
                cout << "Error: Division by zero!" << endl;
                result = 0;
            } else {
                result = req.num1 / req.num2;
            }
        }
        else if (strcmp(req.operation, "sin") == 0)
            result = sin(radians);
        else if (strcmp(req.operation, "cos") == 0)
            result = cos(radians);
        else if (strcmp(req.operation, "tan") == 0)
            result = tan(radians);

        cout << "Operation: " << req.operation << endl;
        cout << "Result: " << result << endl;

        sendAll(clientSocket, (char*)&result, sizeof(result));
    }

    closesocket(clientSocket);
    closesocket(serverSocket);
    WSACleanup();

    return 0;
}