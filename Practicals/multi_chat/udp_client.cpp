
#include <iostream>
#include <winsock2.h>
#include <windows.h>
using namespace std;

SOCKET clientSocket;
sockaddr_in serverAddr;
volatile LONG running = 1;

DWORD WINAPI receiveMessages(LPVOID) {
    char buffer[1024];
    int serverLen = sizeof(serverAddr);

    while (InterlockedCompareExchange(&running, 1, 1)) {
        int bytes = recvfrom(clientSocket, buffer, sizeof(buffer) - 1, 0,
                             (sockaddr*)&serverAddr, &serverLen);

        if (bytes == SOCKET_ERROR)
            continue;

        buffer[bytes] = '\0';
        cout << "\nServer: " << buffer << endl;
    }
    return 0;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    clientSocket = socket(AF_INET, SOCK_DGRAM, 0);

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);

    string ip;
    cout << "Enter server IP (127.0.0.1 for same PC): ";
    cin >> ip;
    cin.ignore();

    serverAddr.sin_addr.s_addr = inet_addr(ip.c_str());

    DWORD timeout = 1000;
    setsockopt(clientSocket, SOL_SOCKET, SO_RCVTIMEO,
               (char*)&timeout, sizeof(timeout));

    sendto(clientSocket, "Hello Server", 12, 0,
           (sockaddr*)&serverAddr, sizeof(serverAddr));

    HANDLE receiver = CreateThread(NULL, 0, receiveMessages, NULL, 0, NULL);

    string message;

    while (InterlockedCompareExchange(&running, 1, 1)) {
        getline(cin, message);

        if (!InterlockedCompareExchange(&running, 1, 1))
            break;

        sendto(clientSocket, message.c_str(), message.length(), 0,
               (sockaddr*)&serverAddr, sizeof(serverAddr));

        if (message == "exit") {
            InterlockedExchange(&running, 0);
            break;
        }
    }

    WaitForSingleObject(receiver, INFINITE);
    CloseHandle(receiver);

    closesocket(clientSocket);
    WSACleanup();
    return 0;
}
/*
g++ udp_server.cpp -o udp_server.exe -lws2_32
g++ udp_client.cpp -o udp_client.exe -lws2_32*/
