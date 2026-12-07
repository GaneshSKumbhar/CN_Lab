
#include <iostream>
using namespace std;

int main() {
    int data[8], code[8], r = 0;

    cout << "Enter 4 data bits: ";
    for (int i = 1; i <= 4; i++)
        cin >> data[i];

    // Place data bits in Hamming code
    code[3] = data[1];
    code[5] = data[2];
    code[6] = data[3];
    code[7] = data[4];

    // Calculate parity bits (Even Parity)
    code[1] = code[3] ^ code[5] ^ code[7];
    code[2] = code[3] ^ code[6] ^ code[7];
    code[4] = code[5] ^ code[6] ^ code[7];

    cout << "\nGenerated Hamming Code: ";
    for (int i = 1; i <= 7; i++)
        cout << code[i];

    // Simulate an error
    cout << "\n\nEnter position to introduce error (0 for no error): ";
    cin >> r;

    if (r >= 1 && r <= 7)
        code[r] = code[r] ^ 1;

    cout << "Received Code: ";
    for (int i = 1; i <= 7; i++)
        cout << code[i];

    // Error detection
    int p1 = code[1] ^ code[3] ^ code[5] ^ code[7];
    int p2 = code[2] ^ code[3] ^ code[6] ^ code[7];
    int p4 = code[4] ^ code[5] ^ code[6] ^ code[7];

    int error = p1 + (p2 * 2) + (p4 * 4);

    if (error == 0) {
        cout << "\n\nNo error detected!";
    }
    else {
        cout << "\n\nError detected at position: " << error;
        code[error] = code[error] ^ 1;

        cout << "\nCorrected Code: ";
        for (int i = 1; i <= 7; i++)
            cout << code[i];
    }

    cout << endl;
    return 0;
}


// Use these filters for packet capture:
// - tcp – TCP packets
// - udp – UDP packets
// - icmp – Ping packets
// - ip.addr == 192.168.1.10 – Packets for a specific IP