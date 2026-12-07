
#include <iostream>
#include <fstream>
#include <winsock2.h>
#include <ws2tcpip.h>

using namespace std;

#pragma comment(lib, "ws2_32.lib")

#define PORT 5000
#define BUFFER_SIZE 1024

// Receive the exact number of bytes
bool recvAll(SOCKET sock, char* buffer, int length) {
    int totalReceived = 0;

    while (totalReceived < length) {
        int bytes = recv(
            sock,
            buffer + totalReceived,
            length - totalReceived,
            0
        );

        if (bytes <= 0) {
            return false;
        }

        totalReceived += bytes;
    }

    return true;
}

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

    // Create socket
    server = socket(AF_INET, SOCK_STREAM, 0);

    if (server == INVALID_SOCKET) {
        cout << "Socket creation failed!" << endl;
        WSACleanup();
        return 1;
    }

    // Configure server address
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

    cout << "==================================" << endl;
    cout << "   AUDIO / VIDEO FILE SERVER" << endl;
    cout << "==================================" << endl;
    cout << "Server is waiting for connection..." << endl;

    // Accept client connection
    client = accept(server, (sockaddr*)&clientAddr, &clientSize);

    if (client == INVALID_SOCKET) {
        cout << "Client connection failed!" << endl;
        closesocket(server);
        WSACleanup();
        return 1;
    }

    cout << "\nClient connected successfully!" << endl;

    // Receive file type
    int choice;

    if (!recvAll(client, (char*)&choice, sizeof(choice))) {
        cout << "Failed to receive file type!" << endl;
        closesocket(client);
        closesocket(server);
        WSACleanup();
        return 1;
    }

    // Receive filename
    char filename[100] = {0};

    if (!recvAll(client, filename, sizeof(filename))) {
        cout << "Failed to receive filename!" << endl;
        closesocket(client);
        closesocket(server);
        WSACleanup();
        return 1;
    }

    filename[99] = '\0';

    cout << "File Type: "
         << (choice == 1 ? "Audio" :
             choice == 2 ? "Video" : "Unknown")
         << endl;

    cout << "Received Filename: " << filename << endl;

    // Select output file
    const char* outputFile;

    if (choice == 1) {
        outputFile = "received_audio.mp3";
    }
    else if (choice == 2) {
        outputFile = "received_video.mp4";
    }
    else {
        cout << "Invalid file type!" << endl;
        closesocket(client);
        closesocket(server);
        WSACleanup();
        return 1;
    }

    // Open output file in binary mode
    ofstream file(outputFile, ios::binary);

    if (!file.is_open()) {
        cout << "Unable to create output file!" << endl;
        closesocket(client);
        closesocket(server);
        WSACleanup();
        return 1;
    }

    // Receive file data
    char buffer[BUFFER_SIZE];
    int bytesReceived;
    long long totalBytes = 0;

    cout << "\nReceiving file..." << endl;

    while ((bytesReceived = recv(
                client, buffer, BUFFER_SIZE, 0)) > 0) {

        file.write(buffer, bytesReceived);
        totalBytes += bytesReceived;
    }

    file.close();

    if (bytesReceived == SOCKET_ERROR) {
        cout << "Error occurred while receiving file!" << endl;
    }
    else {
        cout << "\nFile received successfully!" << endl;
        cout << "Saved As: " << outputFile << endl;
        cout << "Total Bytes Received: "
             << totalBytes << endl;
    }

    // Close sockets
    closesocket(client);
    closesocket(server);
    WSACleanup();

    cout << "\nServer connection closed." << endl;

    return 0;
}
