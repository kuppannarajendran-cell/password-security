#include <stdio.h>
#include <stdlib.h>
#include "auth.h"

/* Shared configuration: other modules access this using extern. */
SecurityConfig securityConfig = {
    MAX_FAILED_ATTEMPTS,
    100000,
    "users.dat",
    "login_activity.txt"
};

void readLine(const char *prompt, char *buffer, size_t size)
{
    size_t length;

    printf("%s", prompt);
    if (fgets(buffer, (int)size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }

    length = 0;
    while (buffer[length] != '\0' && buffer[length] != '\n')
        length++;

    if (buffer[length] == '\n')
        buffer[length] = '\0';
    else {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) { }
    }
}

int main(void)
{
    char choiceText[16];
    int choice;

    printf("========================================\n");
    printf(" PASSWORD SECURITY AND AUTHENTICATION\n");
    printf("========================================\n");

    do {
        printf("\n1. Register new user\n");
        printf("2. Login\n");
        printf("3. View login activity report\n");
        printf("4. Exit\n");

        readLine("Enter your choice: ", choiceText, sizeof(choiceText));
        choice = atoi(choiceText);

        switch (choice) {
            case 1:
                registerUser();
                break;
            case 2:
                validateLogin();
                break;
            case 3:
                generateReport();
                break;
            case 4:
                printf("Thank you for using the system.\n");
                break;
            default:
                printf("Invalid choice. Please select 1 to 4.\n");
        }
    } while (choice != 4);

    return 0;
}
