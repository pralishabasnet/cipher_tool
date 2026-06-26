#include <iostream>
#include <cctype>      
#include "KeyT.h"
using namespace std;

KeyT::KeyT() {
    seed = 1;
    steps = 0;
}

KeyT::KeyT(unsigned int seedValue) {
    seed = seedValue;
    steps = 0;
}

char KeyT::Encrypt(char c) {
    return EncryptOrDecrypt(c, 'E');
}

char KeyT::Decrypt(char c) {
    return EncryptOrDecrypt(c, 'D');
}

unsigned int KeyT::Seed() const {
    return seed;
}

int KeyT::Steps() const {
    return steps;
}

char KeyT::EncryptOrDecrypt(char letter, char mode) {
    if (!isalpha(letter)) {
        return letter;
    }

    int randomValue = rand_r(&seed);
    int shift = randomValue % 26;

    if (mode == 'D' || mode == 'd') {
        shift = -shift;
    }

    char base;
    if (isupper(letter)) {
        base = 'A';
    } else {
        base = 'a';
    }

    int position = letter - base;

    position = position + shift;
    if (position < 0) position += 26;
    if (position >= 26) position -= 26;

    steps = steps + 1;

    return static_cast<char>(base + position);
}

ostream& operator<<(ostream& s, const KeyT& other) {
    s << "Seed: " << other.Seed() << " Steps: " << other.Steps();
    return s;
}