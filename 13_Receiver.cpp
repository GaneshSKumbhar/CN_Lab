#include <iostream>
#include <fstream>
#include <string>
#include <winsock2.h>
#include <windows.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

#define BUFFER_SIZE 1024

int main(int argc, char* argv[])
{
    if (argc != 2)
    {
        cout << "Usage: Receiver.exe <LocalPort>\n";
        return 1;
    }

    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, 0);

    if (sock == INVALID_SOCKET)
    {
        cout << "Socket creation failed!\n";
        WSACleanup();
        return 1;
    }

    // Configure receiver address
    sockaddr_in local = {};
    local.sin_family = AF_INET;
    local.sin_port = htons(stoi(argv[1]));
    local.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    if (bind(sock, (sockaddr*)&local, sizeof(local))
        == SOCKET_ERROR)
    {
        cout << "Bind failed!\n";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    cout << "UDP File Receiver Started!\n";
    cout << "Waiting for file...\n";

    char buffer[BUFFER_SIZE];

    sockaddr_in sender;
    int senderSize = sizeof(sender);

    // Receive file header
    int bytes = recvfrom(sock, buffer, BUFFER_SIZE, 0,
                         (sockaddr*)&sender, &senderSize);

    if (bytes <= 0)
    {
        cout << "Header receiving failed!\n";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    string header(buffer, bytes);

    if (header.substr(0, 5) != "FILE:")
    {
        cout << "Invalid file header!\n";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    size_t pos = header.find('\n');

    if (pos == string::npos)
    {
        cout << "Invalid header format!\n";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    string details = header.substr(5, pos - 5);

    size_t separator = details.find('|');

    if (separator == string::npos)
    {
        cout << "Invalid file details!\n";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    string filename = details.substr(0, separator);
    long long fileSize = stoll(details.substr(separator + 1));

    // Save received file
    ofstream file("received_" + filename, ios::binary);

    if (!file)
    {
        cout << "File creation failed!\n";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    cout << "Receiving file: " << filename << endl;

    // Receive initial data in header packet
    long long received = bytes - pos - 1;

    if (received > 0)
    {
        file.write(buffer + pos + 1, (streamsize)received);
    }

    // Receive remaining file data
    while (received < fileSize)
    {
        bytes = recvfrom(sock, buffer, BUFFER_SIZE, 0,
                         (sockaddr*)&sender, &senderSize);

        if (bytes <= 0)
        {
            cout << "Receiving failed!\n";
            file.close();
            closesocket(sock);
            WSACleanup();
            return 1;
        }

        file.write(buffer, bytes);
        received += bytes;
    }

    file.close();

    cout << "\nFile received successfully!\n";
    cout << "Saved as: received_" << filename << endl;
    cout << "File size: " << received << " bytes\n";

    closesocket(sock);
    WSACleanup();

    return 0;
}


// g++ -std=c++11 19_Sender.cpp -o 19_Sender.exe -lws2_32

// g++ -std=c++11 19_Receiver.cpp -o 19_Receiver.exe -lws2_32

// udp.port == 5001

// .\13_Receiver.exe 5001

// .\13_Sender.exe 127.0.0.1 5001