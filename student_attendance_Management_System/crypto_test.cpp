
#include <iostream>
#include <openssl/evp.h>
#include <openssl/rand.h>

using namespace std;

int main()
{
    unsigned char salt[16];
    unsigned char hash[32];

    if (RAND_bytes(salt, sizeof(salt)) != 1)
    {
        cout << "Salt generation failed!" << endl;
        return 1;
    }

    if (PKCS5_PBKDF2_HMAC(
            "testPassword",
            12,
            salt,
            sizeof(salt),
            10000,
            EVP_sha256(),
            sizeof(hash),
            hash) != 1)
    {
        cout << "Password hashing failed!" << endl;
        return 1;
    }

    cout << "OpenSSL password hashing successful!" << endl;
    return 0;
}
