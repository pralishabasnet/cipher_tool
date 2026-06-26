#include <iostream>
#include <string>
#include <cctype>
#include "KeyT.h"
using namespace std;

int main() {
    const string BAR = "********************************************************************************";

    int n = 0;
    if (!(cin >> n)) return 0;
    if (n < 1 || n > 10) return 0;

    KeyT keys[11];
    for (int i = 1; i <= n; ++i) {
        unsigned int s = 1U;
        cin >> s;
        keys[i] = KeyT(s);
    }

    string junk;
    getline(cin, junk);

    string line;
    while (getline(cin, line)) {
        if (line.empty()) continue;

        size_t c1 = line.find(':');
        if (c1 == string::npos) continue;
        size_t c2 = line.find(':', c1 + 1);
        if (c2 == string::npos) continue;

        string streamText = line.substr(0, c1);
        string dirText    = line.substr(c1 + 1, c2 - (c1 + 1));
        string message    = line.substr(c2 + 1);

        int stream = 0;
        for (size_t i = 0; i < streamText.size(); ++i) {
            char ch = streamText[i];
            if (ch >= '0' && ch <= '9') {
                stream = stream * 10 + (ch - '0');
            }
        }
        if (stream < 1 || stream > n) continue;

        char dir = 'E';
        for (size_t i = 0; i < dirText.size(); ++i) {
            unsigned char ch = static_cast<unsigned char>(dirText[i]);
            if (!isspace(ch)) { dir = static_cast<char>(toupper(ch)); break; }
        }
        if (dir != 'E' && dir != 'D') continue;

        string out;
        out.reserve(message.size());
        if (dir == 'E') {
            for (size_t i = 0; i < message.size(); ++i)
                out += keys[stream].Encrypt(message[i]);
        } else {
            for (size_t i = 0; i < message.size(); ++i)
                out += keys[stream].Decrypt(message[i]);
        }

        cout << BAR << "\n";
        cout << "Processing: " << message << "\n";
        cout << "User: " << stream << "\n";                 // <-- was "Stream:"
        cout << "Direction: " << dir << "\n";
        cout << "Encrypted Message: " << out << "\n";        // <-- was "New Message:"
    }

    cout << BAR << "\n";
    cout << "Final Key Report \n";                          // note trailing space

    for (int i = 1; i <= n; ++i) {
        cout << "\tFor key " << i << "\n";
        cout << "\t\tCalls: " << keys[i].Steps() << "\n";    // "Calls" == steps
        cout << "\t\tSeed:  " << keys[i].Seed()  << "\n";    // two spaces after colon
    }

    return 0;
}