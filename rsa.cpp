// rsa.cpp  --  implementation
// Rules: only + - * / % on integers. No __int128, pow, GMP, Boost, OpenSSL.
// Errors: throw std::invalid_argument("short message").
// Each partner edits ONLY their own section to avoid merge conflicts.
#include "rsa.h"
#include <cctype>

// ====================================================================
//                            PARTNER A
//            (B0 - B4: core arithmetic, no dependencies)
// ====================================================================

// B0 (5 pts) -- (a*b) mod m by repeated doubling
long long mul_mod(long long a, long long b, long long m) {
    // TODO (Partner A)
    return 0;
}

// B1 (8 pts) -- b^n mod m, Rosen Algorithm 5, uses mul_mod
long long mod_exp(long long b, long long n, long long m) {
    // TODO (Partner A)
    return 0;
}

// B2 (3 pts) -- Euclidean algorithm
long long gcd(long long a, long long b) {
    // TODO (Partner A)
    return 0;
}

// B3 (7 pts) -- g = s*a + t*b ; divide forward, substitute backward
long long extended_gcd(long long a, long long b, long long& s, long long& t) {
    // TODO (Partner A)
    return 0;
}

// B4 (5 pts) -- inverse of a mod m in [0, m-1]; throw invalid_argument("no inverse")
long long mod_inverse(long long a, long long m) {
    // TODO (Partner A)
    return 0;
}

// ====================================================================
//                            PARTNER B
//   (B5 - B8: keys, encryption, text; uses A's functions once ready)
// ====================================================================

// B5 (3 pts) -- trial division, loop: for (long long d = 2; d <= n / d; d++)
bool is_prime(long long n) {
    // TODO (Partner B)
    return false;
}

// B6 (7 pts) -- validate p, q, e then n = p*q, d = mod_inverse(e, phi)
void generate_keys(long long p, long long q, long long e, long long& n, long long& d) {
    // TODO (Partner B)

}

// B7 (4 pts total for encrypt + decrypt) -- M^e mod n ; throw if M >= n
long long encrypt(long long M, long long n, long long e) {
    // TODO (Partner B)
    return 0;
}

// B7 -- C^d mod n ; throw if C >= n
long long decrypt(long long C, long long n, long long d) {
    // TODO (Partner B)
    return 0;
}

// B8 (8 pts total for the three below) -- largest k with ZZ..Z (k letters) < n, k <= 9
int block_size(long long n) {
    // TODO (Partner B)
    return 0;
}

// B8 -- clean letters, pad with 'X', group into blocks, encrypt, zero-pad digits, join by spaces
std::string encrypt_text(const std::string& text, long long n, long long e) {
    // TODO (Partner B)
    return "";
}

// B8 -- parse numbers, decrypt, split back into k letters (right to left), join
std::string decrypt_text(const std::string& blocks, long long n, long long d) {
    // TODO (Partner B)
    return "";
}