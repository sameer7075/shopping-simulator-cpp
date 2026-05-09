#ifndef UTILITY_H
#define UTILITY_H

char encryptChar(char, char);
char decryptChar(char, char);
void encryptMessage(const char [], const char [], char[]);
void decryptMessage(const char[], const char[], char[]);
void displayArray(const char[], int);
bool arrayComparison(const char[], const char[]);
int charToInt(const char[]);
bool compareDate(const char [], const char []);
bool compareMonth(const char [], const char []);
void getCurrentDateTime(char[]);
void copyString(char[] , const char[] );
void viewCatalog();
void filter();
void manageAnnouncement();
void viewNotifications();
void logActivity(const char[], const char[], const char[]);
bool idExists(int);
bool catalogNameExists(const char[]);
void inventoryManagement(const char[]);
void pushAuditLog(const char [], const char [], const char []);
bool usernameExists(const char[]);
bool authenticate(const char[], const char[], const char[]);


#endif