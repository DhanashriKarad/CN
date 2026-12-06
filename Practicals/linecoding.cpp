
#include <iostream>
#include <string>
using namespace std;

int main() {

    string s;

    cout << "Enter the data: ";
    cin >> s;

    // Validate binary input
    for (char bit : s) {
        if (bit != '0' && bit != '1') {
            cout << "Enter binary data only!";
            return 0;
        }
    }

    // Unipolar NRZ
    cout << "\nUnipolar NRZ:";
    for (char c : s) {
        if (c == '0')
            cout << " 0V";
        else
            cout << " +V";
    }

    // Polar NRZ
    cout << "\n\nPolar NRZ:";
    for (char c : s) {
        if (c == '0')
            cout << " -V";
        else
            cout << " +V";
    }

    // NRZ-I Encoding
    cout << "\n\nNRZ-I Encoding:";
    int level = -1;

    for (char c : s) {
        if (c == '1')
            level = -level;

        if (level == 1)
            cout << " +V";
        else
            cout << " -V";
    }

    // Bipolar AMI Encoding
    cout << "\n\nBipolar AMI Encoding:";
    int polarity = 1;

    for (char c : s) {
        if (c == '0') {
            cout << " 0V";
        }
        else {
            if (polarity == 1)
                cout << " +V";
            else
                cout << " -V";

            polarity = -polarity;
        }
    }

    // Manchester Encoding
    cout << "\n\nManchester Encoding:";
    for (char c : s) {
        if (c == '1')
            cout << " L-H";
        else
            cout << " H-L";
    }

    // Differential Manchester Encoding
    cout << "\n\nDifferential Manchester Encoding:";
    level = 1;  // Initial level HIGH

    for (char c : s) {

        // Beginning transition for 0
        if (c == '0')
            level = -level;

        // First half
        if (level == 1)
            cout << " H-";
        else
            cout << " L-";

        // Middle transition
        level = -level;

        // Second half
        if (level == 1)
            cout << "H";
        else
            cout << "L";
    }

    cout << endl;

    return 0;
}
