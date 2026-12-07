
#include <iostream>
#include <winsock2.h>
#include <cmath>

using namespace std;

int main()
{
    WSADATA wsa;
    SOCKET client;
    sockaddr_in serverAddr;

    int type, operation;
    double num1, num2 = 0, result;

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

    cout << "\n===== TCP CALCULATOR =====";
    cout << "\n1. Arithmetic Calculator";
    cout << "\n2. Trigonometry Calculator";
    cout << "\nEnter Calculator Type: ";
    cin >> type;

    if (type != 1 && type != 2)
    {
        cout << "Invalid Calculator Type!" << endl;
        closesocket(client);
        WSACleanup();
        return 0;
    }

    if (type == 1)
    {
        cout << "\n--- Arithmetic Calculator ---";
        cout << "\n1. Addition";
        cout << "\n2. Subtraction";
        cout << "\n3. Multiplication";
        cout << "\n4. Division";
        cout << "\nEnter Operation: ";
        cin >> operation;

        if (operation < 1 || operation > 4)
        {
            cout << "Invalid Operation!" << endl;
            closesocket(client);
            WSACleanup();
            return 0;
        }

        cout << "Enter First Number: ";
        cin >> num1;

        cout << "Enter Second Number: ";
        cin >> num2;
    }
    else
    {
        cout << "\n--- Trigonometry Calculator ---";
        cout << "\n1. Sin";
        cout << "\n2. Cos";
        cout << "\n3. Tan";
        cout << "\nEnter Operation: ";
        cin >> operation;

        if (operation < 1 || operation > 3)
        {
            cout << "Invalid Operation!" << endl;
            closesocket(client);
            WSACleanup();
            return 0;
        }

        cout << "Enter Angle in Degrees: ";
        cin >> num1;
    }

    // Send data to server
    send(client, (char*)&type, sizeof(type), 0);
    send(client, (char*)&operation, sizeof(operation), 0);
    send(client, (char*)&num1, sizeof(num1), 0);

    if (type == 1)
    {
        send(client, (char*)&num2, sizeof(num2), 0);
    }

    // Receive result from server
    int bytes = recv(client, (char*)&result, sizeof(result), 0);

    if (bytes == sizeof(result))
    {
        cout << "\nResult from Server: " << result << endl;
    }
    else
    {
        cout << "\nFailed to receive result!" << endl;
    }

    // Close connection
    closesocket(client);
    WSACleanup();

    return 0;
}


// tcp.port == 5000