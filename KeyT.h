#pragma once
#include <iostream>

class KeyT{
    public:

        KeyT();
        KeyT(unsigned int seed);

        char Encrypt(char c);
        char Decrypt(char c);

        unsigned int Seed() const;
        int Steps() const;

    private:
        char EncryptOrDecrypt(char letter,char mode);
        unsigned int seed;
        int steps;
};
std::ostream& operator << (std::ostream & s, const KeyT  & other);


