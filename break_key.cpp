// break_key.cpp  (B10, 7 pts)  -- PARTNER B
// Build: g++ -std=c++17 -O2 rsa.cpp break_key.cpp -o break_key
#include "rsa.h"
#include <iostream>
#include <string>

int main() {
    long long n = 1000036000099LL;
    long long e = 65537LL;
    std::string ciphertext = "0614157364221 0502078796304 0031583460315";

    // TODO (B) 1. Factor n by trial division (2, 3, 4, ...) -> p, q = n / p
    // TODO (B) 2. phi = (p-1)(q-1); d = mod_inverse(e, phi)
    // TODO (B) 3. message = decrypt_text(ciphertext, n, d)
    // TODO (B) 4. Print p, q, d and the message; paste the output into README
    (void)n; (void)e; (void)ciphertext;
    return 0;
}

