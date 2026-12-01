#include "rsa.h"
#include <cassert>

// PARTNER A tests
void test_partner_a() {
    // B0 mul_mod asserts
    // B1 mod_exp asserts
    // B2 gcd asserts
    // B3 extended_gcd asserts (check s, t too)
    // B4 mod_inverse asserts + try/catch for "no inverse" (mod_inverse(2, 6))
}

// PARTNER B tests
void test_partner_b() {
    // B5 is_prime asserts
    // B6 generate_keys asserts + 3 try/catch throw cases
    // B7 encrypt / decrypt asserts (+ throw when M >= n)
    // B8 block_size, encrypt_text, decrypt_text asserts, round trip "DISCRETE"
}

int main() {
    test_partner_a();
    test_partner_b();
    cout << "All tests passed" << endl;
    return 0;
}