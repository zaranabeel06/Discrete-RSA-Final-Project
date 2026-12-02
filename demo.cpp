// demo.cpp  (B9, 1.5 pts for demo)  -- PARTNER B
// Build: g++ -std=c++17 -O2 rsa.cpp demo.cpp -o demo
#include "rsa.h"
#include <iostream>
#include <string>
#include <cctype>

int main() {
    uint64 p, q, e, n, d;
    int k;

    //Ask for p q e until generate_keys accepts them
    while (true)
    {
        std::cout << "Enter p q e: ";
        std::cin >> p >> q >> e;
        if (!std::cin)
        {
            if (std::cin.eof())
            {
                return 1;
            }
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Error: please enter three numbers" << std::endl;
            continue;
        }

        try {
            generate_keys(p, q, e, n, d);
            k = block_size(n);
            break;// success
        } catch (const std::invalid_argument &ex) {
            std::cout << "Error: " << ex.what() << std::endl;
        }
    }

    //Print keys and block size
    std::cout << "Public key: n = " << n << ", e = " << e << std::endl;
    std::cout << "Private key: d = " << d << std::endl;
    std::cout << "Block size: " << k << " letters" << std::endl;

    //Read the message
    std::cin.ignore(10000, '\n');
    std::string message;
    std::cout << "Message: ";
    std::getline(std::cin, message);

    //Cleaned message (letters only, upper case, padded with X)
    std::string cleaned = "";
    for (char c : message)
        if (std::isalpha((unsigned char)c))
        {
            cleaned += (char)std::toupper((unsigned char)c);
        }
    while (cleaned.length() % k != 0)
    {
        cleaned += 'X';
    }
    std::cout << "Cleaned: " << cleaned << std::endl;

    //plaintext numbers M, one per block
    std::cout << "Plaintext blocks:";
    for (int i = 0; i < cleaned.length(); i += k) 
    {
        uint64 M = 0;
        for (int j = 0; j < k; j++)
        {
            M = M * 100 + (cleaned[i + j] - 'A');
        }
        std::cout << " " << M;
    }
    std::cout << std::endl;

    std::string cipher = encrypt_text(message, n, e);
    std::cout << "Ciphertext: " << cipher << std::endl;

    //Decrypt
    std::cout << "Decrypted: " << decrypt_text(cipher, n, d) << std::endl;
    return 0;
}