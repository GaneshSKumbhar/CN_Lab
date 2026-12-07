
#include <iostream>
#include <fstream>
#include <winsock2.h>
#include <ws2tcpip.h>

using namespace std;

int main()
{
    WSADATA wsa;
    SOCKET client;
    sockaddr_in addr;
    int choice;
    char buffer[1024] = {0};

    // Initialize Winsock
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
    {
        cout << "Winsock Initialization Failed!" << endl;
        return 1;
    }

    // Create socket
    client = socket(AF_INET, SOCK_STREAM, 0);

    if (client == INVALID_SOCKET)
    {
        cout << "Socket Creation Failed!" << endl;
        WSACleanup();
        return 1;
    }

    // Configure server address
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5000);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    if (connect(client, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR)
    {
        cout << "Connection Failed!" << endl;
        closesocket(client);
        WSACleanup();
        return 1;
    }

    cout << "\n1. Say Hello";
    cout << "\n2. File Transfer";
    cout << "\nEnter Choice: ";
    cin >> choice;

    // Send choice to server
    send(client, (char*)&choice, sizeof(choice), 0);

    switch (choice)
    {
        case 1:
        {
            send(client, "Hello Server!", 14, 0);

            int bytes = recv(client, buffer, sizeof(buffer) - 1, 0);

            if (bytes > 0)
            {
                buffer[bytes] = '\0';
                cout << "Server: " << buffer << endl;
            }

            break;
        }

        case 2:
        {
            ifstream file("send.txt", ios::binary);

            if (!file)
            {
                cout << "File Not Found!" << endl;
                shutdown(client, SD_SEND);
                break;
            }

            while (file.read(buffer, sizeof(buffer)) || file.gcount() > 0)
            {
                int total = (int)file.gcount();
                int sent = 0;

                while (sent < total)
                {
                    int result = send(client, buffer + sent, total - sent, 0);

                    if (result == SOCKET_ERROR || result == 0)
                    {
                        cout << "File Transfer Failed!" << endl;
                        break;
                    }

                    sent += result;
                }

                if (sent < total)
                    break;
            }

            file.close();

            shutdown(client, SD_SEND);

            cout << "File Sent Successfully!" << endl;
            break;
        }

        default:
            cout << "Invalid Choice!" << endl;
    }

    // Close socket
    closesocket(client);
    WSACleanup();
    return 0;
}
