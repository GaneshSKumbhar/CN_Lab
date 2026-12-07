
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
    SOCKET server, client;
    sockaddr_in serverAddr, clientAddr;
    int clientSize = sizeof(clientAddr);

    // Initialize Winsock
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        cout << "Winsock initialization failed!" << endl;
        return 1;
    }

    // Create TCP socket
    server = socket(AF_INET, SOCK_STREAM, 0);

    if (server == INVALID_SOCKET) {
        cout << "Socket creation failed!" << endl;
        WSACleanup();
        return 1;
    }

    // Configure server
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    if (bind(server, (sockaddr*)&serverAddr,
             sizeof(serverAddr)) == SOCKET_ERROR) {
        cout << "Bind failed!" << endl;
        closesocket(server);
        WSACleanup();
        return 1;
    }

    // Listen for client
    if (listen(server, 5) == SOCKET_ERROR) {
        cout << "Listen failed!" << endl;
        closesocket(server);
        WSACleanup();
        return 1;
    }

    cout << "================================" << endl;
    cout << "        DNS LOOKUP SERVER" << endl;
    cout << "================================" << endl;
    cout << "Waiting for client..." << endl;

    // Accept client connection
    client = accept(server, (sockaddr*)&clientAddr, &clientSize);

    if (client == INVALID_SOCKET) {
        cout << "Client connection failed!" << endl;
        closesocket(server);
        WSACleanup();
        return 1;
    }

    cout << "\nClient connected successfully!" << endl;

    char buffer[BUFFER_SIZE] = {0};

    // Receive request from client
    int received = recv(client, buffer, BUFFER_SIZE - 1, 0);

    if (received <= 0) {
        cout << "Failed to receive request!" << endl;
        closesocket(client);
        closesocket(server);
        WSACleanup();
        return 1;
    }

    buffer[received] = '\0';

    // Extract choice and input
    int choice = buffer[0];
    string input = buffer + 2;
    string result;

    cout << "Received Input: " << input << endl;

    if (choice == '1') {

        // Forward DNS: Domain name to IP address
        hostent* host = gethostbyname(input.c_str());

        if (host != NULL && host->h_addr_list[0] != NULL) {

            in_addr address;

            memcpy(&address, host->h_addr_list[0],
                   sizeof(address));

            result = "IP Address: ";
            result += inet_ntoa(address);
        }
        else {
            result = "DNS Lookup Failed! Domain not found.";
        }
    }

    else if (choice == '2') {

        // Reverse DNS: IP address to domain name
        in_addr address;

        // Convert IP address into network format
        address.s_addr = inet_addr(input.c_str());

        if (address.s_addr != INADDR_NONE ||
            input == "255.255.255.255") {

            hostent* host = gethostbyaddr(
                (char*)&address,
                sizeof(address),
                AF_INET
            );

            if (host != NULL && host->h_name != NULL) {
                result = "Domain Name: ";
                result += host->h_name;
            }
            else {
                result = "Reverse DNS Lookup Failed!";
            }
        }
        else {
            result = "Invalid IP Address!";
        }
    }

    else {
        result = "Invalid choice!";
    }

    // Send result to client
    send(client, result.c_str(),
         (int)result.length(), 0);

    cout << "Result: " << result << endl;

    // Close sockets
    closesocket(client);
    closesocket(server);
    WSACleanup();

    cout << "\nServer connection closed." << endl;

    return 0;
}
