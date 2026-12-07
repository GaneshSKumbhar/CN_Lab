
#include <iostream>
using namespace std;

int main()
{
    int n, w, lost;

    cout << "Enter number of packets: ";
    cin >> n;

    cout << "Enter window size: ";
    cin >> w;

    cout << "Enter lost packet number: ";
    cin >> lost;

    for (int i = 1; i <= n; i += w)
    {
        cout << "\nWindow: ";

        int end = (i + w - 1 < n) ? i + w - 1 : n;

        for (int j = i; j <= end; j++)
            cout << j << " ";

        cout << "\n";

        for (int j = i; j <= end; j++)
        {
            cout << "Sending Packet " << j << endl;

            if (j == lost)
            {
                cout << "Packet " << j << " Lost!" << endl;

                cout << "Go-Back-N: Retransmitting from Packet "
                     << j << endl;

                for (int k = j; k <= end; k++)
                    cout << "Retransmitting Packet " << k << endl;

                break;
            }
            else
            {
                cout << "ACK " << j << " received" << endl;
            }
        }
    }

    cout << "\nTransmission completed.";

    return 0;
}


// tcp.port == 5005