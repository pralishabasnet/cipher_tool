#include <iostream>
#include <string>
#include "KeyT.h"
using namespace std;

int main() {
    KeyT key1(1234);
    KeyT key2(1234);

    string message = "Hello World!";
    string encrypted = "";
    string decrypted = "";

    for (char c : message) {
        encrypted += key1.Encrypt(c);
    }


    for (char c : encrypted) {
        decrypted += key2.Decrypt(c);
    }

    cout << "Original:  " << message << endl;
    cout << "Encrypted: " << encrypted << endl;
    cout << "Decrypted: " << decrypted << endl;

    cout << key1 << endl;
    cout << key2 << endl;

    return 0;
}
