
#include <iostream>
#include <string>
#include <winsock2.h>
#include <windows.h>
#include <process.h>

using namespace std;

#pragma comment(lib, "ws2_32.lib")

SOCKET sock;
bool running = true;

// Receiving function
unsigned __stdcall receiveMessages(void* arg)
{
    char buffer[1024];

    while (running)
    {
        sockaddr_in sender;
        int senderSize = sizeof(sender);

        int bytes = recvfrom(
            sock,
            buffer,
            sizeof(buffer) - 1,
            0,
            (sockaddr*)&sender,
            &senderSize
        );

        if (bytes > 0)
        {
            buffer[bytes] = '\0';

            cout << "\nPeer: " << buffer << endl;
            cout << "You: ";
            cout.flush();
        }
    }

    return 0;
}

int main(int argc, char* argv[])
{
    if (argc != 4)
    {
        cout << "Usage: 19_UDP_Chat.exe "
             << "<LocalPort> <PeerIP> <PeerPort>\n";

        cout << "Example: 19_UDP_Chat.exe "
             << "5000 127.0.0.1 5001\n";

        return 1;
    }

    WSADATA wsa;

    // Initialize Winsock
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
    {
        cout << "Winsock initialization failed!\n";
        return 1;
    }

    // Create UDP socket
    sock = socket(AF_INET, SOCK_DGRAM, 0);

    if (sock == INVALID_SOCKET)
    {
        cout << "Socket creation failed!\n";
        WSACleanup();
        return 1;
    }

    // Set receive timeout
    DWORD timeout = 500;

    setsockopt(
        sock,
        SOL_SOCKET,
        SO_RCVTIMEO,
        (char*)&timeout,
        sizeof(timeout)
    );

    // Local address
    sockaddr_in localAddr = {};

    localAddr.sin_family = AF_INET;
    localAddr.sin_port = htons(stoi(argv[1]));
    localAddr.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    if (bind(
        sock,
        (sockaddr*)&localAddr,
        sizeof(localAddr)) == SOCKET_ERROR)
    {
        cout << "Bind failed! Port may already be in use.\n";

        closesocket(sock);
        WSACleanup();
        return 1;
    }

    // Peer address
    sockaddr_in peerAddr = {};

    peerAddr.sin_family = AF_INET;
    peerAddr.sin_port = htons(stoi(argv[3]));
    peerAddr.sin_addr.s_addr = inet_addr(argv[2]);

    if (peerAddr.sin_addr.s_addr == INADDR_NONE)
    {
        cout << "Invalid Peer IP address!\n";

        closesocket(sock);
        WSACleanup();
        return 1;
    }

    cout << "\nUDP Peer-to-Peer Chat Started!\n";
    cout << "Local Port: " << argv[1] << endl;
    cout << "Peer IP: " << argv[2] << endl;
    cout << "Peer Port: " << argv[3] << endl;
    cout << "Type /quit to exit.\n\n";

    // Create receiving thread
    uintptr_t receiver = _beginthreadex(
        NULL,
        0,
        receiveMessages,
        NULL,
        0,
        NULL
    );

    if (receiver == 0)
    {
        cout << "Thread creation failed!\n";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    // Sending messages
    string message;

    while (running)
    {
        cout << "You: ";

        if (!getline(cin, message))
            break;

        if (message == "/quit")
        {
            running = false;
            break;
        }

        if (message.empty())
            continue;

        int sent = sendto(
            sock,
            message.c_str(),
            (int)message.length(),
            0,
            (sockaddr*)&peerAddr,
            sizeof(peerAddr)
        );

        if (sent == SOCKET_ERROR)
        {
            cout << "Message sending failed!\n";
        }
    }

    // Stop receiving thread
    running = false;

    // Wait for receiving thread
    WaitForSingleObject((HANDLE)receiver, INFINITE);

    CloseHandle((HANDLE)receiver);

    // Close socket
    closesocket(sock);

    // Cleanup Winsock
    WSACleanup();

    cout << "\nChat disconnected successfully!\n";

    return 0;
}


// g++ -std=c++11 19_UDP_Chat.cpp -o 19_UDP_Chat.exe -lws2_32

// .\19_UDP_Chat.exe 5000 127.0.0.1 5001

// .\19_UDP_Chat.exe 5001 127.0.0.1 5000