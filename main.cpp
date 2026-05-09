#include <iostream>
#include <fstream>
#include <iomanip>
#include <ctime>
#include <cstdlib>

#include "utility.h"
#include "customer.h"
#include "employee.h"
#include "admin.h"

using namespace std;

void roleMenu();

int main() {
    int c1, c2;
    char name[20];

    do {
        cout << "\n--- SecureShop Main Menu ---\n";
        cout << "1. Login\n";
        cout << "2. Register\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
        cin >> c1;
        if(cin.fail()){
            cout << "\nInvalid Input!\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }
        cin.ignore(1000, '\n');
        switch (c1) {
            case 1:
                roleMenu();
                break;
            case 2:
                customerRegister();
                break;
            case 3:
                cout << "Exiting.....\n";
                break;
            default:
                cout << "\nInvalid Input!\n";
        }
    } while (c1 != 3 && c2!=4);

    return 0;
}

// Asking for user role and taking respective login inputs and then autheticating them
void roleMenu() {
    int c2;
    char username[20], password[20];
    do{
        cout << "\n--- Role Menu ---\n"; 
        cout << "1. Customer\n";
        cout << "2. Employee\n";
        cout << "3. Admin\n";
        cout << "4. Go Back\n";
        cout << "Enter your choice: ";
        cin >> c2;
        if(cin.fail()){
            cout << "\nInvalid Input!\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }
        cin.ignore(1000, '\n');

        switch (c2)
        {
        case 1:
            cout << "Enter username: ";
            cin.getline(username, 20);
            cout << "Enter password: ";
            cin.getline(password, 20);
            if(authenticate("Customer", username, password) ){
                cout << "\nLogin successful!\n";
                logActivity(username, "Login", "Sucess");
                viewNotifications();
                customerMenu(username);
            }
            else{
                cout << "\nAuthentication failed!\n";
                logActivity(username, "Login", "Failure");
            }
            break;
        case 2:
            cout << "Enter username: ";
            cin.getline(username, 20);
            cout << "Enter password: ";
            cin.getline(password, 20);
            if(authenticate("Employee", username, password)){
                cout << "\nLogin successful!\n";
                logActivity(username, "Login", "Sucess");
                alert();
                employeeMenu(username);
            }
            else{
                cout << "\nAuthentication failed!\n";
                logActivity(username, "Login", "Failure");
            }            
            break;
        case 3:
            cout << "Enter username: ";
            cin.getline(username, 20);
            cout << "Enter password: ";
            cin.getline(password, 20);
            if(authenticate("Admin", username, password)){
                if(checkOtpEnabled(username)){
                    if(!verifyOTP()){
                        logActivity(username, "Login", "Failure");
                        continue;
                    }
                }
                cout << "\nLogin successful!\n";
                logActivity(username, "Login", "Sucess");
                adminMenu(username);
            }
        case 4: 
           
            break;        
        default:
            cout << "\nInvalid Choice!\n";
            break;
        }
    }while(c2 != 4);    
}