
#include <iostream>
#include <winsock2.h>
#include <windows.h>
#include <string>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

SOCKET clientSocket;

DWORD WINAPI receiveMessages(LPVOID arg)
{
    char buffer[1024];

    while (true)
    {
        int bytes = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);

        if (bytes <= 0)
            break;

        buffer[bytes] = '\0';
        cout << "\nFriend: " << buffer << "\nYou: ";
        cout.flush();
    }

    return 0;
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (clientSocket == INVALID_SOCKET)
    {
        cout << "Socket creation failed!";
        WSACleanup();
        return 1;
    }

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(5000);

    string ip;
    cout << "Enter Server IP (127.0.0.1 for same PC): ";
    cin >> ip;

    serverAddr.sin_addr.s_addr = inet_addr(ip.c_str());

    if (connect(clientSocket, (sockaddr*)&serverAddr,
                sizeof(serverAddr)) == SOCKET_ERROR)
    {
        cout << "Connection failed! Start the server first.";
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    cout << "\nConnected to Server!\n";

    HANDLE receiveThread =
        CreateThread(NULL, 0, receiveMessages, NULL, 0, NULL);

    string message;

    while (true)
    {
        cout << "You: ";
        getline(cin >> ws, message);

        send(clientSocket, message.c_str(),
             (int)message.length(), 0);

        if (message == "exit")
            break;
    }

    shutdown(clientSocket, SD_BOTH);
    closesocket(clientSocket);

    WaitForSingleObject(receiveThread, INFINITE);
    CloseHandle(receiveThread);

    WSACleanup();

    return 0;
}
