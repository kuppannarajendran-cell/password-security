#ifndef AUTH_H
#define AUTH_H

#include <stdio.h>

#define MAX_USERS 100
#define USERNAME_LEN 32
#define PASSWORD_LEN 128
#define SALT_LEN 16
#define HASH_LEN 32
#define MAX_FAILED_ATTEMPTS 3

typedef enum {
    AUTH_SECURITY_QUESTION = 1,
    AUTH_OTP_REFERENCE = 2
} AuthMethod;

/* Union stores one alternative authentication method. */
typedef union {
    unsigned char securityAnswerHash[HASH_LEN];
    char otpReference[24];
} AuthMethodData;

typedef struct {
    char username[USERNAME_LEN];
    unsigned char salt[SALT_LEN];
    unsigned char passwordHash[HASH_LEN];
    int failedAttempts;
    int locked;
    AuthMethod authMethod;
    AuthMethodData alternativeAuth;
} User;

typedef struct {
    char username[USERNAME_LEN];
    char timestamp[32];
    int success;
    char details[48];
} LoginAttempt;

typedef struct {
    int failedAttempts;
    int isLocked;
} AccountStatus;

typedef struct {
    int maxFailedAttempts;
    int pbkdf2Iterations;
    const char *userFile;
    const char *logFile;
} SecurityConfig;

extern SecurityConfig securityConfig;

/* auth.c */
int registerUser(void);
int validateLogin(void);
void lockAccount(User *user);

/* password.c */
int checkPasswordStrength(const char *password);
int generateSalt(unsigned char salt[SALT_LEN]);
int hashPassword(const char *password,
                 const unsigned char salt[SALT_LEN],
                 unsigned char hash[HASH_LEN]);
int verifyPassword(const char *password, const User *user);

/* storage.c */
int loadUsers(User users[], int *count);
int saveUsers(const User users[], int count);
int appendLoginAttempt(const LoginAttempt *attempt);
void generateReport(void);

/* main.c */
void readLine(const char *prompt, char *buffer, size_t size);

#endif
