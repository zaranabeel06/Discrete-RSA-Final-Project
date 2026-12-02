// break_key.cpp  (B10, 7 pts)  -- PARTNER B
// Build: g++ -std=c++17 -O2 rsa.cpp break_key.cpp -o break_key
#include "rsa.h"
#include <iostream>
#include <string>

int main() {
    uint64 n = 1000036000099;
    uint64 e = 65537;
    std::string ciphertext = "0614157364221 0502078796304 0031583460315";

    //Factor n by trial division: first divisor found is p
    uint64 p = 2;
    while (n % p != 0)
    {
        p++;
    }
    uint64 q = n / p;

    //phi and private key
    uint64 phi = (p - 1) * (q - 1);
    uint64 d = mod_inverse(e, phi);

    //Decrypt
    std::string message = decrypt_text(ciphertext, n, d);

    //Print
    std::cout << "p = " << p << std::endl;
    std::cout << "q = " << q << std::endl;
    std::cout << "private key d = " << d << std::endl;
    std::cout << "message = " << message << std::endl;
    return 0;
}