
#include <iostream>
#include <string>
using namespace std;

int main() {
    string data;
    int choice;

    cout << "Enter binary data (0 and 1): ";
    cin >> data;

    cout << "\n--- Line Encoding Techniques ---";
    cout << "\n1. Unipolar NRZ";
    cout << "\n2. Polar NRZ";
    cout << "\n3. NRZ Inverted (NRZ-I)";
    cout << "\n4. Bipolar Encoding";
    cout << "\n5. Manchester Encoding";
    cout << "\n6. Differential Manchester Encoding";

    cout << "\nEnter your choice: ";
    cin >> choice;

    int last = 1;

    cout << "\nEncoded Signal: ";

    switch (choice) {

        case 1: // Unipolar NRZ
            for (char bit : data)
                cout << (bit == '1' ? "+V " : "0 ");
            break;

        case 2: // Polar NRZ
            for (char bit : data)
                cout << (bit == '1' ? "+V " : "-V ");
            break;

        case 3: // NRZ Inverted
            for (char bit : data) {
                if (bit == '1')
                    last = -last;
                cout << (last == 1 ? "+V " : "-V ");
            }
            break;

        case 4: // Bipolar AMI
            last = -1;
            for (char bit : data) {
                if (bit == '0')
                    cout << "0 ";
                else {
                    last = -last;
                    cout << (last == 1 ? "+V " : "-V ");
                }
            }
            break;

        case 5: // Manchester
            for (char bit : data) {
                if (bit == '1')
                    cout << "-V +V ";
                else
                    cout << "+V -V ";
            }
            break;

        case 6: // Differential Manchester
            last = 1;
            for (char bit : data) {
                if (bit == '0')
                    last = -last;

                cout << (last == 1 ? "+V " : "-V ");
                last = -last;
                cout << (last == 1 ? "+V " : "-V ");
            }
            break;

        default:
            cout << "Invalid choice!";
    }

    cout << endl;
    return 0;
}
