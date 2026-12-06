
#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in server{}, client{};
    server.sin_family = AF_INET;
    server.sin_port = htons(5000);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&server, sizeof(server));

    cout << "Waiting for data...\n";

    char buffer[100];
    int len = sizeof(client);

    int n = recvfrom(s, buffer, 99, 0,
                     (sockaddr*)&client, &len);

    if (n == SOCKET_ERROR) {
        cout << "Receive failed\n";
        closesocket(s);
        WSACleanup();
        return 1;
    }

    buffer[n] = '\0';
    string code = buffer;
    string gen = "1101";

    cout << "Received: " << code << endl;

    // CRC division using XOR
    for (int i = 0; i <= (int)code.size() - 4; i++) {
        if (code[i] == '1') {
            for (int j = 0; j < 4; j++) {
                code[i+j] ^= (gen[j] - '0');
            }
        }
    }

    string crc = code.substr(code.size() - 3);

    cout << "Remainder: " << crc << endl;

    if (crc == "000")
        cout << "No error detected!";
    else
        cout << "Error detected!";

    closesocket(s);
    WSACleanup();

    return 0;
}

//g++ receiver.cpp -o receiver.exe -lws2_32

