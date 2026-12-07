
#include <iostream>
using namespace std;

int main() {
    int choice, frame = 0;

    cout << "ONE BIT ARQ PROTOCOL\n";

    do {
        cout << "\n1. Send Frame";
        cout << "\n2. Receive ACK";
        cout << "\n3. Exit";

        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice) {

            case 1:
                cout << "\nSender: Sending Frame " << frame;
                cout << "\nReceiver: Frame " << frame << " received";
                break;

            case 2:
                cout << "\nSender: ACK received for Frame " << frame;
                frame = 1 - frame;
                cout << "\nNext Frame Number: " << frame;
                break;

            case 3:
                cout << "\nCommunication Ended.";
                break;

            default:
                cout << "\nInvalid Choice!";
        }

    } while (choice != 3);

    return 0;
}

// tcp.port == 5005
