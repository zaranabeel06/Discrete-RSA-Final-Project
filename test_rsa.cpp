
// test_rsa.cpp  (B9, 1.5 pts for tests)
// Build: g++ -std=c++17 -O2 rsa.cpp test_rsa.cpp -o test_rsa
// Run:   ./test_rsa
// Partner A assembles main(); each partner writes the asserts for THEIR OWN functions.
#include "rsa.h"
#include <cassert>
#include <iostream>

// ---------------------- PARTNER A tests ----------------------
void test_partner_a() {
    // TODO (A): B0 mul_mod asserts
    // TODO (A): B1 mod_exp asserts
    // TODO (A): B2 gcd asserts
    // TODO (A): B3 extended_gcd asserts (check s, t too)
    // TODO (A): B4 mod_inverse asserts + try/catch for "no inverse" (mod_inverse(2, 6))
}

// ---------------------- PARTNER B tests ----------------------
void test_partner_b() {
    // TODO (B): B5 is_prime asserts
    // TODO (B): B6 generate_keys asserts + 3 try/catch throw cases
    // TODO (B): B7 encrypt / decrypt asserts (+ throw when M >= n)
    // TODO (B): B8 block_size, encrypt_text, decrypt_text asserts, round trip "DISCRETE"
}

int main() {
    test_partner_a();
    test_partner_b();
    std::cout << "All tests passed" << std::endl;
    return 0;
}