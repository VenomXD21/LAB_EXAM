
#include <iostream>
#include <string>
using namespace std;

void unipolar(string b) {
    cout << "\nUnipolar NRZ: ";
    for (char x : b)
        cout << (x == '1' ? "+1 " : "0 ");
}

void polar(string b) {
    cout << "\nPolar NRZ: ";
    for (char x : b)
        cout << (x == '1' ? "+1 " : "-1 ");
}

void nrzL(string b) {
    cout << "\nNRZ-L: ";
    for (char x : b)
        cout << (x == '1' ? "-1 " : "+1 ");
}

void nrzI(string b) {
    int level = 1;
    cout << "\nNRZ-I: ";
    for (char x : b) {
        if (x == '1')
            level = -level;
        cout << level << " ";
    }
}

void bipolar(string b) {
    int level = 1;
    cout << "\nBipolar AMI: ";
    for (char x : b) {
        if (x == '1') {
            cout << level << " ";
            level = -level;
        } else {
            cout << "0 ";
        }
    }
}

void manchester(string b) {
    cout << "\nManchester: ";
    for (char x : b) {
        if (x == '1')
            cout << "L H ";
        else
            cout << "H L ";
    }
}

void diffManchester(string b) {
    int level = 1;
    cout << "\nDifferential Manchester: ";
    for (char x : b) {
        if (x == '0')
            level = -level;

        cout << (level == 1 ? "H " : "L ");
        level = -level;
        cout << (level == 1 ? "H " : "L ");
    }
}

int main() {
    string bits;

    cout << "Enter binary data: ";
    cin >> bits;

    for (char x : bits) {
        if (x != '0' && x != '1') {
            cout << "Invalid binary input!";
            return 0;
        }
    }

    unipolar(bits);
    polar(bits);
    nrzL(bits);
    nrzI(bits);
    bipolar(bits);
    manchester(bits);
    diffManchester(bits);

    cout << endl;
    return 0;
}
