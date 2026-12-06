
#include <iostream>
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

    char data[100];
    int len = sizeof(client);

    int n = recvfrom(s, data, 99, 0,
                     (sockaddr*)&client, &len);

    if (n == SOCKET_ERROR) {
        cout << "Receive failed\n";
        closesocket(s);
        WSACleanup();
        return 1;
    }

    data[n] = '\0';

    cout << "Received: " << data << endl;

    int error = 0;

    for (int p = 1; p <= n; p *= 2) {
        int parity = 0;

        for (int i = 1; i <= n; i++) {
            if (i & p)
                parity ^= (data[i-1] - '0');
        }

        if (parity)
            error += p;
    }

    if (error > 0 && error <= n) {
        cout << "Error at position: " << error << endl;

        data[error-1] =
            (data[error-1] == '0') ? '1' : '0';

        cout << "Corrected data: " << data << endl;
    }
    else {
        cout << "No error detected\n";
    }

    closesocket(s);
    WSACleanup();

    return 0;
}
//g++ receiver.cpp -o receiver.exe -lws2_32
//.\receiver.exe