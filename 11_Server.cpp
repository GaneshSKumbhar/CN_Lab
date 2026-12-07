
#include <iostream>
#include <cmath>
#include <winsock2.h>

using namespace std;

int main()
{
    WSADATA wsa;
    SOCKET server, client;
    sockaddr_in serverAddr, clientAddr;
    int clientSize = sizeof(clientAddr);

    // Initialize Winsock
    WSAStartup(MAKEWORD(2, 2), &wsa);

    // Create socket
    server = socket(AF_INET, SOCK_STREAM, 0);

    // Configure server address
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(5000);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    bind(server, (sockaddr*)&serverAddr, sizeof(serverAddr));

    // Listen for client
    listen(server, 5);

    cout << "Server Waiting for Client..." << endl;

    // Accept client connection
    client = accept(server, (sockaddr*)&clientAddr, &clientSize);

    cout << "Client Connected!" << endl;

    int type, operation;
    double num1, num2, result = 0;

    // Receive calculator type
    recv(client, (char*)&type, sizeof(type), 0);

    // Receive operation
    recv(client, (char*)&operation, sizeof(operation), 0);

    // Receive first number
    recv(client, (char*)&num1, sizeof(num1), 0);

    if (type == 1)
    {
        // Arithmetic Calculator
        recv(client, (char*)&num2, sizeof(num2), 0);

        switch (operation)
        {
            case 1:
                result = num1 + num2;
                break;

            case 2:
                result = num1 - num2;
                break;

            case 3:
                result = num1 * num2;
                break;

            case 4:
                if (num2 != 0)
                    result = num1 / num2;
                else
                    cout << "Division by Zero!" << endl;
                break;

            default:
                cout << "Invalid Operation!" << endl;
                break;
        }
    }
    else if (type == 2)
    {
        // Trigonometry Calculator
        double angle = num1 * 3.141592653589793 / 180.0;

        switch (operation)
        {
            case 1:
                result = sin(angle);
                break;

            case 2:
                result = cos(angle);
                break;

            case 3:
                result = tan(angle);
                break;

            default:
                cout << "Invalid Operation!" << endl;
                break;
        }
    }

    // Send result to client
    send(client, (char*)&result, sizeof(result), 0);

    cout << "Calculation Completed!" << endl;
    cout << "Result: " << result << endl;

    // Close sockets
    closesocket(client);
    closesocket(server);
    WSACleanup();

    return 0;
}
