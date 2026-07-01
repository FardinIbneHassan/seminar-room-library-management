#ifndef REPORTS_H
#define REPORTS_H

#include "transactions.h"

/* Menu */

void reportsMenu();

/* Reports */

void availableBooksReport();

void issuedBooksReport();

void overdueBooksReport();

void categoryWiseReport();

void detailedBooksReport();

/* Export */

void exportFullReportCSV();

#endif
