#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <openssl/crypto.h>
#include "auth.h"

/* Evaluates length, uppercase, lowercase, digit and special character. */
int checkPasswordStrength(const char *password)
{
    int score = 0;
    int hasUpper = 0, hasLower = 0, hasDigit = 0, hasSpecial = 0;
    auto int temporaryLength = (int)strlen(password);

    for (register int i = 0; password[i] != '\0'; i++) {
        if (isupper((unsigned char)password[i])) hasUpper = 1;
        else if (islower((unsigned char)password[i])) hasLower = 1;
        else if (isdigit((unsigned char)password[i])) hasDigit = 1;
        else hasSpecial = 1;
    }

    if (temporaryLength >= 8) score++;
    if (hasUpper) score++;
    if (hasLower) score++;
    if (hasDigit) score++;
    if (hasSpecial) score++;

    printf("Password strength: ");
    if (score <= 2) printf("WEAK (%d/5)\n", score);
    else if (score <= 4) printf("MEDIUM (%d/5)\n", score);
    else printf("STRONG (%d/5)\n", score);

    return score;
}

/* Cryptographically random salt for each user. */
int generateSalt(unsigned char salt[SALT_LEN])
{
    return RAND_bytes(salt, SALT_LEN) == 1;
}

/* PBKDF2-HMAC-SHA256: password is never saved as plain text. */
int hashPassword(const char *password,
                 const unsigned char salt[SALT_LEN],
                 unsigned char hash[HASH_LEN])
{
    return PKCS5_PBKDF2_HMAC(
        password,
        (int)strlen(password),
        salt,
        SALT_LEN,
        securityConfig.pbkdf2Iterations,
        EVP_sha256(),
        HASH_LEN,
        hash
    ) == 1;
}

/* Constant-time comparison helps avoid timing-based hash comparison leaks. */
int verifyPassword(const char *password, const User *user)
{
    unsigned char enteredHash[HASH_LEN];

    if (!hashPassword(password, user->salt, enteredHash))
        return 0;

    return CRYPTO_memcmp(enteredHash, user->passwordHash, HASH_LEN) == 0;
}
