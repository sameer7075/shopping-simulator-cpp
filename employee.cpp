#include "utility.h"
#include "employee.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <ctime>
#include <cstdlib>
using namespace std;

/*This is the main menu for employees to see their features and choose accordingly. */
void employeeMenu(const char username[]){
    fstream o1;
    int c1;

    do{
        cout << "\n--- Employee Menu ---\n";
        cout << "1. Support Request Management\n";
        cout << "2. Inventory Management\n";
        cout << "3. Assist Puchase\n";
        cout << "4. Feedback Management\n";
        cout << "5. Announcement Management\n";
        cout << "6. Logout\n";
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
                supportManagement(username);
                break;
            case 2:
                inventoryManagement(username);
                break;  

            case 3:
                assistPurchase(username);          
                break;
            case 4:
                feedback(username);          
                break;
            case 5:
                manageAnnouncement();
                break;
            case 6:
                break;
            default:
                cout << "\nInvalid Input!\n"; 
                break;
        }
    }while(c1 != 6);
}

/*This function is available to employees, in which they can view and respond to messages by customers. The data of support.txt is loaded in 
dynamic arrays and the manipulated. For responding to a the employee enters the query number of the message and then the reply is stored
in the appropiate index. Finally this data is rewritten to the support file from the dynamic arrays.*/
void supportManagement(const char username[]){
    int c1, lineCount, count, lineNum;
    char fileusername[20], query[100], status[10], note[100], line[200];
    int choice, requestIndex, currentIndex = 0;
    bool requestFound = false;
    fstream o1;

    do{
        lineCount = 0;
        o1.open("support.txt", ios::in);
        if(o1){
            while(o1.getline(line, 200, '\n')){
                lineCount++;
            }
        }
        o1.close();

        char** usernames = new char*[lineCount];
        char** queries = new char*[lineCount];
        char** statuses = new char*[lineCount];
        char** notes = new char*[lineCount];

        for (int i = 0; i < lineCount; i++) {
            usernames[i] = new char[20];
            queries[i] = new char[100];
            statuses[i] = new char[10];
            notes[i] = new char[100];
        }
        count = 0;
        o1.open("support.txt", ios::in);
        if (o1){            
            while (o1.getline(fileusername, 20, '|') && o1.getline(query, 100, '|') &&
                    o1.getline(status, 10, '|') && o1.getline(note, 100) && count < lineCount) {
                copyString(usernames[count], fileusername);
                copyString(queries[count], query);
                copyString(statuses[count], status);
                copyString(notes[count], note);
                count++;
            }  
            o1.close();              
        }

        cout << "\n--- Support Request Management ---\n";
        cout << "1. View All Support Requests\n";
        cout << "2. Update a Support Request\n";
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

        switch (c1) {
            case 1: 
                cout << endl;
                cout << left
                     << setw(20) << "Username"
                     << setw(50) << "Query"
                     << setw(10) << "Status"
                     << setw(50) << "Note" << endl;
                for (int i = 0; i < lineCount; i++){
                    cout << left
                            << setw(20) << usernames[i]
                            << setw(50) << queries[i]
                            << setw(10) << statuses[i]
                            << setw(50) << notes[i] << endl;
                }                
                break;

            case 2: 
                cout << "Enter Inquiry number you want to respond to: ";
                cin >> lineNum;
                if (lineNum > lineCount || lineNum == 0){
                    cout << "Invalid Line number entered!" << endl;
                    break;
                }
                
                cout << "Enter your response(Dont use '|' in your message): " << endl;
                cin.ignore();
                cin.getline(note, 100);
                copyString(notes[lineNum-1], note);
                o1.open("support.txt", ios::out);
                if(o1){
                    for (int i = 0; i < lineCount; i++)
                    {
                        o1 << usernames[i] << "|" << queries[i] << "|" << "resolved" << "|" << notes[i] << endl;
                    }
                    o1.close();
                    cout << "Your response was submitted sucessfully\n"; 
                }
                break;
            case 3:
                break;
            default:
                cout << "Invalid Choice!\n";
                break;
        }
        for (int i = 0; i < lineCount; i++){
            delete[] usernames[i];
            delete[] queries[i];
            delete[] statuses[i];
            delete[] notes[i];
        }
        delete[] usernames;
        delete[] queries;
        delete[] statuses;
        delete[] notes;
        usernames = NULL;
        queries = NULL;
        statuses = NULL;
        notes = NULL; 
    
    }while(c1 != 3);
}



/*Thes is a function available to employees in which they can create a discount code but with restrictions. They can also delete discount codes
but only those they themselves created.If a user uses this discount code that total amount would be counted to the respective discount owners
sales. The employee can view his contribution by viewing his total sales. Deleting a discount code again uses dynamic arrays which are loaded at 
every iteration. The user enters the code he wants to delete, and if that code was created by him then it is makred by '0'. These marked
discount codes are skipped in the rewrite process to the discount file. The data of the dynamic arrays is simply copied to the discount file
in the appropiate format.*/
void assistPurchase(const char username[]){
    char customerName[20], fileCustomerName[20], fileCustomerPass[20], fileCustomerRole[20], discountCode[20], fileName[20], delCode[20];
    fstream o1;
    bool found = false;
    int sales, c1, discount, lineCount, i;
    float totalSales, fileSale;

    do{
        totalSales = 0.0;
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
        cout << "\n--- Assist Puchase ---\n";
        cout << "1. View Discount Codes\n";
        cout << "2. Create a Promotional Code\n";
        cout << "3. Delete Promotional Code\n";
        cout << "4. View your Sales Perfomance\n";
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
            found = false;
            cout << "\nEnter new dicount code: ";
            
            cin.getline(discountCode, 20);
            for (i = 0; i < lineCount; i++){
                if(arrayComparison(discountCode, codes[i])){
                    found = true;
                    break;
                }
            }
            if(found){
                cout << "Code already exists!\n";
                break;
            }
            cout << "Enter Discount percentage off: " ;
            cin >> discount;
            if(discount > 20){
                cout << "You are not Authorised to give discount more than 20%\n";
                logActivity(username, "Discount Added", "Failure");
                break;
            }
            o1.open("discount.txt", ios::app);
            if (o1){
                o1 << discountCode << " " << discount << " " << username << endl;
            }
            o1.close(); 
            cout << "\nDiscount added sucessfully!\n"; 
            logActivity(username, "Discount Added", "Sucess");
            break;

            case 3:
                found = false;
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
                if(!arrayComparison(names[i], username)){
                    cout << "This code was not created by you!\n";
                    logActivity(username, "Discount Delete", "Failure");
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
                cout << "\nDiscount code deleted sucessfully!\n"; 
                logActivity(username, "Discount Delete", "Sucess");
                break;

            case 4:
                o1.open("salesreport.txt", ios::in);
                if(o1){
                    while(o1 >> fileName >> fileSale){
                        if (arrayComparison(fileName, username)){
                            totalSales += fileSale;
                        }
                    }
                    o1.close();
                }
                cout << "\nTotal Sales = " << totalSales  << endl;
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
    } while(c1 != 5);
}

/*This function works quite similar to the support one. Here the employees can view the feedbacks customers gave and can then respond to 
those feedbacks if required. The view feature simply displays the content of the feedback file by opening it in 'ios::in' mode. The respond
feature requires the employee to enter the feedback number he wants to respond to, and the input respond is then stored to that specific feedback.*/
void feedback(const char username[]){
    char feedbackName[20], feedbackProduct[20], feedback[150], line[150], response[50];
    fstream o1;
    int c1, lineCount, count, lineNumber;

    do{
        lineCount = 0;
        o1.open("feedback.txt", ios::in);
        if(o1){
            while(o1.getline(line, 200, '\n')){
                lineCount++;
            }
        }
        o1.close();

        char** usernames = new char*[lineCount];
        char** products = new char*[lineCount];
        char** feedbacks = new char*[lineCount];
        char** responses = new char*[lineCount];

        for (int i = 0; i < lineCount; i++) {
            usernames[i] = new char[20];
            products[i] = new char[20];
            feedbacks[i] = new char[50];
            responses[i] = new char[50];
        }
        count = 0;
        o1.open("feedback.txt", ios::in);
        if (o1){            
            while (o1.getline(feedbackName, 20, '|') && o1.getline(feedbackProduct, 20, '|') 
            && o1.getline(feedback, 50, '|') && o1.getline(response, 50, '\n')) {
                copyString(usernames[count], feedbackName);
                copyString(products[count], feedbackProduct);
                copyString(feedbacks[count], feedback);
                copyString(responses[count], response);
                count++;
            }  
            o1.close();              
        }

        cout << "\n--- Feedback ---\n";
        cout << "1. View Feedbacks\n";
        cout << "2. Respond to Feedbacks\n";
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
        
        switch (c1){
        case 1:
            o1.open("feedback.txt", ios::in);
            if (o1){
                cout << endl;
                cout << left << setw(10) << "Username" << setw(15) << "Product" << setw(50) << "Feedback" << setw(50) << "Response" << endl << endl;
                count = 0;
                while(count < lineCount){
                    cout << left << setw(10) << usernames[count] << setw(15) << products[count] << setw(50) << feedbacks[count] << setw(50) << responses[count] << endl << endl;
                    count++;
                }
                o1.close();
            }           
            break;
        
        case 2:
            cout << "Enter Feedback Number to respond to: " ;
            cin >> lineNumber;
            if (lineNumber < 1 || lineNumber > lineCount){
                cout << "Invalid Feedback Number!\n";
                break;
            }
            cout << "Enter your response(Dont use '|' in your message): " << endl;
            
            cin.getline(response, 100);
            copyString(responses[lineNumber - 1], response);
            cout << "Feedback responded sucessfully!\n"; 
            break;
        case 3:
            break;         
        
        default:
            break;
        }

        o1.open("feedback.txt", ios::out);
        if(o1){
            for (int i = 0; i < lineCount; i++)
            {
                o1 << usernames[i] << "|" << products[i] << "|" << feedbacks[i] << "|" << responses[i] << endl;
            }
            o1.close();            
        }

        for (int i = 0; i < lineCount; i++)
        {
            delete[] usernames[i];
            delete[] products[i];
            delete[] feedbacks[i];
            delete[] responses[i];
        }
        delete[] usernames;
        delete[] products;
        delete[] feedbacks;
        delete[] responses;     
        usernames = NULL;
        products = NULL;
        feedbacks = NULL;
        responses = NULL;       
    }while(c1 != 3);
}

/*This function works for employees when they login. The function reads data from catalog file and checks if the quantity of a product is lower
than the se threshold of 10. If quantity is lower than 10, a alret appears that informs of the low quanitty item when employee login*/
void alert(){
    int c1, catalogLineCount=0, count, i;
    fstream o1;
    char catalogProductName[20], catalogCategory[20], fileCatalogProductName[20];
    int catalogPrice, catalogQuantity, catalogProductID, fileCatalogProductID;
    bool found = false;

    cout << "\n--- Alerts ---\n";
    cout << "-------------------------------\n\n";

    catalogLineCount = 0;
    o1.open("catalog.txt", ios::in);
    if (o1)
    {
        while (o1 >> catalogProductName >> catalogPrice >> catalogQuantity >> catalogCategory >> catalogProductID)
        {
            if(catalogQuantity < 10){
                cout << catalogProductName << " quantity low!\n";
            }
            }
        o1.close();
    }
}

