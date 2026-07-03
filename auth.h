#ifndef AUTH_H
#define AUTH_H

#include "users.h"

/* Login */

int login(User *loggedUser);

int adminLogin(User *loggedUser);

int studentLogin(User *loggedUser);

/* Menus */

void adminMenu(User *loggedUser);

void studentMenu(User *loggedUser);

#endif
