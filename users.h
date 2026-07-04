#ifndef USERS_H
#define USERS_H

#include "utils.h"

#define USERS_FILE "data/users.dat"

typedef struct
{
    int userID;

    char username[50];

    char password[50];

    char fullName[100];

    char department[100];

    char session[20];

    char registrationNo[30];

    int isAdmin;

} User;

/* Initialization */

void initializeUsers();

/* CRUD */

int addUser(User user);

int usernameExists(const char *username);

User *findUserByUsername(const char *username);

User *findUserByID(int userID);

/* Authentication */

int validateUser(
    const char *username,
    const char *password,
    User *loggedUser);

/* Reports */

void listAllUsers();

void registerStudent();

void removeStudent();

void searchStudent();

int generateUserID();

void listStudents();
#endif
