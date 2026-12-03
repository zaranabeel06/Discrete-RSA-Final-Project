#include "rsa.h"
#include <vector>
#include <cctype>

// PARTNER A

//B0
uint64 mul_mod(uint64 a, uint64 b, uint64 m) //Calculates (a times b) mod m without directly multiplying two very large numbers
{                                            // product of 2 large numbers cannot fit in 64 bits
    if (m == 0)                               
    {
        throw std::invalid_argument("invalid modulus");
    }
    //using repeated doubling which replaces large multiplication with smaller additions and modular reductions
    //modular reductiom
    a = a % m; //We reduce both numbers because of the modular arithmetic property
    b = b % m;
    uint64 result = 0; //We start from zero because we are performing repeated addition

    while (b > 0)
    {
        if (b % 2 == 1) //Checking b % 2 tells us whether the rightmost binary digit of b is 1 or 0
        {                //If it is 1, the current value of a contributes to our answer
            result = (result + a) % m;
        }
        a = (a + a) % m; // We double a because each successive binary position represents twice the previous value
        b = b / 2; // dropping last bit of B 
    }

    return result;
}

// B1 
uint64 mod_exp(uint64 b, uint64 n, uint64 m) //fast modular exponentiation
{
    if (m == 0)
    {
        throw std::invalid_argument("invalid modulus");
    }

    uint64 x = 1 % m; //to handle mod 1 since it always gives 0 as an answer
    uint64 power = b % m;

    while (n > 0)
    {
        if (n % 2 == 1)
        {
            x = mul_mod(x, power, m);
        }

        power = mul_mod(power, power, m);
        n = n / 2;
    }

    return x;
}

// B2 
uint64 gcd(uint64 a, uint64 b) //Euclidean algorithm // e and phi
{
    while (b != 0)
    {
        uint64 remainder = a % b;

        a = b;
        b = remainder;
    }

    return a;
}

// B3 
long long extended_gcd(long long a, long long b, long long& s, long long& t) //extended_gcd
{
    std::vector<long long> quotients; //quotients being obtained using euclidean 

    long long r0 = a;
    long long r1 = b;
    while (r1 != 0)
    {
        long long q = r0 / r1;
        quotients.push_back(q);


        long long remainder = r0 % r1;

        r0 = r1; //r0 will containt gcd when the loop will end 
        r1 = remainder; 
    }

    long long g = r0;
    long long x = 1;
    long long y = 0;
    //static to get signed index n int to deal with empty vector 
    for (int i = static_cast<int>(quotients.size()) - 1; i >= 0; i--)
    {
        long long q = quotients[i];
        long long temp = x;

        x = y;
        y = temp - q * y;
    }

    s = x;
    t = y;
    return g;
}

// B4
uint64 mod_inverse(uint64 a, uint64 m) //inverse
{
    if (m == 0)
    {
        throw std::invalid_argument("no inverse");
    }

    long long s, t;

    long long g = extended_gcd(static_cast<long long>(a % m), static_cast<long long>(m), s, t);

    if (g != 1)
    {
        throw std::invalid_argument("no inverse");
    }

    long long r = s % static_cast<long long>(m);

    if (r < 0)
    {
        r = r + static_cast<long long>(m);
    }

    return static_cast<uint64>(r);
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

// B8 largest k with ZZ..Z (k letters) < n, k <= 9
int block_size(uint64 n)
{
    if (25 >= n)
    {
         throw std::invalid_argument("n is too small to hold even one letter");
    }
    int k = 1;
    uint64 z = 25;// "Z" = 25
    while (k < 9 && z * 100 + 25 < n) 
    { 
        z = z * 100 + 25;
        k++;
    }
    return k;
}

// B8 clean letters, pad with 'X', group into blocks, encrypt, zero-pad digits, join by spaces
std::string encrypt_text(const std::string &text, uint64 n, uint64 e)
{
    int k = block_size(n);

    //keep only letters and make them upper case
    std::string clean = "";
    for (char c : text)
    {    
        if (std::isalpha((unsigned char)c))
        {
            clean += (char)std::toupper((unsigned char)c);
        }
    }

    //pad with 'X' until length is a multiple of k
    while (clean.length() % k != 0)
    {
        clean += 'X';
    }
    int width = std::to_string(n).length();//digits per cipher text block
    std::string result = "";

    //one block of k letters at a time
    for (int i = 0; i < clean.length(); i += k) 
    {
        uint64 M = 0;
        for (int j = 0; j < k; j++)
        {
            M = M * 100 + (clean[i + j] - 'A'); 
        }
        uint64 C = encrypt(M, n, e);

        std::string s = std::to_string(C);
        while ((int)s.length() < width)
        {
            s = "0" + s;   // leading zeros
        }
        if (i > 0)
        { 
            result += ' ';
        }// single spaces between blocks
        result += s;
    }
    return result;
}

// B8 -- parse numbers, decrypt, split back into k letters (right to left), join
std::string decrypt_text(const std::string &blocks, uint64 n, uint64 d)
{
    int k = block_size(n);
    std::string result = "";
    uint64 num = 0;
    bool inNumber = false;

    // go one past the end so the last number gets processed too
    for (int i = 0; i <= blocks.length(); i++) 
    {
        bool atEnd = (i == blocks.length());
        if (!atEnd && blocks[i] != ' ') 
        {
            num = num * 10 + (blocks[i] - '0');
            inNumber = true;
        }
        else if (inNumber) 
        {// space or end so number is complete
            uint64 M = decrypt(num, n, d);

            std::string letters(k, 'A');// fill from right to left
            for (int j = k - 1; j >= 0; j--) 
            {
                uint64 v = M % 100;
                if (v > 25)
                {
                     throw std::invalid_argument("wrong key: value above 25");
                }
                letters[j] = (char)('A' + v);
                M = M / 100;
            }
            result += letters;
            num = 0;
            inNumber = false;
        }
    }
    return result;
}