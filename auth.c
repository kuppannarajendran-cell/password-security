#include <stdio.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include "auth.h"

static int totalFailedLogins = 0; /* static: retained within this module */

static int validUsername(const char *name)
{
    if (name[0] == '\0')
        return 0;

    for (int i = 0; name[i] != '\0'; i++) {
        if (!isalnum((unsigned char)name[i]) && name[i] != '_')
            return 0;
    }
    return 1;
}

static int findUser(const User users[], int count, const char *username)
{
    for (int i = 0; i < count; i++) {
        if (strcmp(users[i].username, username) == 0)
            return i;
    }
    return -1;
}

static void recordAttempt(const char *username, int success, const char *details)
{
    LoginAttempt attempt;
    time_t now = time(NULL);
    struct tm *timeInfo = localtime(&now);

    snprintf(attempt.username, sizeof(attempt.username), "%s", username);
    if (timeInfo != NULL)
        strftime(attempt.timestamp, sizeof(attempt.timestamp),
                 "%Y-%m-%d %H:%M:%S", timeInfo);
    else
        snprintf(attempt.timestamp, sizeof(attempt.timestamp), "time-unavailable");

    attempt.success = success;
    snprintf(attempt.details, sizeof(attempt.details), "%s", details);
    appendLoginAttempt(&attempt);
}

int registerUser(void)
{
    User users[MAX_USERS];
    int count = 0;
    User newUser = {0};
    char password[PASSWORD_LEN];
    char confirmation[PASSWORD_LEN];
    char answer[ PASSWORD_LEN ];

    if (!loadUsers(users, &count)) {
        printf("Could not read user database.\n");
        return 0;
    }

    if (count >= MAX_USERS) {
        printf("User limit reached.\n");
        return 0;
    }

    readLine("Create username (letters, numbers, underscore): ",
             newUser.username, sizeof(newUser.username));

    if (!validUsername(newUser.username)) {
        printf("Invalid username. Use letters, numbers or underscore only.\n");
        return 0;
    }

    if (findUser(users, count, newUser.username) != -1) {
        printf("That username already exists.\n");
        return 0;
    }

    readLine("Create password: ", password, sizeof(password));
    if (checkPasswordStrength(password) < 4) {
        printf("Choose a stronger password (at least 8 characters, with mixed character types).\n");
        return 0;
    }

    readLine("Re-enter password: ", confirmation, sizeof(confirmation));
    if (strcmp(password, confirmation) != 0) {
        printf("Passwords do not match.\n");
        return 0;
    }

    if (!generateSalt(newUser.salt) ||
        !hashPassword(password, newUser.salt, newUser.passwordHash)) {
        printf("Password hashing failed.\n");
        return 0;
    }

    /* Union stores a hashed security-answer verification value. */
    readLine("Set a security answer (for future recovery extension): ",
             answer, sizeof(answer));
    if (!hashPassword(answer, newUser.salt,
                      newUser.alternativeAuth.securityAnswerHash)) {
        printf("Could not process security answer.\n");
        return 0;
    }

    newUser.failedAttempts = 0;
    newUser.locked = 0;
    newUser.authMethod = AUTH_SECURITY_QUESTION;

    users[count] = newUser;       /* array stores the new user */
    count++;

    if (saveUsers(users, count)) {
        printf("Registration successful!\n");
        recordAttempt(newUser.username, 1, "Registration completed");
        return 1;
    }
    return 0;
}

void lockAccount(User *user)
{
    if (user == NULL)
        return;

    if (user->failedAttempts >= securityConfig.maxFailedAttempts) {
        user->locked = 1;
        printf("Account locked after repeated failed login attempts.\n");
    }
}

int validateLogin(void)
{
    User users[MAX_USERS];
    int count = 0;
    int index;
    char username[USERNAME_LEN];
    char password[PASSWORD_LEN];
    AccountStatus status;

    if (!loadUsers(users, &count)) {
        printf("Could not read user database.\n");
        return 0;
    }

    readLine("Username: ", username, sizeof(username));
    index = findUser(users, count, username);

    if (index < 0) {
        printf("User not found.\n");
        recordAttempt(username, 0, "Unknown username");
        return 0;
    }

    if (users[index].locked) {
        printf("This account is locked. Contact the administrator.\n");
        recordAttempt(username, 0, "Locked account");
        return 0;
    }

    readLine("Password: ", password, sizeof(password));

    if (verifyPassword(password, &users[index])) {
        users[index].failedAttempts = 0;
        status.failedAttempts = 0;
        status.isLocked = 0;
        saveUsers(users, count);
        printf("Login successful. Welcome, %s!\n", users[index].username);
        recordAttempt(username, 1, "Login successful");
        return 1;
    }

    users[index].failedAttempts++;
    totalFailedLogins++;
    status.failedAttempts = users[index].failedAttempts;
    status.isLocked = users[index].locked;

    printf("Incorrect password. Failed attempts: %d/%d\n",
           status.failedAttempts, securityConfig.maxFailedAttempts);

    lockAccount(&users[index]);
    status.isLocked = users[index].locked;
    saveUsers(users, count);
    recordAttempt(username, 0, "Incorrect password");

    return 0;
}
