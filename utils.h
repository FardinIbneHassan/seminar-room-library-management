#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <conio.h>

/* ANSI Colors */

#define RESET "\033[0m"
#define RED "\033[1;31m"
#define GREEN "\033[1;32m"
#define YELLOW "\033[1;33m"
#define BLUE "\033[1;34m"
#define MAGENTA "\033[1;35m"
#define CYAN "\033[1;36m"
#define WHITE "\033[1;37m"

/* Utility Functions */

void clearScreen();

void pauseScreen();

void printHeader(const char *title);

void getString(char *buffer, int size);

void getPassword(char *password);

int getInteger();

double getDouble();

void formatDate(time_t date, char *buffer);

void printSuccess(const char *msg);

void printError(const char *msg);

void printWarning(const char *msg);

int fileExists(const char *filename);

#endif