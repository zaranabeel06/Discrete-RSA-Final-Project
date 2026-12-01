#include "rsa.h"
#include <vector>
#include <cctype>

// PARTNER A

// B0 (5 pts) -- (a*b) mod m by repeated doubling
uint64 mul_mod(uint64 a, uint64 b, uint64 m)
{

    return 0;
}

// B1 (8 pts) -- b^n mod m, Rosen Algorithm 5, uses mul_mod
uint64 mod_exp(uint64 b, uint64 n, uint64 m)
{

    return 0;
}

// B2 (3 pts) -- Euclidean algorithm
uint64 gcd(uint64 a, uint64 b)
{

    return 0;
}

// B3 (7 pts) -- g = s*a + t*b ; divide forward, substitute backward
long long extended_gcd(long long a, long long b, long long &s, long long &t)
{

    return 0;
}

// B4 (5 pts) -- inverse of a mod m in [0, m-1]; throw invalid_argument("no inverse")
uint64 mod_inverse(uint64 a, uint64 m)
{

    return 0;
}

// PARTNER B

// B5
bool is_prime(uint64 n)
{
    if (n < 2)
    {
        return false;//0 and 1 are not prime numbers
    }

    for (uint64 d = 2; d <= n / d; d++)
    { 
        if (n % d == 0)
        {  
            return false;
        }
    }
    return true;
}

// B6 validates p, q, e then n = p*q, d = mod_inverse(e, phi)
void generate_keys(uint64 p, uint64 q, uint64 e, uint64 &n, uint64 &d)
{
    if (!is_prime(p) || !is_prime(q))
    {
         throw std::invalid_argument("p and q must be prime");
    }
    if (p == q)
    {
         throw std::invalid_argument("p and q must be different");
    }
    uint64 phi = (p - 1) * (q - 1);
    if (e <= 1 || e >= phi || gcd(e, phi) != 1)
    {
            throw std::invalid_argument("e must satisfy 1 < e < phi and gcd(e, phi) = 1");
    }
    n = p * q;
    d = mod_inverse(e, phi);
}

// B7 (4 pts total for encrypt + decrypt) -- M^e mod n ; throw if M >= n
uint64 encrypt(uint64 M, uint64 n, uint64 e)
{
    if( M >= n )
    {
        throw std::invalid_argument("M must be less than n");
    }
    return mod_exp(M,e,n);
}

// B7 -- C^d mod n ; throw if C >= n
uint64 decrypt(uint64 C, uint64 n, uint64 d)
{
    if( C >= n )
    {
        throw std::invalid_argument("C must be less than n");
    }
    return mod_exp(C,d,n);
}

// B8 (8 pts total for the three below) -- largest k with ZZ..Z (k letters) < n, k <= 9
int block_size(uint64 n)
{

    return 0;
}

// B8 -- clean letters, pad with 'X', group into blocks, encrypt, zero-pad digits, join by spaces
std::string encrypt_text(const std::string &text, uint64 n, uint64 e)
{
    // TODO (Partner B)
    return "";
}

// B8 -- parse numbers, decrypt, split back into k letters (right to left), join
std::string decrypt_text(const std::string &blocks, uint64 n, uint64 d)
{

    return "";
}