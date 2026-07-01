#include "users.h"

/* -------------------------------- */
/* Default Accounts */
/* -------------------------------- */

void initializeUsers()
{
    if (fileExists(USERS_FILE))
        return;

    FILE *fp;

    fp = fopen(USERS_FILE, "wb");

    if (!fp)
        return;

    User admin =
        {
            1,
            "admin",
            "admin123",
            "System Administrator",
            1};

    User student =
        {
            2,
            "student",
            "student123",
            "Default Student",
            0};

    fwrite(&admin, sizeof(User), 1, fp);
    fwrite(&student, sizeof(User), 1, fp);

    fclose(fp);
}

/* -------------------------------- */
/* Add User */
/* -------------------------------- */

int addUser(User user)
{
    FILE *fp;

    fp = fopen(USERS_FILE, "ab");

    if (!fp)
        return 0;

    fwrite(&user, sizeof(User), 1, fp);

    fclose(fp);

    return 1;
}

/* -------------------------------- */
/* Username Check */
/* -------------------------------- */

int usernameExists(const char *username)
{
    FILE *fp;

    User user;

    fp = fopen(USERS_FILE, "rb");

    if (!fp)
        return 0;

    while (fread(&user, sizeof(User), 1, fp))
    {
        if (strcmp(user.username, username) == 0)
        {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);

    return 0;
}

/* -------------------------------- */
/* Find User By Username */
/* -------------------------------- */

User *findUserByUsername(const char *username)
{
    static User user;

    FILE *fp;

    fp = fopen(USERS_FILE, "rb");

    if (!fp)
        return NULL;

    while (fread(&user, sizeof(User), 1, fp))
    {
        if (strcmp(user.username, username) == 0)
        {
            fclose(fp);
            return &user;
        }
    }

    fclose(fp);

    return NULL;
}

/* -------------------------------- */
/* Find User By ID */
/* -------------------------------- */

User *findUserByID(int userID)
{
    static User user;

    FILE *fp;

    fp = fopen(USERS_FILE, "rb");

    if (!fp)
        return NULL;

    while (fread(&user, sizeof(User), 1, fp))
    {
        if (user.userID == userID)
        {
            fclose(fp);
            return &user;
        }
    }

    fclose(fp);

    return NULL;
}

/* -------------------------------- */
/* Authentication */
/* -------------------------------- */

int validateUser(
    const char *username,
    const char *password,
    User *loggedUser)
{
    FILE *fp;

    User user;

    fp = fopen(USERS_FILE, "rb");

    if (!fp)
        return 0;

    while (fread(&user, sizeof(User), 1, fp))
    {
        if (
            strcmp(user.username, username) == 0 &&
            strcmp(user.password, password) == 0)
        {
            *loggedUser = user;

            fclose(fp);

            return 1;
        }
    }

    fclose(fp);

    return 0;
}

/* -------------------------------- */
/* User Listing */
/* -------------------------------- */

void listAllUsers()
{
    FILE *fp;

    User user;

    fp = fopen(USERS_FILE, "rb");

    if (!fp)
    {
        printError("Unable to open users file.");
        return;
    }

    printHeader("REGISTERED USERS");

    printf(
        "%-10s %-20s %-25s %-10s\n",
        "ID",
        "Username",
        "Full Name",
        "Role");

    printf("--------------------------------------------------------------\n");

    while (fread(&user, sizeof(User), 1, fp))
    {
        printf(
            "%-10d %-20s %-25s %-10s\n",
            user.userID,
            user.username,
            user.fullName,
            user.isAdmin ? "Admin" : "Student");
    }

    fclose(fp);
}
