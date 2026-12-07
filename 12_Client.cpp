
#include <iostream>
#include <fstream>
#include <cstring>
#include <winsock2.h>

using namespace std;

// Function to send all bytes
bool sendAll(SOCKET sock, const char* data, int length)
{
    int total = 0;

    while (total < length)
    {
        int sent = send(sock, data + total, length - total, 0);

        if (sent == SOCKET_ERROR || sent == 0)
            return false;

        total += sent;
    }

    return true;
}

int main()
{
    WSADATA wsa;
    SOCKET client;
    sockaddr_in serverAddr;

    int choice;
    char filename[100] = {0};
    char buffer[1024];

    // Initialize Winsock
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
    {
        cout << "Winsock Initialization Failed!" << endl;
        return 1;
    }

    // Create TCP socket
    client = socket(AF_INET, SOCK_STREAM, 0);

    if (client == INVALID_SOCKET)
    {
        cout << "Socket Creation Failed!" << endl;
        WSACleanup();
        return 1;
    }

    // Configure server address
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(5000);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    if (connect(client, (sockaddr*)&serverAddr,
                sizeof(serverAddr)) == SOCKET_ERROR)
    {
        cout << "Connection Failed!" << endl;
        closesocket(client);
        WSACleanup();
        return 1;
    }

    cout << "\n===== TCP FILE TRANSFER =====";
    cout << "\n1. Audio File Transfer";
    cout << "\n2. Video File Transfer";
    cout << "\nEnter Choice: ";
    cin >> choice;

    if (choice != 1 && choice != 2)
    {
        cout << "Invalid Choice!" << endl;
        closesocket(client);
        WSACleanup();
        return 1;
    }

    cout << "Enter File Name: ";
    cin >> filename;

    // Open file
    ifstream file(filename, ios::binary);

    if (!file)
    {
        cout << "File Not Found!" << endl;
        closesocket(client);
        WSACleanup();
        return 1;
    }

    // Send choice
    if (!sendAll(client, (char*)&choice, sizeof(choice)))
    {
        cout << "Failed to Send Choice!" << endl;
        file.close();
        closesocket(client);
        WSACleanup();
        return 1;
    }

    // Send filename
    if (!sendAll(client, filename, sizeof(filename)))
    {
        cout << "Failed to Send Filename!" << endl;
        file.close();
        closesocket(client);
        WSACleanup();
        return 1;
    }

    cout << "\nSending File..." << endl;

    // Send file data
    bool success = true;

    while (file.read(buffer, sizeof(buffer)) || file.gcount() > 0)
    {
        int bytes = (int)file.gcount();

        if (!sendAll(client, buffer, bytes))
        {
            success = false;
            break;
        }
    }

    file.close();

    // Signal end of file
    shutdown(client, SD_SEND);

    if (success)
        cout << "File Sent Successfully!" << endl;
    else
        cout << "File Transfer Failed!" << endl;

    // Close connection
    closesocket(client);
    WSACleanup();

    return 0;
}

// tcp.port == 5000