
#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
using namespace std;

int main() {

    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    char input[100];

    cout << "Enter IP address or URL: ";
    cin >> input;

    in_addr addr;
    addr.s_addr = inet_addr(input);

    // IP address to URL
    if (addr.s_addr != INADDR_NONE) {

        hostent *host = gethostbyaddr(
            (char*)&addr, sizeof(addr), AF_INET
        );

        if (host != NULL)
            cout << "URL: " << host->h_name << endl;
        else
            cout << "URL not found" << endl;
    }

    // URL to IP address
    else {

        hostent *host = gethostbyname(input);

        if (host != NULL) {

            in_addr **address =
                (in_addr**)host->h_addr_list;

            cout << "IP Address: "
                 << inet_ntoa(*address[0]) << endl;
        }
        else {
            cout << "IP address not found" << endl;
        }
    }

    WSACleanup();

    return 0;
}
