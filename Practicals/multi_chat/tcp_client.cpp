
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
        cout << "\nServer: " << buffer << endl;
    }
    return 0;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);

    string ip;
    cout << "Enter server IP (127.0.0.1 for same PC): ";
    cin >> ip;
    cin.ignore();

    serverAddr.sin_addr.s_addr = inet_addr(ip.c_str());

    if (connect(clientSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        cout << "Connection failed!" << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    cout << "Connected to server!" << endl;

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

    WSACleanup();
    return 0;
}
/*g++ tcp_server.cpp -o tcp_server.exe -lws2_32
g++ tcp_client.cpp -o tcp_client.exe -lws2_32*/