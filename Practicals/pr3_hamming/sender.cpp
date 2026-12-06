
#include <iostream>
#include <winsock2.h>
#include <string>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    char ch;
    cout << "Enter character: ";
    cin >> ch;

    int value = (unsigned char)ch;
    int n = 7;

    int h[12] = {0};
    int j = 0;

    // Insert 7 ASCII data bits
    for (int i = 1; i <= 11; i++) {
        if (i != 1 && i != 2 && i != 4 && i != 8) {
            h[i] = (value >> (6-j)) & 1;
            j++;
        }
    }

    // Generate parity bits
    for (int p = 1; p <= 8; p *= 2) {
        int parity = 0;

        for (int i = 1; i <= 11; i++) {
            if ((i & p) && i != p)
                parity ^= h[i];
        }

        h[p] = parity;
    }

    string code = "";

    for (int i = 1; i <= 11; i++)
        code += char('0' + h[i]);

    cout << "Hamming Code: " << code << endl;

    // Introduce one-bit error
    h[5] = 1 - h[5];

    string damaged = "";

    for (int i = 1; i <= 11; i++)
        damaged += char('0' + h[i]);

    cout << "Sending: " << damaged << endl;

    // Send using UDP
    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(5000);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    sendto(s, damaged.c_str(), damaged.size(), 0,
           (sockaddr*)&server, sizeof(server));

    cout << "Data sent successfully!\n";

    closesocket(s);
    WSACleanup();

    return 0;
}

//g++ sender.cpp -o sender.exe -lws2_32
// .\sender.exe


// Wireshark
// 1. Open Wireshark.
// 2. Select Npcap Loopback Adapter.
// 3. Start capturing.
// 4. Run both programs.
// 5. Apply this filter:
// udp.port == 5000