#include "utility.h"
#include "admin.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <ctime>
#include <cstdlib>
using namespace std;

/*This the main menu of Admin, which displays the features available to Amins. Respective functions are called according to choice.*/
void adminMenu(const char username[]){
    fstream o1;
    int c1;

    do{
        cout << "\n--- Admin Menu ---\n";
        cout << "1. Account Management\n";
        cout << "2. Inventory management\n";
        cout << "3. Bulk Add Items\n";
        cout << "4. Manage Discount\n";
        cout << "5. Manage Announcements\n";
        cout << "6. View Activity\n";
        cout << "7. Analysis\n";
        cout << "8. Audit Trail\n";
        cout << "9. Logout\n";
        cout << "Enter your choice: ";
        cin >> c1;
        if(cin.fail()){
            cout << "\nInvalid Input!\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }
        cin.ignore(1000, '\n');

        switch (c1){
            case 1:
                accountManagement(username);
                break;
            case 2:
                inventoryManagement(username);
                break;
            case 3:
                bulkAddItems(username);
                break;
            case 4:
                adminDiscount(username);
                break;
            case 5:
                manageAnnouncement();
                break;  
            case 6: 
                viewActivity();
                break;   
            case 7:
                analysis();
                break;
            case 8:
                auditTrail();
                break;
            case 9:
                break;
            default:
                cout << "\nInvalid Input!\n"; 
                break;
        }
    }while(c1 != 9);
}

/*This feature is available to admins to manage all accounts. Admins can create new accounts which are appende to users.txt file. Admins can view 
all current accounts by viewing the content of users.txt file. Next dynamic arrays are used to update the role of a user or delete a account.
These dynamic arrays are loaded with the content of users.txt file, and are manipulated. Finally the data in these dynamic arrays is written back
to the users.txt file. Deleting uses the same previous logic of marking with '0' and skipping during rewriting.*/
void accountManagement(const char username[]){
    char fileUsername[20], fileRole[20], filePassword[20], delUsername[20], newRole[20];
    char decryptedUsername[20], decryptedPassword[20], decryptedRole[20];
    char encryptedUsername[20], encryptedPassword[20], encryptedRole[20];
    fstream o1;
    int c1, lineCount, i;
    bool accFound;

    do{
        accFound = false;
        lineCount = 0;
        o1.open("users.txt", ios::in);
        if(o1){
            while (o1 >> fileUsername >> filePassword >> fileRole){
                lineCount++;
            }   
            o1.close();         
        }

        char** usernames = new char*[lineCount];
        char** passwords = new char*[lineCount];
        char** roles = new char*[lineCount];
        for (i = 0; i < lineCount; i++)
        {
            usernames[i] = new char[20];
            passwords[i] = new char[20];
            roles[i] = new char[20];
        }
        i = 0;
        o1.open("users.txt", ios::in);
        if(o1){
            while(o1 >> fileUsername >> filePassword >> fileRole){
                decryptMessage(fileUsername, "help", decryptedUsername);
                decryptMessage(filePassword, "help", decryptedPassword);
                decryptMessage(fileRole, "help", decryptedRole);
                copyString(usernames[i], decryptedUsername);
                copyString(passwords[i], decryptedPassword);
                copyString(roles[i], decryptedRole);
                i++;
            }
            o1.close();
        }

        cout << "\n--- Account Managment ---\n";
        cout << "1. View Accounts\n";
        cout << "2. Add Account\n";
        cout << "3. Remove Account\n";
        cout << "4. Change Role\n";
        cout << "5. 2FA Management\n";
        cout << "6. Go Back\n";
        cout << "Enter you choice: " ;
        cin >> c1;
        if(cin.fail()){
            cout << "\nInvalid Input!\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }
        cin.ignore(1000, '\n');

        switch (c1)
        {
        case 1:
            cout << endl;
            cout << left << setw(20) << "Username" << setw(20) << "Role" << endl << endl;
            for (i = 0; i < lineCount; i++)
            {
                cout << left << setw(20) << usernames[i] << setw(20) << roles[i] << endl;
            }          
            break;

        case 2:
            
            registerUser();
            cout << "\nAccount added sucessfully!\n";
            pushAuditLog(username, "New Account added", "");
            break;

        case 3: 
            cout << "Enter username of account to Delete: " ;
            
            cin.getline(delUsername, 20);
            i = 0;
            for (i = 0; i < lineCount; i++){
                if (arrayComparison(delUsername, usernames[i])){
                    accFound = true;
                    copyString(usernames[i], "0");
                    break;
                }
            }     
            if (!accFound){
                cout << "No account with this username found!\n";
                break;
            }   

            o1.open("users.txt", ios::out);  
            if (o1){
                for (i = 0; i < lineCount; i++)
                {
                    if (!arrayComparison(usernames[i], "0")){
                        encryptMessage(usernames[i], "help", encryptedUsername);
                        encryptMessage(passwords[i], "help", encryptedPassword);
                        encryptMessage(roles[i], "help", encryptedRole);
                        o1 << encryptedUsername << " " << encryptedPassword << " " << encryptedRole << endl;
                    }
                }
                o1.close();
            }
            cout << "\nAccount deleted sucessfully!\n";
            pushAuditLog(username, "Account Deleted", delUsername);
            break;

        case 4:
            cout << "Enter username of account to change role: " ;
            
            cin.getline(delUsername, 20);
            i = 0;
            for (i = 0; i < lineCount; i++){
                if (arrayComparison(delUsername, usernames[i])){
                    accFound = true;
                    break;
                }
            }     
            if (!accFound){
                cout << "No account with this username found!\n";
                break;
            }  
            cout << "Enter new role(Customer/Employee/Admin): ";
            cin.getline(newRole, 20);
            while(!arrayComparison("Customer", newRole) && !arrayComparison("Employee", newRole) && !arrayComparison("Admin", newRole)){
                cout << "Invalid Role!\n";
                cout << "Enter new role(Customer/Employee/Admin): ";
                cin.getline(newRole, 20);
            }

            copyString(roles[i], newRole); 

            o1.open("users.txt", ios::out);  
            if (o1){
                for (i = 0; i < lineCount; i++)
                {
                    if (!arrayComparison(usernames[i], "0")){
                        encryptMessage(usernames[i], "help", encryptedUsername);
                        encryptMessage(passwords[i], "help", encryptedPassword);
                        encryptMessage(roles[i], "help", encryptedRole);
                        o1 << encryptedUsername << " " << encryptedPassword << " " << encryptedRole << endl;
                    }
                }
                o1.close();
            }
            cout << "\nAccound role changes sucessfully!\n";
            pushAuditLog(username, "Account Role Change", delUsername);
            break;

        case 5:
            otpMenu(username);
            break;
        case 6:
            break;
        default:
            break;
        }
        for (i = 0; i < lineCount; i++)
        {
            delete[] usernames[i];
            delete[] passwords[i];
            delete[] roles[i];
        }
        delete[] usernames;
        delete[] passwords;
        delete[] roles;  
        usernames = NULL;
        passwords = NULL;
        roles = NULL;  
    }while(c1 != 6);
}

/*This registration function can only be used by Admins. Admins can create new accounts of any role and this is the difference from the customer
registration function. If a new Employee or Admin is hired one of the existing Admin should create his account and provide him with credentials*/
void registerUser() {
    char username[20], password[20], role[20];
    fstream o1;
    char encryptedUsername[20], encryptedPassword[20], encryptedRole[20];

    cout << "Enter new role(Customer/Employee/Admin): ";
    cin.getline(role, 20);
    while(!arrayComparison("Customer", role) && !arrayComparison("Employee", role) && !arrayComparison("Admin", role)){
        cout << "Invalid Role!\n";
        cout << "Enter new role(Customer/Employee/Admin): ";
        cin.getline(role, 20);
    }

    cout << "Enter a new username: ";
    cin.getline(username, 20);
    while (usernameExists(username)) {
        cout << "Username already taken!\n";
        cout << "Enter username: ";
        cin.getline(username, 20);
    }

    cout << "Enter a new password: ";
    cin.getline(password, 20);

    if(arrayComparison(role, "Admin")){
        otp(username);
    }
    // Open the file in append mode to save the new users
    o1.open("users.txt", ios::app);
    if (!o1) {
        cout << "Error opening users file!\n";
        return;
    }

    encryptMessage(username, "help", encryptedUsername);
    encryptMessage(password, "help", encryptedPassword);
    encryptMessage(role, "help", encryptedRole);

    // Save the new user details
    o1 << encryptedUsername << " " << encryptedPassword << " " << encryptedRole << endl;
    o1.close();

    cout << "\nAccount created Sucessfully!\n";
}

/*This function allows admins to add new items into the catalog file. This process runs in a loop so the admin can keep adding items until he wants*/
void bulkAddItems(const char username[]){
    fstream o1;
    char catalogProductName[20], catalogCategory[20];
    int catalogPrice, catalogQuantity, catalogProductID;
    char choice;
    int c1, catalogLineCount=0, count, i;
    char fileCatalogProductName[20];
    int fileCatalogProductID;
    bool found = false;

    cout << "\n--- Bulk Add Items ---\n";

    do{        
        cout << "Enter Name of new Item: ";
        cin.getline(catalogProductName, 20);
        while (catalogNameExists(catalogProductName)) {
            cout << "Name already exists!\n";
            cout << "Enter Name of new Item: ";
            cin.getline(catalogProductName, 20);
        }
        cout << "Enter Price of new Item: ";
        cin >> catalogPrice;
        cout << "Enter Quantity of new Product: ";
        cin >> catalogQuantity;
        
        cout << "Enter Category of new Item: ";
        cin.getline(catalogCategory, 20);
        cout << "Enter Product ID of new Item: ";
        cin >> catalogProductID;
        while (idExists(catalogProductID)) {
            cout << "ID already exists!\n";
            cout << "Enter Product ID of new Item: ";
            cin >> catalogProductID;
        }
        o1.open("catalog.txt", ios::app);
        if (o1)
        {
            o1 << catalogProductName << " " << catalogPrice << " " << catalogQuantity << " " << catalogCategory << " " << catalogProductID << endl;
            cout << "\nProduct added sucessfully\n";
            o1.close();
        }

        cout << "Do you want to enter more products?(Y/N): ";
        cin >> choice;
    } while (choice == 'y' || choice == 'Y');
    pushAuditLog(username, "Bulk Items Imported", "Catalog");
}

/*This function works quite similar to the employee discount feature but there are no restrictions for Admins. They can view and add discounts.
Moreover, they can delete discounts created by anyone. The delete process again uses dynamic arrays and marking with '0'.*/
void adminDiscount(const char username[]){
    char discountCode[20], fileName[20], delCode[20];
    fstream o1;
    bool found = false;
    int sales, c1, discount, totalSales, fileSale, lineCount, i;
    int catalogLineCount=0, count;
    char catalogProductName[20], catalogCategory[20], fileCatalogProductName[20];
    int catalogPrice, catalogQuantity, catalogProductID, fileCatalogProductID;

    do{
        catalogLineCount = 0;
        o1.open("catalog.txt", ios::in);
        if (o1)
        {
            while (o1 >> catalogProductName >> catalogPrice >> catalogQuantity >> catalogCategory >> catalogProductID)
            {
                catalogLineCount++;
            }
            o1.close();
        }

        char **catalogProductNames = new char *[catalogLineCount];
        char **catalogCategories = new char *[catalogLineCount];
        int *catalogPrices = new int[catalogLineCount];
        int *catalogQuantities = new int[catalogLineCount];
        int *catalogProductIDs = new int[catalogLineCount];

        for (int i = 0; i < catalogLineCount; i++) {
            catalogProductNames[i] = new char[20];
            catalogCategories[i] = new char[20];
        }

        o1.open("catalog.txt", ios::in);
        count = 0;
        if (o1)
        {
            while (o1 >> catalogProductName >> catalogPrice >> catalogQuantity >> catalogCategory >> fileCatalogProductID)
            {
                copyString(catalogProductNames[count], catalogProductName);
                catalogPrices[count] = catalogPrice;
                catalogQuantities[count] = catalogQuantity;
                copyString(catalogCategories[count], catalogCategory);
                catalogProductIDs[count] = catalogProductID;
                count++;
            }
            o1.close();
        }

        lineCount = 0;
        o1.open("discount.txt", ios::in);
        if(o1){
            while(o1 >> discountCode >> discount >> fileName){
                lineCount++;
            }
            o1.close();
        }

        char** codes = new char*[lineCount];
        int* discounts = new int[lineCount];
        char** names = new char*[lineCount];
        for (i = 0; i < lineCount; i++){
            codes[i] = new char[20];
            names[i] = new char[20];
        }        

        i = 0;
        o1.open("discount.txt", ios::in);
        if(o1){
            while(o1 >> discountCode >> discount >> fileName){
                copyString(codes[i], discountCode);
                discounts[i] = discount;
                copyString(names[i], fileName);
                i++;
            }
            o1.close();
        }

        found = false;
        cout << "\n--- Manage Discount ---\n";
        cout << "1. View Discount Codes\n";
        cout << "2. Create a Promotional Code\n";
        cout << "3. Delete Promotional Code\n";
        cout << "4. Decrese Price of a Product\n";
        cout << "5. Go Back\n";
        cout << "Enter your choice: " ;
        cin >> c1;
        if(cin.fail()){
            cout << "\nInvalid Input!\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }
        cin.ignore(1000, '\n');

        switch(c1){

            case 1:
            cout << endl;
            cout << left << setw(20) << "Code" << setw(20) << "Percentage off" << setw(20) << "Name of Provider" << endl << endl;
            o1.open("discount.txt", ios::in);
            if(o1){
                while(o1 >> discountCode >> discount >> fileName){
                    cout << left << setw(20) << discountCode << setw(20) << discount << setw(20) << fileName << endl;
                }
                o1.close();
            }
            break;
            case 2:
            cout << "\nEnter new dicount code: ";
            
            cin.getline(discountCode, 20);
            cout << "Enter Discount percentage off: " ;
            cin >> discount;
            o1.open("discount.txt", ios::app);
            if (o1){
                o1 << discountCode << " " << discount << " " << username << endl;
                cout << "Discount created sucessfully!" << endl;
            }
            o1.close(); 
            cout << "\nDiscount added sucessfully!\n";
            pushAuditLog(username, "Discount Code Created", discountCode);
            break;

            case 3:
                cout << "Enter discount code you want to delete: ";
                
                cin.getline(delCode, 20);
                for (i = 0; i < lineCount; i++){
                    if(arrayComparison(delCode, codes[i])){
                        found = true;
                        break;
                    }
                }
                if (!found){
                    cout << "This code does not exist!\n";
                    break;
                }
                copyString(codes[i], "0");

                i = 0;
                o1.open("discount.txt", ios::out);
                if(o1){
                    for(i = 0; i < lineCount; i++) {
                        if(!arrayComparison(codes[i], "0")){
                            o1 << codes[i] << " " << discounts[i] << " " << names[i] << endl;
                        }
                    }
                    o1.close();
                }
                cout << "\nDiscount Delete sucessfully!\n";
                pushAuditLog(username, "Discount Code Deleted", delCode);
                break;

            case 4:
                i = 0;
                found = false;
                
                cout << "Enter Name of Item to edit: ";
                cin.getline(catalogProductName, 20);
                for (i = 0; i < catalogLineCount; i++){
                    if (arrayComparison(catalogProductName, catalogProductNames[i])){
                        found = true;
                        break;
                    }
                }
                if(!found){
                    cout << "Product not found!\n";
                    break;
                }                
                cout << "Enter new Price of Item: " ;
                cin >> catalogPrice;
                catalogPrices[i] = catalogPrice;
            
                o1.open("catalog.txt", ios::out);
                if (o1) {
                    for (i = 0; i < catalogLineCount; i++) {
                        if (!arrayComparison(catalogProductNames[i], "0")){
                            o1 << catalogProductNames[i] << " " << catalogPrices[i] << " " << catalogQuantities[i] << " " << catalogCategories[i] << " " << catalogProductIDs[i] << endl;
                        }
                    }
                    o1.close();
                }   
                cout << "\nProduct edited sucessfully!\n"; 
                pushAuditLog(username, "Price of Product Decreased", catalogProductName);            
                break;

            case 5:
                break;
            default:
                cout << "\nInvalid Input!\n";
                break;
        }

        for (i = 0; i < lineCount; i++){
            delete[] names[i];
            delete[] codes[i];
        }
        delete[] names;
        delete[] discounts;
        delete[] codes; 
        names = NULL;
        discounts = NULL;
        codes = NULL;

        for (i = 0; i < catalogLineCount; i++) {
            delete[] catalogProductNames[i];
            delete[] catalogCategories[i];
        }
        delete[] catalogProductNames;
        delete[] catalogCategories;
        delete[] catalogPrices;
        delete[] catalogQuantities;
        delete[] catalogProductIDs;
        catalogProductNames = NULL;
        catalogCategories = NULL;
        catalogPrices = NULL;
        catalogQuantities = NULL;
        catalogProductIDs = NULL;
    } while(c1 != 5);
}



/*This function is used by admins to view the activitylog file. It gives the option to activity based on filters. Admins can view all activity, or
activity for a specific Month or for a specific Date. */
void viewActivity(){
    fstream o1;
    char fileTime[26], fileUsername[20], fileActivity[20],fileStatus[20];
    int c1;
    char dateandTime[26] = "", month[4];
    do{
        cout << "\n--- Activity Log ---\n";
        cout << "1. View All Activity\n";
        cout << "2. View Activity for a specific Month\n";
        cout << "3. View Activity for a specific Date\n";
        cout << "4. Go Back\n";
        cout << "Enter your choice: ";
        cin >> c1;
        if(cin.fail()){
            cout << "\nInvalid Input!\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }
        cin.ignore(1000, '\n');

        switch (c1)
        {
        case 1:
            o1.open("ActivityLogs.txt", ios::in);
            if (o1){
                cout << endl;
                cout << left << setw(30) << "Date & Time" << setw(20) << "Username" << setw(20) << "Activity" << setw(20) << "Status" << endl << endl;
                while(o1.getline(fileTime, 26, '|') && o1.getline(fileUsername, 20, '|') && o1.getline(fileActivity, 20, '|') && o1.getline(fileStatus, 20, '\n')){
                    cout << left << setw(30) << fileTime << setw(20) << fileUsername << setw(20) << fileActivity << setw(20) << fileStatus << endl;
                }
                o1.close();
            }
            break;

        case 2: 
            cout << "Enter Month (Use only 3 letters e.g Jan, Nov): ";
            
            cin.getline(month, 4);


            o1.open("ActivityLogs.txt", ios::in);
            if (o1){
                cout << endl;
                cout << left << setw(30) << "Date & Time" << setw(20) << "Username" << setw(20) << "Activity" << setw(20) << "Status" << endl << endl;
                while(o1.getline(fileTime, 26, '|') && o1.getline(fileUsername, 20, '|') && o1.getline(fileActivity, 20, '|') && o1.getline(fileStatus, 20, '\n')){
                    if(compareMonth(fileTime, month)){
                        cout << left << setw(30) << fileTime << setw(20) << fileUsername << setw(20) << fileActivity << setw(20) << fileStatus << endl;
                    }                    
                }
                o1.close();
            }
            break;

        case 3: 
            cout << "CAUTION! IF DATE IS SINGLE DIGIT LEAVE FIRST DIGIT EMPTY\n";
            cout << "Enter date in the format (Day Month Date) e.g (Tue Dec  3): ";
            
            cin.getline(dateandTime, 11, '\n');

            o1.open("ActivityLogs.txt", ios::in);
            if (o1){
                cout << endl;
                cout << left << setw(30) << "Date & Time" << setw(20) << "Username" << setw(20) << "Activity" << setw(20) << "Status" << endl << endl;
                while(o1.getline(fileTime, 26, '|') && o1.getline(fileUsername, 20, '|') && o1.getline(fileActivity, 20, '|') && o1.getline(fileStatus, 20, '\n')){
                    if(compareDate(fileTime, dateandTime)){
                        cout << left << setw(30) << fileTime << setw(20) << fileUsername << setw(20) << fileActivity << setw(20) << fileStatus << endl;
                    }                    
                }
                o1.close();
            }
            break;

        default:
            break;
        }
    }while(c1 != 4);    
}

/*This function is used y admins to generate various reports. A menu is shown and required functions for analysis are called from here.*/
void analysis(){
    fstream o1;
    int c1;

    do{
        cout << "\n--- Analysis ---\n";
        cout << "1. View Catalog\n";
        cout << "2. Sales Report\n";
        cout << "3. Inventory Report\n";
        cout << "4. Feedback Report\n";
        cout << "5. View Top 3 Selling Products\n";
        cout << "6. Employee Perfomance Report\n";
        cout << "7. Go Back\n";
        cout << "Enter your choice: ";
        cin >> c1;
        if(cin.fail()){
            cout << "\nInvalid Input!\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }
        cin.ignore(1000, '\n');

        switch (c1)
        {
        case 1:
            viewCatalog();
            break;
        case 2:
            cout << "\n";
            salesReport();
            break;
        case 3:
            inventoryReport();  
            break;
        case 4:
            generateFeedbackReport();
            break; 
        case 5:
            topSellingProducts();
            break;   
        case 6:
            employeeReport();
            break; 
        case 7:
            break;
        default:
            break;
        }
    } while(c1 != 7);
}

/*Sales report can be generated for days. Theis report can be created for current date or for a previous date. */
void salesReport(){
    int c1;
    char dateandTime[26] = "";

    do{
        cout << "\n--- Sales Report ---\n";
        cout << "1. Generate Report for Today\n";
        cout << "2. Generate Report for a specific Date\n";
        cout << "3. Go Back\n";
        cout << "Enter your choice: ";
        cin >> c1;
        if(cin.fail()){
            cout << "\nInvalid Input!\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }
        cin.ignore(1000, '\n');

        switch (c1)
        {
        case 1:
            getCurrentDateTime(dateandTime);
            generateSalesReport(dateandTime);
            break;  
        case 2:
            cout << "CAUTION! IF DATE IS SINGLE DIGIT LEAVE FIRST DIGIT EMPTY\n";
            cout << "Enter date in the format (Day Month Date) e.g (Tue Dec  3): ";
            
            cin.getline(dateandTime, 11, '\n');  
            generateSalesReport(dateandTime);
            break;
        case 3:
            break;
        default:
            break;
        }
    } while(c1 != 3);
}

/*This function takes the date of required report as a parameter and then generates it. It opens the orders file where the order history
of all customers is stored and starts to calclate the total sales by multiplying the purchased quantities and prices. Here a check
if put in place to ensure the totalsales are only incremented if that sale was made on the required date. As a single transaction is grouped
so a count of number of transactions is also used. Whenever the username or purchaser and the purchase time changes number of transactions
is incremented. This process is made easy by keeping a record of previous name and date in character arrays. Whenever name and date being
currently read change, these character arrays are updated.*/
void generateSalesReport(const char currentTime[]){
    fstream o1;
    char orderName[20], orderUsername[20], orderTime[26], orderQuantity[5], orderPrice[10], orderFinalPrice[10];
    bool firstOrder = true;
    int itemCount=0, totalSales=0, transactions=0;
    char prevDate[20];

    cout << "\n--- Sales Report | " << currentTime << " ---\n";

    o1.open("orders.txt", ios::in);
    if(o1){
        char prevUsername[26] = "";
        char prevDate[26] = "";
        while (o1.getline(orderName, 20, '|') && o1.getline(orderQuantity, 5, '|') && o1.getline(orderPrice, 10, '|') 
                && o1.getline(orderFinalPrice, 10, '|') && o1.getline(orderTime, 26, '|') && o1.getline(orderUsername, 20, '\n')) {
            if(compareDate(currentTime, orderTime)) {
                totalSales += charToInt(orderPrice) * charToInt(orderQuantity);
                itemCount += charToInt(orderQuantity);
                if (!arrayComparison(prevUsername, orderUsername) && !arrayComparison(prevDate, orderTime)){
                    transactions += 1;
                    copyString(prevUsername, orderUsername);
                    copyString(prevDate, orderTime);
                }   
            }
        }
    }
    cout << "\nTotal Sales: " << totalSales << endl;
    cout << "Total Items Sold: " << itemCount << endl;
    cout << "Total Transactions: " << transactions << endl;
}

/*This function shows products in the catalog.txt file and their respective quantity. If the quantity is lower than 10 a additional message
of quantity low is displayed. */
void inventoryReport(){
    int c1, count, i;
    fstream o1;
    char catalogProductName[20], catalogCategory[20];
    int catalogPrice, catalogQuantity, catalogProductID;

    cout << "\n--- Inventory Report ---\n";

    o1.open("catalog.txt", ios::in);
    if (o1)
    {
        cout << endl;
        cout << left << setw(20) << "Product" << setw(20) << "Stock Level" << endl << endl;
        while (o1 >> catalogProductName >> catalogPrice >> catalogQuantity >> catalogCategory >> catalogProductID)
        {
            cout << left << setw(20) << catalogProductName << setw(5) << catalogQuantity ;
            if(catalogQuantity < 10){
                cout << "(Quantity Low!)";
            }
            cout << endl;
            }
        o1.close();
    }
}

/*This function reads data from the feedback file and displays the name of product and its respective feedback.*/
void generateFeedbackReport(){
    int c1;
    char feedbackName[20], feedbackProduct[20], feedback[150], line[150], response[50];
    fstream o1;

    cout << "\n--- Feedback Report ---\n";
    cout << left << setw(15) << "Product" << setw(50) << "Feedback" << endl << endl;
    o1.open("feedback.txt", ios::in);
        if (o1){            
            while (o1.getline(feedbackName, 20, '|') && o1.getline(feedbackProduct, 20, '|') 
            && o1.getline(feedback, 50, '|') && o1.getline(response, 50, '\n')) {
                cout << left << setw(15) << feedbackProduct << setw(50) << feedback <<  endl << endl;
            }
            o1.close();
        }    
}

/*This function shows the top 3 selling procuts of all time or for a specific month. The function works by first loading the content of orders
file into dynamically created arrays. The length of these arrays is calculated by counting the number of lines in the orders.txt file. Next I
use two loops to calculate the quantities of each item inside these dynamic arrays. The outer loop, working by i, starts by picking the item 
and its quantity sold in the first index. The inner loop, run by j, continues from this point onwards and checks if this product was purchased again. 
If found again its name is marked by '0' and its quantity is added to the quantity of the inital place where the item was found(meaning at i).
After one full iteration of j, the quantity of the first product has been calculated and its name and quantity are stored at one index. Next
I increment 'i' but also check if the item is marked by zero or not meaning it has been already calculated. I continues to increment untill another
product is found. When new product is found the j loop again starts from this point onward(meaning i + 1) and the same process contines. After
both these loops end all the products now have their total quantity sold and names stored only once with repeating items maked as '0'. Next
I sort these arrays based on the highest quantities sold. Agin two loops are used for this controlled using i and j. Finally, the first 3 elements 
of these arrays are printed reflecting the top sold products. During this whole process it is also ensured that the moth of report is also 
according to the Admin's requirement. Admin can give a specific Month or leave it empty to generate a report of all time. A report of all
past purchases means that the input month = "" .*/
void topSellingProducts(){
    int lineCount=0, i=0, j=0;
    fstream o1;
    char orderName[20], orderUsername[20], orderTime[26], orderQuantity[5], orderPrice[10], orderFinalPrice[10], month[4];

    cout << "Enter Month to Generate Top Selling Product(Use only 3 letters e.g Jan, Nov. Leave Empty to generate full report): ";    
    cin.getline(month, 4);

    o1.open("orders.txt", ios::in);
    if(o1){
        while (o1.getline(orderName, 20, '|') && o1.getline(orderQuantity, 5, '|') && o1.getline(orderPrice, 10, '|') 
                && o1.getline(orderFinalPrice, 10, '|') && o1.getline(orderTime, 26, '|') && o1.getline(orderUsername, 20, '\n')) {
            if(!arrayComparison(month,"")){
                if(compareMonth(orderTime, month)){
                    lineCount++;
                }
            }
            else{
                lineCount++;
            }
        }
        o1.close();
    }

    char** products = new char* [lineCount];
    int* quantities = new int[lineCount];

    for (i = 0; i < lineCount; i++)
    {
        products[i] = new char[20];
    }
    
    i = 0;
    o1.open("orders.txt", ios::in);
    if(o1){
        while (o1.getline(orderName, 20, '|') && o1.getline(orderQuantity, 5, '|') && o1.getline(orderPrice, 10, '|') 
                && o1.getline(orderFinalPrice, 10, '|') && o1.getline(orderTime, 26, '|') && o1.getline(orderUsername, 20, '\n')) {
            if(!arrayComparison(month,"")){
                if(compareMonth(orderTime, month)){
                    copyString(products[i], orderName);
                    quantities[i] = charToInt(orderQuantity);
                    i++;
                }
            }
            else{
                copyString(products[i], orderName);
                quantities[i] = charToInt(orderQuantity);
                i++;
            }
        }
        o1.close();
    }        

    for (i = 0; i < lineCount; i++) {
        if (!arrayComparison(products[i], "0")) {
            for (j = i + 1; j < lineCount; j++) {
                if (arrayComparison(products[i], products[j])) {
                    quantities[i] += quantities[j]; 
                    copyString(products[j], "0") ;        
                }
            }
        }
    }

    for (i = 0; i < lineCount - 1; i++) {
        for (j = i + 1; j < lineCount; j++) {
            if (quantities[i] < quantities[j]) {
                int tempQty = quantities[i];
                quantities[i] = quantities[j];
                quantities[j] = tempQty;
                char tempName[20];
                copyString(tempName, products[i]);
                copyString(products[i], products[j]);
                copyString(products[j], tempName);
            }
        }
    }

    cout << "\n--- Top 3 Selling Products ---\n";
    cout << left << setw(20) << "Product" << setw(10) << "Quantity" << endl << endl;
    j = 0;
    for (i = 0; i < lineCount && j < 3; i++)
    {
        if (!arrayComparison(products[i], "0")){
            cout << left << setw(20) << products[i] << setw(10) << quantities[i] << endl;
            j++;
        }
    }
    for (i = 0; i < lineCount; i++)
    {
        delete[] products[i];
    }
    delete[] products;
    delete[] quantities;
    products = NULL;
    quantities = NULL;
}

/*This function is used by Admins to generate a report of all the sales of employees. The data of salesreport file is read into dynamic arrays.
Next the same logic as used before for calculating the total quantities sold of a product is used here. This time the name and the total
sales due to a employee are stored. The repeating names are marked by '0' and the total sales are accumulated. Finally the content of these 
dynamic arrays are displayed showing each employee's names and sales.*/
void employeeReport(){
    int lineCount=0, i=0, j=0;
    double employeeSale;
    fstream o1;
    char employeeName[20];

    o1.open("salesreport.txt", ios::in);
    if(o1){
        while(o1 >> employeeName >> employeeSale){
            lineCount++;
        }
        o1.close();
    }

    char** names = new char*[lineCount];
    double* sales = new double[lineCount];
    for (i = 0; i < lineCount; i++)
    {
        names[i] = new char[20];
    }

    o1.open("salesreport.txt", ios::in);
    if(o1){
        i = 0;
        while(o1 >> employeeName >> employeeSale){
            copyString(names[i], employeeName);
            sales[i] = employeeSale;
            i++;
        }
        o1.close();
    }

    for (i = 0; i < lineCount; i++){
        if(!arrayComparison(names[i], "0")){
            for (j = i + 1; j < lineCount; j++){
                if(arrayComparison(names[i], names[j])){
                    sales[i] += sales[j];
                    copyString(names[j], "0");
                }            
            }            
        }        
    }

    cout << "\n--- Employee Perfomance Report ---\n";
    cout << left << setw(20) << "Employee" << setw(10) << "Sales" << endl << endl;
    i = 0;
    while(!arrayComparison(names[i], "0")){
        cout << left << setw(20) << names[i] << setw(10) << sales[i] << endl;
        i++;
    }

    for ( i = 0; i < lineCount; i++)
    {
        delete[] names[i];
    }
    delete[] names;
    delete[] sales;
    names = NULL;
    sales = NULL;
}

/*This function is used by admins to condut audit of Admins. Admins can view any major changes made like Discount creations, bulk imports, 
account management. All this data is stored in a file named audit.txt. Admin can view this based on a few filters of Dates and Months. A full
report of activity log can also be generated.*/
void auditTrail(){
    char auditUsername[20], auditAction[30], auditTarget[20], auditDate[26], month[4];
    fstream o1;
    int c1;
    char userDate[12]="";

    do{
        cout << "\n--- Audit Trail ---\n";
        cout << "1. View all Logs\n";
        cout << "2. View Logs for a specific Month\n";
        cout << "3. View Logs for a speciic Date\n";
        cout << "4. Go Back\n";
        cout << "Enter you choice: " ;
        cin >> c1;
        if(cin.fail()){
            cout << "\nInvalid Input!\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }
        cin.ignore(1000, '\n');
        switch (c1)
        {
        case 1:
            o1.open("audit.txt", ios::in);
            if(o1){
                cout << endl;
                cout << left << setw(20) << "Username" << setw(30) << "Action" << setw(20) << "Target" << setw(26) << "Date & Time" << endl << endl;
                while(o1.getline(auditUsername, 20, '|') && o1.getline(auditAction, 30, '|') 
                && o1.getline(auditTarget, 20, '|') && o1.getline(auditDate, 26, '\n')){
                    cout << left << setw(20) << auditUsername << setw(30) << auditAction << setw(20) << auditTarget << setw(26) << auditDate << endl;
                }
                o1.close();
            }
            break;
        case 2:
            cout << "Enter Month to Generate Audit Trail(Use only 3 letters e.g Jan, Nov): ";
            
            cin.getline(month, 4);
            o1.open("audit.txt", ios::in);
            if(o1){
                cout << endl;
                cout << left << setw(20) << "Username" << setw(30) << "Action" << setw(20) << "Target" << setw(26) << "Date & Time" << endl << endl;
                while(o1.getline(auditUsername, 20, '|') && o1.getline(auditAction, 30, '|') 
                && o1.getline(auditTarget, 20, '|') && o1.getline(auditDate, 26, '\n')){
                    if(compareMonth(auditDate, month)){
                        cout << left << setw(20) << auditUsername << setw(30) << auditAction << setw(20) << auditTarget << setw(26) << auditDate << endl;
                    }
                }
                o1.close();
            }
            break;

        case 3:
            cout << "CAUTION! IF DATE IS SINGLE DIGIT LEAVE FIRST DIGIT EMPTY\n";
            cout << "Enter date in the format (Day Month Date) e.g (Tue Dec  3): ";
            
            cin.getline(userDate, 11, '\n');
            o1.open("audit.txt", ios::in);
            if(o1){
                cout << endl;
                cout << left << setw(20) << "Username" << setw(30) << "Action" << setw(20) << "Target" << setw(26) << "Date & Time" << endl << endl;
                while(o1.getline(auditUsername, 20, '|') && o1.getline(auditAction, 30, '|') 
                && o1.getline(auditTarget, 20, '|') && o1.getline(auditDate, 26, '\n')){
                    if(compareDate(auditDate, userDate)){
                        cout << left << setw(20) << auditUsername << setw(30) << auditAction << setw(20) << auditTarget << setw(26) << auditDate << endl;
                    }
                }
                o1.close();
            }
            break; 

        case 4:
            break;

        default:
            break;
        }
    }while(c1 != 4);

}

/*This function only checks if 2FA is enabled for a specific user or not. This content is stored in a file names preference.txt. The files stores
the Admin's name, and state. A '1' state shows that 2FA is enabled and '0' shows it is disabled. By default, when a new Admin account is created 
the username and its state as 0 is stored in the preference file, meaning that 2FA is disabled.*/
bool checkOtpEnabled(const char username[]){
    fstream o1;
    char fileUsername[20];
    int state;

    o1.open("preference.txt", ios::in);
    if(o1){
        while(o1 >> fileUsername >> state){
            if(arrayComparison(username, fileUsername) && state == 1){
                o1.close();
                return true;
            }
        }
        o1.close();
    }
    return false;
}

/*This function gives a Admin the option to enable or disable 2FAfor his account. Adim can choose to turn on 2FA if disabled or turn it off
if disabled. The data of preference file(i.e usernames and states) are extracted to dynamic arrays. These arrays are then searched for the
username of the current logged in Admin. Once found the required state change is performed at that index of the states array. Finally, these
arrays are written back to the preference.txt file.*/
void otpMenu(const char username[]){
    fstream o1;
    int c1, lineCount, state, i;
    char fileUsername[20];

    do{
        lineCount = 0;
        o1.open("preference.txt", ios::in);
        if(o1){
            while(o1 >> fileUsername >> state){
                lineCount++;
            }
            o1.close();
        }

        char** usernames = new char*[lineCount];
        int* states = new int[lineCount];

        for ( i = 0; i < lineCount; i++)
        {
            usernames[i] = new char[20];
        }

        o1.open("preference.txt", ios::in);
        if(o1){
            for (i = 0; i < lineCount; i++)
            {
                o1 >> fileUsername >> state;
                copyString(usernames[i], fileUsername);
                states[i] = state;
            }
            o1.close();
        }

        cout << "\n--- 2FA Management ---\n";
        cout << "1. Enable OTP for your account\n";
        cout << "2. Disable OTP for your account\n";
        cout << "3. Go Back\n";
        cout << "Enter your choice: " ;
        cin >> c1;

        if(cin.fail()){
            cout << "\nInvalid Input!\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }
        cin.ignore(1000, '\n');

        switch (c1)
        {
        case 1:
            if(checkOtpEnabled(username)){
                cout << "2FA is already enabled for this account\n";
                break;
            }
            for (i = 0; i < lineCount; i++)
            {
                if(arrayComparison(usernames[i], username)){
                    states[i] = 1;
                    break;
                }
            }
            o1.open("preference.txt", ios::out);
            if(o1){
                for (i = 0; i < lineCount; i++)
                {
                    o1 << usernames[i] << " " << states[i] << endl;
                }
                o1.close();            
            }
            cout << "\n2FA enabled sucessfully!\n";
            break;

        case 2:
            if(!checkOtpEnabled(username)){
                cout << "2FA is not enabled for this account\n";
                break;
            }
            for (i = 0; i < lineCount; i++)
            {
                if(arrayComparison(usernames[i], username)){
                    states[i] = 0;
                    break;
                }
            }
            o1.open("preference.txt", ios::out);
            if(o1){
                for (i = 0; i < lineCount; i++)
                {
                    o1 << usernames[i] << " " << states[i] << endl;
                }
                o1.close();            
            }
            cout << "\n2FA disabled sucessfully!\n";
            break;

        case 3: 
            break;        
        default:
            cout << "Invalid Choice!\n";
            break;
        }

        for (i = 0; i < lineCount; i++)
        {
            delete[] usernames[i];
        }
        delete[] usernames;
        delete[] states;
        usernames = NULL;
        states = NULL;
    }while(c1 != 3);    
}

/*This function is called when a new Admin is registered. By default when a new Admin is registered his state is set to 0 meaning 2FA 
is turned off.*/
void otp(const char username[]){
    fstream o1;

    o1.open("preference.txt", ios::app);
    if(o1){
        o1 << username << " " << 0 << endl;
        o1.close();
    }
}

/*This function is called when a admin with OTP enabled tries to login. A 6 digit OTP is generated and stored in the otp.txt file. The Admin
is then prompmpted to enter his OTP. Admin is given 3 attempts to enter the right OTP. If the right OTP is entered within these attempts
login would be sucessfull and the OTP would be deleted from the otp.txt file. If 3 unsucessfull attempts are made then login would be
unsucessfull and the OTP would be deleted.*/
bool verifyOTP(){
    fstream o1;
    int otp, attempts=1, userOTP;

    srand(time(0));
    otp = rand() % 900000 + 100000;

    o1.open("otp.txt", ios::app);
    if(o1){
        o1 << otp << endl;
        o1.close();
        cout << "OTP Stored in File!\n";
    }

    cout << "Enter OTP: " ;
    cin >> userOTP;

    while(attempts<3){
        if(userOTP == otp){
            cout << "\nOTP Verified Sucessfully!\n";
            o1.open("otp.txt", ios::out);
            o1.close();
            return true;
        }          
        cout << "\nInvalid OTP entered!\n";
        cout << "Enter OTP: " ;
        cin >> userOTP;
        attempts++;     
    }
    cout << "\nAttempts exceded!\n";
    cout << "OTP Expired!\n";
    o1.open("otp.txt", ios::out);
    o1.close();
    return false;
}

