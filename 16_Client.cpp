
#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <cstring>

using namespace std;

#pragma comment(lib, "ws2_32.lib")

#define PORT 5000
#define BUFFER_SIZE 1024

int main() {

    WSADATA wsa;
    SOCKET client;
    sockaddr_in serverAddr;

    // Initialize Winsock
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        cout << "Winsock initialization failed!" << endl;
        return 1;
    }

    // Create socket
    client = socket(AF_INET, SOCK_STREAM, 0);

    if (client == INVALID_SOCKET) {
        cout << "Socket creation failed!" << endl;
        WSACleanup();
        return 1;
    }

    // Configure server address
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    if (connect(client, (sockaddr*)&serverAddr,
                sizeof(serverAddr)) == SOCKET_ERROR) {
        cout << "Connection failed!" << endl;
        closesocket(client);
        WSACleanup();
        return 1;
    }

    cout << "Connected to DNS Server!" << endl;

    int choice;
    string input;
    string request;

    cout << "\n========== DNS LOOKUP ==========" << endl;
    cout << "1. Domain Name to IP Address" << endl;
    cout << "2. IP Address to Domain Name" << endl;
    cout << "Enter your choice: ";
    cin >> choice;

    cin.ignore();

    cout << "Enter Domain Name or IP Address: ";
    getline(cin, input);

    // Prepare request
    request = to_string(choice) + " " + input;

    // Send request
    send(client, request.c_str(),
         (int)request.length(), 0);

    // Receive response
    char buffer[BUFFER_SIZE] = {0};

    int received = recv(client, buffer,
                        BUFFER_SIZE - 1, 0);

    if (received > 0) {
        buffer[received] = '\0';

        cout << "\n========== DNS RESULT ==========" << endl;
        cout << buffer << endl;
    }
    else {
        cout << "Failed to receive response!" << endl;
    }

    // Close connection
    closesocket(client);
    WSACleanup();

    return 0;
}
