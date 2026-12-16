#include <stdio.h>
#include <string.h>
#include "auth.h"

/* File pointers are used for persistent user records and activity reports. */
int loadUsers(User users[], int *count)
{
    FILE *fp = fopen(securityConfig.userFile, "rb");
    size_t items;

    *count = 0;
    if (fp == NULL)
        return 1; /* First run: file does not exist yet. */

    items = fread(users, sizeof(User), MAX_USERS, fp);
    *count = (int)items;

    if (ferror(fp)) {
        fclose(fp);
        return 0;
    }

    fclose(fp);
    return 1;
}

int saveUsers(const User users[], int count)
{
    FILE *fp = fopen(securityConfig.userFile, "wb");

    if (fp == NULL) {
        printf("Error: unable to save user records.\n");
        return 0;
    }

    if (fwrite(users, sizeof(User), (size_t)count, fp) != (size_t)count) {
        fclose(fp);
        printf("Error: user records could not be written.\n");
        return 0;
    }

    fclose(fp);
    return 1;
}

int appendLoginAttempt(const LoginAttempt *attempt)
{
    FILE *fp = fopen(securityConfig.logFile, "a");

    if (fp == NULL) {
        printf("Warning: could not open activity log.\n");
        return 0;
    }

    fprintf(fp, "%s | %s | %s | %s\n",
            attempt->timestamp,
            attempt->username,
            attempt->success ? "SUCCESS" : "FAILED",
            attempt->details);

    fclose(fp);
    return 1;
}

void generateReport(void)
{
    FILE *fp = fopen(securityConfig.logFile, "r");
    char line[180];

    printf("\n========== LOGIN ACTIVITY REPORT ==========\n");

    if (fp == NULL) {
        printf("No login activity is available yet.\n");
        return;
    }

    while (fgets(line, sizeof(line), fp) != NULL)
        printf("%s", line);

    fclose(fp);
    printf("===========================================\n");
}
