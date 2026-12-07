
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
    if (argc != 3)
    {
        cout << "Usage: Sender.exe <PeerIP> <PeerPort>\n";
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

    sockaddr_in peer = {};
    peer.sin_family = AF_INET;
    peer.sin_port = htons(stoi(argv[2]));
    peer.sin_addr.s_addr = inet_addr(argv[1]);

    if (peer.sin_addr.s_addr == INADDR_NONE)
    {
        cout << "Invalid IP address!\n";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    string filename;

    cout << "Enter file name: ";
    getline(cin, filename);

    ifstream file(filename, ios::binary);

    if (!file)
    {
        cout << "File not found!\n";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    file.seekg(0, ios::end);
    long long fileSize = file.tellg();
    file.seekg(0, ios::beg);

    size_t pos = filename.find_last_of("\\/");
    string name = (pos == string::npos)
                    ? filename
                    : filename.substr(pos + 1);

    // Send file header
    string header = "FILE:" + name + "|" +
                    to_string(fileSize) + "\n";

    sendto(sock, header.c_str(), (int)header.size(), 0,
           (sockaddr*)&peer, sizeof(peer));

    char buffer[BUFFER_SIZE];

    // Send file contents
    while (file)
    {
        file.read(buffer, BUFFER_SIZE);
        int bytes = (int)file.gcount();

        if (bytes > 0)
        {
            int sent = sendto(sock, buffer, bytes, 0,
                              (sockaddr*)&peer, sizeof(peer));

            if (sent == SOCKET_ERROR || sent != bytes)
            {
                cout << "Sending failed!\n";
                file.close();
                closesocket(sock);
                WSACleanup();
                return 1;
            }
        }
    }

    cout << "\nFile sent successfully!\n";

    file.close();
    closesocket(sock);
    WSACleanup();

    return 0;
}
