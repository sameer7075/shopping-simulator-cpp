#include "utility.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <ctime>
#include <cstdlib>
using namespace std;

/*This is a encrypt char function that combines with the encryptMessage function to encrypt characters one by one. It only handles the 
printable ascii range and also excludes spaces. The increment in the message is decided by the keyword and stored in position. 
The purpose of subtracting 33 is to start the counting from 0 temporarily so that later modulo of 95 could be taked to ensure that the 
final encrypted character is also within the printable range. Once this is ensured 33 is added back to the character and returned.*/
char encryptChar(char messageChar, char keywordChar) {
    int position;
    
    if (messageChar < 33 || messageChar > 126) {
        return messageChar; 
    }

    position = keywordChar - 33;
    return (((messageChar - 33 + position) % 95) + 33); 
}

/*This is a decrypt char function that combines with the decryptMessage function to decrypt characters one by one. Mainly the same logic is
the same as encryptchar. Here instead of adding th position to the message it is subtracted. The only step made here is the addition of 95 as well.
This is to make sure that once the position is subtracted from the keyword, the keyword does not gets negative. The modulo by 95 ensures
that this does not have a effect on the final decrypted character*/
char decryptChar(char encryptedChar, char keywordChar) {
    int position;
    
    if (encryptedChar < 33 || encryptedChar > 126) {
        return encryptedChar; 
    }

    position = keywordChar - 33; 
    return (((encryptedChar - 33 - position + 95) % 95) + 33); 
}

/*This function takes the array to be encrypted passed as message, a keyword used to encrpt the message, and 3rd array in which the final 
encrypted message would be stored. The encryption works by extracting the characters of the message one by one and extracting the 
characters of the keyword one by one and passing them into the encrypt char function. The function also handles the case where the length
of keyword might be shorter than the length of message. In this case the keyword keeps wrapping back to its first character untill the whole 
message is encrypted.*/
void encryptMessage(const char message[], const char keyword[], char encryptedMessage[]) {
    char messageChar, keywordChar;
    int c = 0, mlength = 0, klength = 0;

    while (message[mlength] != '\0') {
        mlength++;
    }
    while (keyword[klength] != '\0') {
        klength++;
    }

    while (c < mlength) {
        messageChar = message[c];
        keywordChar = keyword[c % klength];
        
        encryptedMessage[c] = encryptChar(messageChar, keywordChar);
        c++;
    }
    encryptedMessage[c] = '\0';
}

/*This function uses the same logic as encryptMessage, but instead of encrypting characters on by one it decrypts them using decryptChar function.*/
void decryptMessage(const char encryptedMessage[], const char keyword[], char decryptedMessage[]) {
    char messageChar, keywordChar;
    int c = 0, emlength = 0, klength = 0;

    while (encryptedMessage[emlength] != '\0') {
        emlength++;
    }
    while (keyword[klength] != '\0') {
        klength++;
    }

    while (c < emlength) {
        messageChar = encryptedMessage[c];
        keywordChar = keyword[c % klength];
        
        decryptedMessage[c] = decryptChar(messageChar, keywordChar);
        c++;
    }
    decryptedMessage[c] = '\0';
}

/*This function takes two character arrays and performs a comparison if both contain the same data. The function returns a boolean value
based on this*/
bool arrayComparison(const char arr1[], const char arr2[]) {
    int i = 0;
    while (arr1[i] != '\0' && arr2[i] != '\0') {
        if (arr1[i] != arr2[i]) {
            return false;
        }
        i++;
    }
    // final step to make sure that both the arrays end at the same index, in other words, both have same elements but also same length.
    return arr1[i] == '\0' && arr2[i] == '\0';
}

/*This is the function used to display the contents of a character array. It outputs the elements untill the null terminator or the length of 
character array is reached*/
void displayArray(const char arr[], int size){
    for (int i = 0; i < size && arr[i] != '\0'; i++)
    {
        cout << arr[i];
    }
    return;
}

/*This function takes two character arrays as parameters. These arrays contain data of dates and time. It compares only the date part
of the passed parameters as the index at which dates are stored is known.*/
bool compareDate(const char arr1[], const char arr2[]){
    int i=0;
    bool flag = true;

    while(i < 10){
        if (arr1[i] != arr2[i]){
            flag = false;
            break;
        }
        i++;
    }
    return flag;
}

/*This function takes two character arrays as parameters. These arrays contain data of dates and time. It compares only the month part
of the passed parameters as the index at which months are stored is known.*/
bool compareMonth(const char arr1[], const char arr2[]){
    int i=4;
    bool flag = true;
    if(arr1[4] != arr2[0]){
        flag = false;
    }
    else if(arr1[5] != arr2[1]){
        flag = false;
    }
    else if(arr1[6] != arr2[2]){
        flag = false;
    }
    return flag;
}

/*This function converts a character array, which is expected to contain a number, and convert it to a integer. The function extracts the 
characters of the array one by one checks if they are integers by checking against ascii values. If they are valid integers the character 
0 is subtracted from them. Because doing this would subtract the ascii value of 0 from that character making it a actual integer required. 
A simple mathematical formula of multiplying by 10 and then adding this value is used, to combine these characters into the final result.*/
int charToInt(const char arr[]) {
    int result = 0;
    int i = 0;

    while (arr[i] != '\0') {
        if (arr[i] >= '0' && arr[i] <= '9') {
            result = result * 10 + (arr[i] - '0');
        } else {
            cout << "Invalid character in input\n";
            return 0;
        }
        i++;
    }
    return result;
}

/*This function uses the ctime library to store the current time in seconds in a variable names now of data type time_t. The function ctime
converts this time in seconds to a humand readable format with day date and time. A pointer variable is used to store this because the function
ctime always returns a address. Finaly this readable date and time is sored character by character in a array passed as paramenete. This 
array is is also ended with '\0' to ensure proper termination of the array*/
void getCurrentDateTime(char currentTme[]) {
    time_t now = time(0);

    int i = 0;
    char* time_str = ctime(&now);  
    
    while (time_str[i] != '\0' && time_str[i] != '\n') {  
        currentTme[i] = time_str[i];
        i++;
    }
    currentTme[i] = '\0';  
}

/*This is a function that takes pointers to two character arrays as parameters, and then copies the content of the second array(i.e src) into the
first array(i.e dest)*/
void copyString(char dest[], const char src[]) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';  
}

/*This function opens the catalog.txt file and displays all its content, meaning the items available in the catalog. The format of the file
is known as seperated by spaces, so read process is simple.*/
void viewCatalog(){
    fstream o1;
    char name[20], category[20];
    int price, quantity, productID;
    int c1;

    o1.open("catalog.txt", ios::in);
    if (!o1){
        cout << "Error opening catalog file!\n";
        return;
    }
    cout << "\n--- Catalog ---\n" ;
    cout << left << setw(20) << "Name" << setw(15) << "Price" << setw(15) << "Quantity" << setw(20) << "Category" << setw(15) << "Product ID" << endl << endl;
    while (o1 >>  name >> price >> quantity  >> category >> productID) {
        cout << setw(20) << name;
        cout << setw(15) << price;
        cout << setw(15) << quantity;
        cout << setw(20) << category;
        cout << setw(15) << productID << endl;
    }
    o1.close();
    
    filter();
}

/*This function is called within the viewcatalog function. It gives the users a few options to filter and then view products according to 
requirements.*/
void filter(){
    fstream o1;
    char name[20], category[20], productID[20], userCategory[20], searchName[20], searchID[20];
    int c1, priceLB, priceUB, quantity, price;

    do{
        cout << "\n1. Filter by Category\n";
        cout << "2. Filter by Price Range\n";
        cout << "3. Filter by Availability\n";
        cout << "4. Search by Name\n";
        cout << "5. Search by ID\n";
        cout << "6. Go back\n";
        cout << "Enter your choice: ";
        cin >> c1;
        if(cin.fail()){
            cout << "\nInvalid Input!\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }
        cin.ignore(1000, '\n');

        o1.open("catalog.txt", ios::in);
        if (!o1){
            cout << "Error opening catalog file!\n";
            return;
        }

        switch (c1)
        {
            case 1:
                
                cout << "Enter Category: " ;
                cin.getline(userCategory, 20);
                cout << endl;
                cout << left 
                << setw(20) << "Name" 
                << setw(15) << "Price" 
                << setw(15) << "Quantity" 
                << setw(20) << "Category" 
                << setw(15) << "Product ID" 
                << endl << endl;
                while(o1 >> name >> price >> quantity >> category >> productID){
                    if (arrayComparison(userCategory, category)){
                        cout << setw(20) << name
                        << setw(15) << price
                        << setw(15) << quantity
                        << setw(20) << category
                        << setw(15) << productID
                        << endl;
                    }
                }
                break;

            case 2:
                cout << "Enter Minimum Price: ";
                cin >> priceLB;
                cout << "Enter Maximum Price: ";
                cin >> priceUB;
                cout << endl;
                cout << left 
                << setw(20) << "Name" 
                << setw(15) << "Price" 
                << setw(15) << "Quantity" 
                << setw(20) << "Category" 
                << setw(15) << "Product ID" 
                << endl << endl;
                while(o1 >> name >> price >> quantity >> category >> productID){
                    if (price >= priceLB && price <= priceUB){
                        cout << setw(20) << name
                        << setw(15) << price
                        << setw(15) << quantity
                        << setw(20) << category
                        << setw(15) << productID
                        << endl;
                    }
                }
                break;
            
            case 3:
                cout << endl;
                cout << left 
                << setw(20) << "Name" 
                << setw(15) << "Price" 
                << setw(15) << "Quantity" 
                << setw(20) << "Category" 
                << setw(15) << "Product ID" 
                << endl << endl;
                while(o1 >> name >> price >> quantity >> category >> productID){
                    if (quantity > 0){
                        cout << setw(20) << name
                        << setw(15) << price
                        << setw(15) << quantity
                        << setw(20) << category
                        << setw(15) << productID
                        << endl;
                    }
                }
                break;

            case 4:
                cout << "Enter Product Name: ";
                cin.getline(searchName, 20);
                cout << endl;
                cout << left 
                << setw(20) << "Name" 
                << setw(15) << "Price" 
                << setw(15) << "Quantity" 
                << setw(20) << "Category" 
                << setw(15) << "Product ID" 
                << endl << endl;
                while(o1 >> name >> price >> quantity >> category >> productID){
                    if (arrayComparison(searchName, name)){
                        cout << setw(20) << name
                        << setw(15) << price
                        << setw(15) << quantity
                        << setw(20) << category
                        << setw(15) << productID
                        << endl;
                    }
                }
                break;
            case 5:
                cout << "Enter Product ID: " ;
                cin.getline(searchID, 20);
                cout << endl;
                cout << left 
                << setw(20) << "Name" 
                << setw(15) << "Price" 
                << setw(15) << "Quantity" 
                << setw(20) << "Category" 
                << setw(15) << "Product ID" 
                << endl << endl;
                while(o1 >> name >> price >> quantity >> category >> productID){
                    if (arrayComparison(searchID, productID)){
                        cout << setw(20) << name
                        << setw(15) << price
                        << setw(15) << quantity
                        << setw(20) << category
                        << setw(15) << productID
                        << endl;
                    }
                }
                break;
            case 6:
                break;
            default:
                cout << "Invalid choice!\n";
                break;
        }
        o1.close();
    
    } while(c1 != 6);
    return;
}

/*This funciton is used to by employees and admins to view create and delete announcements. For viewing the conten to announcement file is read 
in ios::in mode. Next new announcements can be created which are appended to the announcement file. For deleting a announcement dynamic arrays are 
used which are loaded in every iteration. The announcement number to be deleted is input and then the respective announcement is maked '0'. This
marked annaouncement is deleted when data from dynamic arrays is being rewritten back to the file.*/
void manageAnnouncement(){
    char announcement[50], line[50];
    fstream o1;
    int c1, c2, lineCount, i;

    do {
        lineCount = 0;
        o1.open("announcement.txt", ios::in);
        if(o1){
            while(o1.getline(announcement, 50, '\n')){
                lineCount++;
            }
            o1.close();
        }

        char** announcements = new char*[lineCount];

        for (i = 0; i < lineCount; i++)
        {
            announcements[i] = new char[50];
        }
        i = 0;
        o1.open("announcement.txt", ios::in);
        if(o1){
            while(o1.getline(announcement, 50, '\n')){
                copyString(announcements[i], announcement);
                i++;
            }
            o1.close();
        }

        cout << "\n--- Announcement Management ---\n";
        cout << "1. View Announcements\n";
        cout << "2. Create Announcement\n";
        cout << "3. Delete Announcement\n";
        cout << "4. Go Back\n";
        cout << "Enter Your Choice: " ;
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
            viewNotifications();
            break;
            case 2:
                cout << "\nEnter your message: " ;
                cin.getline(announcement, 50, '\n');

                o1.open("announcement.txt", ios::app);
                if (o1){
                    o1 << announcement << endl;
                    cout << "\nAnnouncement made sucessfully\n";
                    o1.close();
                }
                break;
            
            case 3:
                cout << "Enter Announcement number you want to delete: " ;
                cin >> c2;
                if (c2 < 1 || c2 > lineCount){
                    cout << "Invalid Announcement Number!\n";
                    break;
                }
                copyString(announcements[c2 - 1] , "0");
                o1.open("announcement.txt", ios::out);
                if(o1){
                    for (int i = 0; i < lineCount; i++)
                    {
                        if ( !arrayComparison(announcements[i], "0") ){
                            o1 << announcements[i] << endl;
                        }
                    }
                    o1.close();
                    cout << "\nAnnouncement deleted sucessfully!\n";
                }
                break;
            
            case 4:
                break;
            
            default:
                break;

        }

    
    for (i = 0; i < lineCount; i++)
    {
        delete[] announcements[i];
    }
    delete[] announcements;

    } while(c1 != 4);
}

/*This function is used to display announcements when a customer logs in. The funciton simply reads the content of announcement file and outputs
them. */
void viewNotifications(){
    fstream o1;
    char announcement[50];

    cout << "\n--- Notifications ---\n";
    o1.open("announcement.txt", ios::in);
    if (o1){
        cout << endl;
        while(o1.getline(announcement, 50, '\n')){
            cout << announcement << endl;
        }
        o1.close();
    }
}

/*This function is used in variuous places in the program. It takes the username of person performing the action, the action he performs and
the status(i.e failure or sucess) as parameters. These parameters are appended into the activitylog file. Important events like logins, inventory
updates and discount updates are stored using this function. The function also uses the previously mention function of getcurrentdatetime, and 
stores the time of action as well.*/
void logActivity(const char username[], const char action[], const char status[]){
    fstream o1;
    char currentTime[26];

    o1.open("ActivityLogs.txt", ios::app);
    if (o1){
        getCurrentDateTime(currentTime);
        o1 << currentTime << "|" << username << "|" << action << "|" << status << endl;
        o1.close();
    }
}

/*This function takes a integer product id of a item, and then verifies if this is a actual product id of a item in the catalog.txt file. The
function returns a boolean value based on this.*/
bool idExists(int id) {
    char catalogProductName[20], catalogCategory[20];
    int catalogPrice, catalogQuantity, catalogProductID;
    fstream o1;
    o1.open("catalog.txt", ios::in);
    if (!o1) {
        cout << "Error opening catalog file!\n";
        return false;
    }
    while (o1 >> catalogProductName >> catalogPrice >> catalogQuantity >> catalogCategory >> catalogProductID) {
        if (id == catalogProductID) {
            o1.close();
            return true;
        }
    }
    o1.close();
    return false;
}

/*This function takes the name of a item in a character array, and then verifies if this is a actual name of a item in the catalog.txt file. The
function returns a boolean value based on this.*/
bool catalogNameExists(const char productName[]) {
    char catalogProductName[20], catalogCategory[20];
    int catalogPrice, catalogQuantity, catalogProductID;
    fstream o1;
    o1.open("catalog.txt", ios::in);
    if (!o1) {
        cout << "Error opening catalog file!\n";
        return false;
    }
    while (o1 >> catalogProductName >> catalogPrice >> catalogQuantity >> catalogCategory >> catalogProductID) {
        if (arrayComparison(productName, catalogProductName)) {
            o1.close();
            return true;
        }
    }
    o1.close();
    return false;
}

/*This a function used by employees and admins. The function allows adding new products by appending the catalog file. Items can be edited 
through dynamic memory, which are loaded at every iteration with the catalog data. Items can be removed by marking there respoective name is the
dynamic arrays with '0'. These marked itmes are skipped when data is being rewritten back to the file from the dynamic arrays. The update stock
allows to quickly restock a item again done through dynaic arrays. Finally the whole inventory could be viewed by simply reading the data of
catalog file.*/
void inventoryManagement(const char username[]){
    int c1, catalogLineCount=0, count, i;
    fstream o1;
    char catalogProductName[20], catalogCategory[20], fileCatalogProductName[20];
    int catalogPrice, catalogQuantity, catalogProductID, fileCatalogProductID;
    bool found = false;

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
            while (o1 >> catalogProductName >> catalogPrice >> catalogQuantity >> catalogCategory >> catalogProductID)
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

        cout << "\n--- Inventory Management ---\n";
        cout << "1. Add Item\n";
        cout << "2. Edit Item\n";
        cout << "3. Remove Item\n";
        cout << "4. Update Stock Levels\n";
        cout << "5. View Inventory\n";
        cout << "6. Go Back\n";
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
            cout << "Enter Name of new Item: " ;
            cin.getline(catalogProductName, 20);
            while (catalogNameExists(catalogProductName)) {
                cout << "Name already exists!\n";
                cout << "Enter Name of new Item: " ;
                cin.getline(catalogProductName, 20);
            }
            cout << "Enter Price of new Item: " ;
            cin >> catalogPrice;
            cout << "Enter Quantity of new Product: " ;
            cin >> catalogQuantity;
            
            cout << "Enter Category of new Item: " ;
            cin.getline(catalogCategory, 20);
            cout << "Enter Product ID of new Item: " ;
            cin >> catalogProductID;
            while (idExists(catalogProductID)) {
                cout << "ID already exists!\n";
                cout << "Enter Product ID of new Item: " ;
                cin >> catalogProductID;
            }
            o1.open("catalog.txt", ios::app);
            if (o1){
                o1 << catalogProductName << " " << catalogPrice << " " << catalogQuantity << " " << catalogCategory << " " << catalogProductID << endl;
                cout << "Product added sucessfully\n";
                o1.close();
            }
            cout << "\nProduct added sucessfully\n";
            logActivity(username, "Inventory Update", "Sucess");
            break;

        case 2:
            i = 0;
            found = false;
            cout << "Enter Name of Item to edit: ";
            cin.getline(catalogProductName, 20);
            o1.open("catalog.txt", ios::in);
            if (o1){
                for (i = 0; i < catalogLineCount; i++)
                {
                    o1 >> fileCatalogProductName >> catalogPrice >> catalogQuantity >> catalogCategory >> catalogProductID;
                    if (arrayComparison(fileCatalogProductName, catalogProductName)){
                        found = true;
                        break;
                    }
                }
                o1.close();
            }
            if (!found){
                cout << "Product Not Found!\n";
                break;
            }
            cout << "Enter new Name of Item: " ;
            cin.getline(catalogProductName, 20);
            while (catalogNameExists(catalogProductName) && !arrayComparison(fileCatalogProductName, catalogProductName)) {
                cout << "Name already exists!\n";
                cout << "Enter new Name of Item: " ;
                cin >> catalogProductID;
            }
            cout << "Enter new Price of Item: " ;
            cin >> catalogPrice;
            cout << "Enter new Quantity of Product: " ;
            cin >> catalogQuantity;
            
            cout << "Enter new Category of Item: " ;
            cin.getline(catalogCategory, 20);
            cout << "Enter new Product ID of Item: " ;
            cin >> catalogProductID;
            while (idExists(catalogProductID) && catalogProductID != fileCatalogProductID) {
                cout << "ID already exists!\n";
                cout << "Enter new Product ID of Item: " ;
                cin >> catalogProductID;
            }
            copyString(catalogProductNames[i], catalogProductName);
            catalogPrices[i] = catalogPrice;
            catalogQuantities[i] = catalogQuantity;
            copyString(catalogCategories[i], catalogCategory);
            catalogProductIDs[i] = catalogProductID;
            o1.open("catalog.txt", ios::out);
            if (o1)
            {
                for (i = 0; i < catalogLineCount; i++) {
                    if (!arrayComparison(catalogProductNames[i], "0")){
                        o1 << catalogProductNames[i] << " " << catalogPrices[i] << " " << catalogQuantities[i] << " " << catalogCategories[i] << " " << catalogProductIDs[i] << endl;
                    }
                }
                o1.close();
            }
            cout << "\nProduct edited sucessfully\n";
            logActivity(username, "Inventory Update", "Sucess");
            break;

        case 3:
            found = false;
            i = 0;
            cout << "Enter Name of Item to delete: ";
            cin.getline(catalogProductName, 20);
            o1.open("catalog.txt", ios::in);
            if (o1){
                for (i = 0; i < catalogLineCount; i++)
                {
                    o1 >> fileCatalogProductName >> catalogPrice >> catalogQuantity >> catalogCategory >> catalogProductID;
                    if (arrayComparison(fileCatalogProductName, catalogProductName)){
                        found = true;
                        copyString(catalogProductNames[i], "0");
                        cout << "Product Deleted sucessfully\n";
                        break;
                    }
                }
                o1.close();
            }
            if (!found){
                cout << "Product Not Found!\n";
                break;
            }
            o1.open("catalog.txt", ios::out);
            if (o1)
            {
                for (i = 0; i < catalogLineCount; i++) {
                    if (!arrayComparison(catalogProductNames[i], "0")){
                        o1 << catalogProductNames[i] << " " << catalogPrices[i] << " " << catalogQuantities[i] << " " << catalogCategories[i] << " " << catalogProductIDs[i] << endl;
                    }
                }
                o1.close();
            }
            cout << "\nProduct deleted sucessfully\n";
            logActivity(username, "Inventory Update", "Sucess");
            break;
        
        case 4:
            i = 0;
            found = false;
            cout << "Enter Name of Item to update stock level: ";
            cin.getline(catalogProductName, 20);
            o1.open("catalog.txt", ios::in);  
            if (o1){
                for (i = 0; i < catalogLineCount; i++)
                {
                    o1 >> fileCatalogProductName >> catalogPrice >> catalogQuantity >> catalogCategory >> catalogProductID;
                    if (arrayComparison(fileCatalogProductName, catalogProductName)){
                        found = true;
                        break;
                    }
                }
                o1.close();
            }
            if (!found){
                cout << "Product Not Found!\n";
                break;
            }
            cout << "Enter new Quantity of Product: " ;
            cin >> catalogQuantity;
            
            catalogQuantities[i] = catalogQuantity;
            o1.open("catalog.txt", ios::out);
            if (o1)
            {
                for (i = 0; i < catalogLineCount; i++) {
                    //if (!arrayComparison(catalogProductNames[i], "0")){
                        o1 << catalogProductNames[i] << " " << catalogPrices[i] << " " << catalogQuantities[i] << " " << catalogCategories[i] << " " << catalogProductIDs[i] << endl;
                    //}
                }
                o1.close();
                cout << "\nQuantity updated sucessfully\n";
            }
            logActivity(username, "Inventory Update", "Sucess");
            break;

        case 5:
            viewCatalog();
            break;

        case 6:
            break;

        default:
            cout << "Invalid Input! \n";
            break;
        }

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


    }while(c1 != 6);
}

/*Thi function is used to push important events into the audit.txt file. It is used in important changes like Discount creations, bulk imports, 
account management. The function stores the respective Admin's name, action, affected resource and the time of changes into the file 
for later review.*/
void pushAuditLog(const char username[], const char action[], const char target[]){
    char currentTime[26];
    fstream o1;

    getCurrentDateTime(currentTime);
    o1.open("audit.txt", ios::app);
    if(o1){
        o1 << username << "|" << action << "|" << target << "|" << currentTime << endl;
        o1.close();
    }
}

/*This function takes the name of a user in a character array, and then verifies if this is a actual username of a user in the users.txt file. The
function returns a boolean value based on this.*/
bool usernameExists(const char username[]) {
    char storedUsername[20], storedPassword[20], storedRole[20], decryptedUsername[20];
    fstream o1;
    o1.open("users.txt", ios::in);
    if (!o1) {
        cout << "Error opening users file!\n";
        return false;
    }
    while (o1 >> storedUsername >> storedPassword >> storedRole) {
        decryptMessage(storedUsername, "help", decryptedUsername);
        if (arrayComparison(username, decryptedUsername)) {
            o1.close();
            return true;
        }
    }
    o1.close();
    return false;
}

/* Function to authenticate a user. This function reads the stored username, password and role from users.txt file,
 decrypts the information and then compares with the information passed in the funciton */
bool authenticate(const char role[], const char username[], const char password[]) {
    char storedUsername[20], storedPassword[20], storedRole[20];
    char decryptedUsername[20], decryptedPassword[20], decryptedRole[20];
    fstream o1;

    o1.open("users.txt", ios::in);
    if (!o1) {
        cout << "Error opening users file!\n";
        return false;
    }

    while (o1 >> storedUsername >> storedPassword >> storedRole) {
            decryptMessage(storedUsername, "help", decryptedUsername);
            decryptMessage(storedPassword, "help", decryptedPassword);
            decryptMessage(storedRole, "help", decryptedRole);

        if (arrayComparison(username, decryptedUsername) && arrayComparison(password, decryptedPassword) && arrayComparison(role, decryptedRole)){
            o1.close();
            return true;
        }
    }
    o1.close();
    return false;
}









