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
            "Administrator",
            "Adminstration",
            "N/A",
            "N/A",
            1};

    User student =
        {
            2,
            "student",
            "student123",
            "Default Student",
            "EEE",
            "2024-25",
            "2024-992-202",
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

    printHeader("                    REGISTERED USERS");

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

int generateUserID()
{
    FILE *fp;

    User user;

    int maxID = 0;

    fp = fopen(USERS_FILE, "rb");

    if (!fp)
        return 1;

    while (fread(&user, sizeof(User), 1, fp))
    {
        if (user.userID > maxID)
            maxID = user.userID;
    }

    fclose(fp);

    return maxID + 1;
}

void registerStudent()
{
    User student;

    clearScreen();

    printHeader("                   REGISTER STUDENT");

    student.userID =
        generateUserID();

    printf("Full Name: ");
    getString(student.fullName,
              sizeof(student.fullName));

    printf("Department: ");
    getString(student.department,
              sizeof(student.department));

    printf("Session: ");
    getString(student.session,
              sizeof(student.session));

    printf("Registration No: ");
    getString(student.registrationNo,
              sizeof(student.registrationNo));

    printf("Username: ");
    getString(student.username,
              sizeof(student.username));

    if (usernameExists(student.username))
    {
        printError("Username already exists.");
        pauseScreen();
        return;
    }

    printf("Password: ");
    getPassword(student.password);

    student.isAdmin = 0;

    addUser(student);

    printSuccess("Student registered.");

    printf("Student ID: %d\n",
           student.userID);

    pauseScreen();
}

void removeStudent()
{
    int userID;

    FILE *fp;
    FILE *temp;

    User user;

    int found = 0;

    clearScreen();

    printHeader("                    REMOVE STUDENT");

    printf("Student ID: ");

    userID = getInteger();

    fp = fopen(USERS_FILE, "rb");
    temp = fopen("temp.dat", "wb");

    while (fread(&user, sizeof(User), 1, fp))
    {
        if (user.userID == userID &&
            !user.isAdmin)
        {
            found = 1;
            continue;
        }

        fwrite(&user,
               sizeof(User),
               1,
               temp);
    }

    fclose(fp);
    fclose(temp);

    remove(USERS_FILE);
    rename("temp.dat",
           USERS_FILE);

    if (found)
        printSuccess("Student removed.");
    else
        printError("Student not found.");

    pauseScreen();
}

void searchStudent()
{
    FILE *fp;

    User user;

    char keyword[100];

    clearScreen();

    printHeader("                    SEARCH STUDENT");

    printf("Name or Username: ");

    getString(keyword,
              sizeof(keyword));

    fp = fopen(USERS_FILE, "rb");

    if (!fp)
    {
        pauseScreen();
        return;
    }

    while (fread(&user, sizeof(User), 1, fp))
    {
        if (!user.isAdmin)
        {
            if (strstr(user.fullName,
                       keyword) ||
                strstr(user.username,
                       keyword))
            {
                printf("\n");

                printf("Student ID : %d\n",
                       user.userID);

                printf("Name       : %s\n",
                       user.fullName);

                printf("Department : %s\n",
                       user.department);

                printf("Session    : %s\n",
                       user.session);

                printf("Reg No     : %s\n",
                       user.registrationNo);

                printf("Username   : %s\n",
                       user.username);
            }
        }
    }

    fclose(fp);

    pauseScreen();
}

void listStudents()
{
    FILE *fp;

    User user;

    clearScreen();

    printHeader("                   REGISTERED STUDENTS");

    fp = fopen(USERS_FILE, "rb");

    if (!fp)
        return;

    printf("%-6s %-25s %-15s %-12s %-15s\n",
           "ID",
           "NAME",
           "DEPT",
           "SESSION",
           "REG NO");

    printf("-----------------------------------------------------------------------\n");

    while (fread(&user, sizeof(User), 1, fp))
    {
        if (!user.isAdmin)
        {
            printf("%-6d %-25s %-15s %-12s %-15s\n",
                   user.userID,
                   user.fullName,
                   user.department,
                   user.session,
                   user.registrationNo);
        }
    }

    fclose(fp);

    pauseScreen();
}
