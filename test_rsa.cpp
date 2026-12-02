#include "rsa.h"
#include <cassert>
#include <iostream>

using namespace std;

// PARTNER A tests

void test_partner_a()
{
    // B0 - Modular Multiplication

    assert(mul_mod(7, 8, 5) == 1);
    assert(mul_mod(7, 13, 19) == 15);

    assert(mul_mod(0, 99, 7) == 0);
    assert(mul_mod(99, 0, 7) == 0);
    assert(mul_mod(0, 0, 7) == 0);

    assert(mul_mod(7, 8, 1) == 0);

    assert(mul_mod(17, 3, 5) == 1);
    assert(mul_mod(3, 17, 5) == 1);
    assert(mul_mod(17, 18, 5) == 1);

    uint64 largeM = 9223372036854775783ULL;

    assert(mul_mod(largeM - 1, largeM - 1, largeM) == 1);
    assert(mul_mod(largeM - 1, largeM - 2, largeM) == 2);


    // B1 - Fast Modular Exponentiation

    assert(mod_exp(3, 13, 7) == 3);
    assert(mod_exp(3, 644, 645) == 36);
    assert(mod_exp(5, 117, 19) == 1);
    assert(mod_exp(7, 560, 561) == 1);

    assert(mod_exp(5, 0, 7) == 1);
    assert(mod_exp(5, 10, 1) == 0);
    assert(mod_exp(5, 0, 1) == 0);

    assert(mod_exp(0, 5, 7) == 0);
    assert(mod_exp(10, 3, 7) == 6);

    assert(mod_exp(2, 1000000000ULL, 1000000007ULL)
        == 140625001ULL);

    assert(mod_exp(largeM - 1, 2, largeM) == 1);
    assert(mod_exp(largeM - 1, 3, largeM) == largeM - 1);


    // B2 - Euclidean Algorithm

    assert(gcd(252, 198) == 18);
    assert(gcd(1769, 551) == 29);

    assert(gcd(0, 17) == 17);
    assert(gcd(17, 0) == 17);
    assert(gcd(0, 0) == 0);

    assert(gcd(18, 48) == 6);
    assert(gcd(25, 25) == 25);

    assert(gcd(7, 13) == 1);
    assert(gcd(13, 2436) == 1);

    assert(gcd(1000000000000ULL, 500000000000ULL)
        == 500000000000ULL);


    // B3 - Extended Euclidean Algorithm

    long long s, t, g;

    g = extended_gcd(252, 198, s, t);

    assert(g == 18);
    assert(s == 4 && t == -5);
    assert(s * 252 + t * 198 == g);


    g = extended_gcd(198, 252, s, t);

    assert(g == 18);
    assert(s * 198 + t * 252 == g);


    g = extended_gcd(17, 0, s, t);

    assert(g == 17);
    assert(s == 1 && t == 0);
    assert(s * 17 + t * 0 == g);


    g = extended_gcd(0, 17, s, t);

    assert(g == 17);
    assert(s == 0 && t == 1);
    assert(s * 0 + t * 17 == g);


    g = extended_gcd(25, 25, s, t);

    assert(g == 25);
    assert(s * 25 + t * 25 == g);


    g = extended_gcd(3, 7, s, t);

    assert(g == 1);
    assert(s == -2 && t == 1);
    assert(s * 3 + t * 7 == g);


    g = extended_gcd(7, 3, s, t);

    assert(g == 1);
    assert(s == 1 && t == -2);
    assert(s * 7 + t * 3 == g);


    g = extended_gcd(13, 2436, s, t);

    assert(g == 1);
    assert(s * 13 + t * 2436 == g);


    // B4 - Modular Inverse

    assert(mod_inverse(3, 7) == 5);
    assert(mod_inverse(43, 600) == 307);
    assert(mod_inverse(13, 2436) == 937);

    assert(mod_inverse(10, 7) == 5);
    assert(mod_inverse(8, 7) == 1);
    assert(mod_inverse(1, 17) == 1);

    uint64 inverse = mod_inverse(163, 421);

    assert(inverse < 421);
    assert(mul_mod(163, inverse, 421) == 1);


    // Test when inverse does not exist

    bool threw = false;

    try
    {
        mod_inverse(2, 6);
    }
    catch (const std::invalid_argument& ex)
    {
        threw = true;
        assert(string(ex.what()) == "no inverse");
    }

    assert(threw);


    threw = false;

    try
    {
        mod_inverse(0, 7);
    }
    catch (const std::invalid_argument&)
    {
        threw = true;
    }

    assert(threw);
}


// PARTNER B tests

void test_partner_b()
{
    // B5 - Primality Testing

    assert(is_prime(0) == false);
    assert(is_prime(1) == false);
    assert(is_prime(2) == true);
    assert(is_prime(3) == true);

    assert(is_prime(4) == false);
    assert(is_prime(17) == true);
    assert(is_prime(43) == true);
    assert(is_prime(59) == true);

    assert(is_prime(49) == false);
    assert(is_prime(561) == false);

    assert(is_prime(999999999989ULL) == true);
    assert(is_prime(1000000000000ULL) == false);


    // B6 - RSA Key Generation

    uint64 n, d;

    generate_keys(43, 59, 13, n, d);

    assert(n == 2537);
    assert(d == 937);

    generate_keys(61, 53, 17, n, d);

    assert(n == 3233);
    assert(d == 2753);


    // Invalid p

    bool threw = false;

    try
    {
        generate_keys(4, 59, 13, n, d);
    }
    catch (const std::invalid_argument&)
    {
        threw = true;
    }

    assert(threw);


    // Invalid q

    threw = false;

    try
    {
        generate_keys(43, 49, 13, n, d);
    }
    catch (const std::invalid_argument&)
    {
        threw = true;
    }

    assert(threw);


    // p equals q

    threw = false;

    try
    {
        generate_keys(43, 43, 13, n, d);
    }
    catch (const std::invalid_argument&)
    {
        threw = true;
    }

    assert(threw);


    // e equals zero

    threw = false;

    try
    {
        generate_keys(43, 59, 0, n, d);
    }
    catch (const std::invalid_argument&)
    {
        threw = true;
    }

    assert(threw);


    // e equals one

    threw = false;

    try
    {
        generate_keys(43, 59, 1, n, d);
    }
    catch (const std::invalid_argument&)
    {
        threw = true;
    }

    assert(threw);


    // e equals phi

    threw = false;

    try
    {
        generate_keys(43, 59, 2436, n, d);
    }
    catch (const std::invalid_argument&)
    {
        threw = true;
    }

    assert(threw);


    // e greater than phi

    threw = false;

    try
    {
        generate_keys(43, 59, 2437, n, d);
    }
    catch (const std::invalid_argument&)
    {
        threw = true;
    }

    assert(threw);


    // gcd(e, phi) is not one

    threw = false;

    try
    {
        generate_keys(43, 59, 2, n, d);
    }
    catch (const std::invalid_argument&)
    {
        threw = true;
    }

    assert(threw);


    // B7 - Encryption and Decryption

    generate_keys(43, 59, 13, n, d);

    uint64 e = 13;

    assert(encrypt(1819, n, e) == 2081);
    assert(decrypt(2081, n, d) == 1819);

    assert(encrypt(1415, n, e) == 2182);
    assert(decrypt(2182, n, d) == 1415);


    // Round trip for edge cases

    assert(decrypt(encrypt(0, n, e), n, d) == 0);

    assert(decrypt(encrypt(1, n, e), n, d) == 1);

    assert(decrypt(encrypt(n - 1, n, e), n, d) == n - 1);

    assert(decrypt(encrypt(43, n, e), n, d) == 43);

    assert(decrypt(encrypt(86, n, e), n, d) == 86);

    assert(decrypt(encrypt(59, n, e), n, d) == 59);


    // Invalid plaintext M >= n

    threw = false;

    try
    {
        encrypt(n, n, e);
    }
    catch (const std::invalid_argument&)
    {
        threw = true;
    }

    assert(threw);


    threw = false;

    try
    {
        encrypt(n + 1, n, e);
    }
    catch (const std::invalid_argument&)
    {
        threw = true;
    }

    assert(threw);


    // Invalid ciphertext C >= n

    threw = false;

    try
    {
        decrypt(n, n, d);
    }
    catch (const std::invalid_argument&)
    {
        threw = true;
    }

    assert(threw);


    threw = false;

    try
    {
        decrypt(n + 1, n, d);
    }
    catch (const std::invalid_argument&)
    {
        threw = true;
    }

    assert(threw);


    // B8 - Block Size

    assert(block_size(26) == 1);
    assert(block_size(100) == 1);
    assert(block_size(2525) == 1);
    assert(block_size(2526) == 2);
    assert(block_size(2537) == 2);
    assert(block_size(252525) == 2);
    assert(block_size(252526) == 3);

    assert(block_size(9223372036854775783ULL) == 9);


    // Modulus too small

    threw = false;

    try
    {
        block_size(25);
    }
    catch (const std::invalid_argument&)
    {
        threw = true;
    }

    assert(threw);


    threw = false;

    try
    {
        block_size(0);
    }
    catch (const std::invalid_argument&)
    {
        threw = true;
    }

    assert(threw);


    // B8 - Text Encryption and Decryption

    assert(encrypt_text("STOP", n, e) == "2081 2182");

    assert(decrypt_text("2081 2182", n, d) == "STOP");


    // Lowercase letters, spaces and punctuation

    assert(encrypt_text("s T!o P123", n, e)
        == "2081 2182");


    // X padding

    assert(decrypt_text(encrypt_text("ABC", n, e), n, d)
        == "ABCX");

    assert(decrypt_text(encrypt_text("A", n, e), n, d)
        == "AX");


    // Leading zeros

    assert(encrypt_text("AA", n, e) == "0000");
    assert(encrypt_text("AB", n, e) == "0001");

    assert(decrypt_text("0000", n, d) == "AA");
    assert(decrypt_text("0001", n, d) == "AB");


    // Empty input

    assert(encrypt_text("", n, e) == "");
    assert(decrypt_text("", n, d) == "");

    assert(encrypt_text("123!?", n, e) == "");


    // Round trip for DISCRETE

    string message = "DISCRETE";

    string ciphertext = encrypt_text(message, n, e);

    string recovered = decrypt_text(ciphertext, n, d);

    assert(recovered == message);


    // Invalid decoded letter value above 25

    threw = false;

    try
    {
        decrypt_text("0026", n, 1);
    }
    catch (const std::invalid_argument&)
    {
        threw = true;
    }

    assert(threw);
}


int main()
{
    test_partner_a();

    test_partner_b();

    cout << "All tests passed" << endl;

    return 0;
}