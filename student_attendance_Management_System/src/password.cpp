
#include "../include/Password.h"
#include <windows.h>
#include <bcrypt.h>
#include <sstream>
#include <iomanip>
#include <vector>

#pragma comment(lib, "bcrypt.lib")

using namespace std;

const ULONG ITERATIONS = 600000;
const ULONG SALT_SIZE = 16;
const ULONG HASH_SIZE = 32;

string toHex(const unsigned char* data, ULONG length)
{
    stringstream ss;

    for (ULONG i = 0; i < length; i++)
    {
        ss << hex << setw(2) << setfill('0')
           << static_cast<int>(data[i]);
    }

    return ss.str();
}

bool fromHex(const string& hexString, vector<unsigned char>& output)
{
    if (hexString.size() % 2 != 0)
        return false;

    output.clear();

    for (size_t i = 0; i < hexString.size(); i += 2)
    {
        try
        {
            unsigned int value = stoul(hexString.substr(i, 2), nullptr, 16);
            output.push_back(static_cast<unsigned char>(value));
        }
        catch (...)
        {
            return false;
        }
    }

    return true;
}

bool deriveHash(
    const string& password,
    const unsigned char* salt,
    ULONG saltLength,
    ULONG iterations,
    unsigned char* output)
{
    BCRYPT_ALG_HANDLE algorithm = nullptr;

    NTSTATUS status = BCryptOpenAlgorithmProvider(
        &algorithm,
        BCRYPT_SHA256_ALGORITHM,
        nullptr,
        BCRYPT_ALG_HANDLE_HMAC_FLAG
    );

    if (status < 0)
        return false;

    status = BCryptDeriveKeyPBKDF2(
        algorithm,
        reinterpret_cast<PUCHAR>(
            const_cast<char*>(password.data())
        ),
        static_cast<ULONG>(password.size()),
        const_cast<PUCHAR>(salt),
        saltLength,
        iterations,
        output,
        HASH_SIZE,
        0
    );

    BCryptCloseAlgorithmProvider(algorithm, 0);

    return status >= 0;
}

string Password::hashPassword(const string& password)
{
    if (password.empty() || password.size() > 1024)
        return "";

    unsigned char salt[SALT_SIZE];
    unsigned char hash[HASH_SIZE];

    NTSTATUS status = BCryptGenRandom(
        nullptr,
        salt,
        SALT_SIZE,
        BCRYPT_USE_SYSTEM_PREFERRED_RNG
    );

    if (status < 0)
        return "";

    if (!deriveHash(password, salt, SALT_SIZE, ITERATIONS, hash))
        return "";

    return "pbkdf2_sha256$" +
           to_string(ITERATIONS) + "$" +
           toHex(salt, SALT_SIZE) + "$" +
           toHex(hash, HASH_SIZE);
}

bool Password::verifyPassword(
    const string& password,
    const string& storedHash)
{
    stringstream ss(storedHash);

    string algorithm;
    string iterationText;
    string saltText;
    string hashText;

    if (!getline(ss, algorithm, '$') ||
        !getline(ss, iterationText, '$') ||
        !getline(ss, saltText, '$') ||
        !getline(ss, hashText, '$'))
        return false;

    if (algorithm != "pbkdf2_sha256")
        return false;

    ULONG iterations;

    try
    {
        size_t used = 0;
        unsigned long value = stoul(iterationText, &used);

        if (used != iterationText.size() ||
            value < 100000 || value > 2000000)
            return false;

        iterations = static_cast<ULONG>(value);
    }
    catch (...)
    {
        return false;
    }

    vector<unsigned char> salt;
    vector<unsigned char> expectedHash;

    if (!fromHex(saltText, salt) ||
        !fromHex(hashText, expectedHash))
        return false;

    if (salt.size() != SALT_SIZE ||
        expectedHash.size() != HASH_SIZE)
        return false;

    unsigned char calculatedHash[HASH_SIZE];

    if (!deriveHash(
        password,
        salt.data(),
        static_cast<ULONG>(salt.size()),
        iterations,
        calculatedHash))
        return false;

    unsigned char difference = 0;

    for (ULONG i = 0; i < HASH_SIZE; i++)
        difference |= calculatedHash[i] ^ expectedHash[i];

    return difference == 0;
}

