
#include <iostream>
#include <fstream>
#include <winsock2.h>
using namespace std;

int main()
{
    WSADATA wsa;
    SOCKET server, client;
    sockaddr_in addr;
    int choice;
    char buffer[1024] = {0};

    WSAStartup(MAKEWORD(2,2), &wsa);

    server = socket(AF_INET, SOCK_STREAM, 0);

    addr.sin_family = AF_INET;
    addr.sin_port = htons(5000);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (sockaddr*)&addr, sizeof(addr));
    listen(server, 1);

    cout << "Server Waiting for Client..." << endl;

    client = accept(server, NULL, NULL);

    recv(client, (char*)&choice, sizeof(choice), 0);

    switch(choice)
    {
        case 1:
            recv(client, buffer, sizeof(buffer), 0);
            cout << "Client: " << buffer << endl;

            send(client, "Hello Client!", 14, 0);
            break;

        case 2:
        {
            ofstream file("received.txt", ios::binary);

            int bytes;
            while((bytes = recv(client, buffer, sizeof(buffer), 0)) > 0)
            {
                file.write(buffer, bytes);
            }

            file.close();

            cout << "File Received Successfully!" << endl;
            break;
        }

        default:
            cout << "Invalid Choice!" << endl;
    }

    closesocket(client);
    closesocket(server);
    WSACleanup();

    return 0;
}

// tcp.port == 5000