
#include <iostream>
#include <winsock2.h>
#include <windows.h>
#include <string>

using namespace std;

SOCKET clientSocket;
HANDLE receiveThread;

DWORD WINAPI receiveMessages(LPVOID arg)
{
    char buffer[1024];
    int bytes;

    while (true)
    {
        bytes = recv(clientSocket, buffer, sizeof(buffer), 0);

        if (bytes <= 0)
            break;

        cout << "\nClient: ";
        cout.write(buffer, bytes);
        cout << "\nYou: " << flush;
    }

    return 0;
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    // Create TCP socket
    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (serverSocket == INVALID_SOCKET)
    {
        cout << "Socket creation failed!";
        WSACleanup();
        return 1;
    }

    // Server address
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(5000);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    // Bind
    if (bind(serverSocket, (sockaddr*)&serverAddr,
             sizeof(serverAddr)) == SOCKET_ERROR)
    {
        cout << "Bind failed!";
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    // Listen
    listen(serverSocket, 1);

    cout << "Server waiting for client...\n";

    // Accept connection
    clientSocket = accept(serverSocket, NULL, NULL);

    if (clientSocket == INVALID_SOCKET)
    {
        cout << "Connection failed!";
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    cout << "Client connected successfully!\n";

    // Create receiving thread
    receiveThread = CreateThread(
        NULL, 0, receiveMessages, NULL, 0, NULL
    );

    if (receiveThread == NULL)
    {
        cout << "Thread creation failed!";
        closesocket(clientSocket);
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    // Send messages
    string message;

    while (true)
    {
        cout << "You: ";

        if (!getline(cin, message))
            break;

        if (message == "exit")
            break;

        message += "\n";

        if (send(clientSocket, message.c_str(),
                 (int)message.length(), 0) == SOCKET_ERROR)
            break;
    }

    // Close connection
    shutdown(clientSocket, SD_BOTH);
    closesocket(clientSocket);

    WaitForSingleObject(receiveThread, INFINITE);
    CloseHandle(receiveThread);

    closesocket(serverSocket);
    WSACleanup();

    cout << "\nChat ended.\n";

    return 0;
}
