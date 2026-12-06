
#include <iostream>
#include <winsock2.h>
#include <windows.h>
using namespace std;

SOCKET clientSocket;
volatile LONG running = 1;

DWORD WINAPI receiveMessages(LPVOID) {
    char buffer[1024];

    while (InterlockedCompareExchange(&running, 1, 1)) {
        int bytes = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);

        if (bytes <= 0) {
            InterlockedExchange(&running, 0);
            break;
        }

        buffer[bytes] = '\0';
        cout << "\nClient: " << buffer << endl;
    }
    return 0;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));
    listen(serverSocket, 1);

    cout << "Waiting for client..." << endl;

    clientSocket = accept(serverSocket, NULL, NULL);
    cout << "Client connected!" << endl;

    HANDLE receiver = CreateThread(NULL, 0, receiveMessages, NULL, 0, NULL);

    string message;

    while (InterlockedCompareExchange(&running, 1, 1)) {
        getline(cin, message);

        if (!InterlockedCompareExchange(&running, 1, 1))
            break;

        send(clientSocket, message.c_str(), message.length(), 0);

        if (message == "exit") {
            InterlockedExchange(&running, 0);
            break;
        }
    }

    shutdown(clientSocket, SD_BOTH);
    WaitForSingleObject(receiver, INFINITE);

    CloseHandle(receiver);
    closesocket(clientSocket);
    closesocket(serverSocket);

    WSACleanup();
    return 0;
}
