
#include <iostream>
#include <winsock2.h>
#include <windows.h>
using namespace std;

SOCKET serverSocket;
sockaddr_in clientAddr;
int clientLen = sizeof(clientAddr);
volatile LONG running = 1;

DWORD WINAPI receiveMessages(LPVOID) {
    char buffer[1024];

    while (InterlockedCompareExchange(&running, 1, 1)) {
        int bytes = recvfrom(serverSocket, buffer, sizeof(buffer) - 1, 0,
                             (sockaddr*)&clientAddr, &clientLen);

        if (bytes == SOCKET_ERROR)
            continue;

        buffer[bytes] = '\0';
        cout << "\nClient: " << buffer << endl;

        if (string(buffer) == "exit") {
            InterlockedExchange(&running, 0);
            break;
        }
    }
    return 0;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    serverSocket = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));

    cout << "Waiting for client..." << endl;

    char firstMessage[1024];
    int bytes = recvfrom(serverSocket, firstMessage, sizeof(firstMessage) - 1, 0,
                         (sockaddr*)&clientAddr, &clientLen);

    if (bytes == SOCKET_ERROR) {
        cout << "Client connection failed!" << endl;
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    cout << "Client connected!" << endl;
    sendto(serverSocket, "Connected to server", 19, 0,
           (sockaddr*)&clientAddr, clientLen);

    DWORD timeout = 1000;
    setsockopt(serverSocket, SOL_SOCKET, SO_RCVTIMEO,
               (char*)&timeout, sizeof(timeout));

    HANDLE receiver = CreateThread(NULL, 0, receiveMessages, NULL, 0, NULL);

    string message;

    while (InterlockedCompareExchange(&running, 1, 1)) {
        getline(cin, message);

        if (!InterlockedCompareExchange(&running, 1, 1))
            break;

        sendto(serverSocket, message.c_str(), message.length(), 0,
               (sockaddr*)&clientAddr, clientLen);

        if (message == "exit") {
            InterlockedExchange(&running, 0);
            break;
        }
    }

    WaitForSingleObject(receiver, INFINITE);
    CloseHandle(receiver);

    closesocket(serverSocket);
    WSACleanup();
    return 0;
}
