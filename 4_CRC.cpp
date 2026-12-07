
#include <iostream>
#include <string>
using namespace std;

string divideCRC(string data, string key) {
    string temp = data;

    for (int i = 0; i <= (int)data.length() - (int)key.length(); i++) {
        if (temp[i] == '1') {
            for (int j = 0; j < key.length(); j++) {
                temp[i + j] =
                    (temp[i + j] == key[j]) ? '0' : '1';
            }
        }
    }

    return temp.substr(data.length() - key.length() + 1);
}

int main() {
    string data, key, appended, crc, received;

    cout << "Enter data bits: ";
    cin >> data;

    cout << "Enter generator bits: ";
    cin >> key;

    appended = data + string(key.length() - 1, '0');

    crc = divideCRC(appended, key);

    string codeword = data + crc;

    cout << "\nCRC: " << crc;
    cout << "\nTransmitted Codeword: " << codeword;

    cout << "\n\nEnter received codeword: ";
    cin >> received;

    string remainder = divideCRC(received, key);

    if (remainder.find('1') == string::npos)
        cout << "\nNo error detected!";
    else
        cout << "\nError detected!";

    return 0;
}


// tcp.port == 5005	Filter TCP port 5005
// udp.port == 5005	Filter UDP port 5005
