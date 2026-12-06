
#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    string data, gen = "1101";

    cout << "Enter binary data: ";
    cin >> data;

    // Add 3 zeros
    string temp = data + "000";

    // CRC division using XOR
    for (int i = 0; i < (int)data.size(); i++) {
        if (temp[i] == '1') {
            for (int j = 0; j < 4; j++) {
                temp[i+j] ^= (gen[j] - '0');
            }
        }
    }

    // Get CRC remainder
    string crc = temp.substr(data.size());

    // Create final codeword
    string code = data + crc;

    cout << "CRC: " << crc << endl;
    cout << "Codeword: " << code << endl;

    int choice;
    cout << "Introduce error? (1=Yes, 0=No): ";
    cin >> choice;

    if (choice == 1)
        code[2] = (code[2] == '0') ? '1' : '0';

    cout << "Sending: " << code << endl;

    // UDP socket
    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(5000);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    sendto(s, code.c_str(), code.size(), 0,
           (sockaddr*)&server, sizeof(server));

    cout << "Data sent!\n";

    closesocket(s);
    WSACleanup();

    return 0;
}
