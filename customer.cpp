#include "utility.h"
#include "customer.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <ctime>
#include <cstdlib>
using namespace std;



/*This the the main menu displayed when a customer logs in. It displays the available options and calls the appropiate function based on the
user choice*/
void customerMenu(const char username[]) {
    int c1;
    fstream o1;

    do{
        cout << "\n--- Customer Menu ---\n";
        cout << "1. View Catalog\n";
        cout << "2. Manage Cart\n";
        cout << "3. Checkout\n";
        cout << "4. Wishlist\n";
        cout << "5. View Order History and Give Feedback\n";
        cout << "6. Request Support\n";
        cout << "7. Logout\n";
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
                viewCatalog();
                break;
            case 2:
                manageCart(username);
                break;            
            case 3:
                checkout(username);
                break;
            case 4:
                wishlist(username);
                break;
            case 5:
                historyAndFeedback(username);
                break;
            case 6:
                supportRequest(username);
                break;
            case 7:
                break;
            default:
                cout << "\nInvalid Input!\n"; 
                break;
        }
    }while(c1 != 7);
}

/*This is a function available to customer that displays the cart menu. It gives a few cart management options and then performs the appropiate
based on the users choice. For the editing of the cart I have used dynamic memory allocation. With each iteration the number of lines in the 
cart are read and dynaic arrays of that specific size are created. For adding new items in the cart I simply check if the entered product 
is actually a product in the catalog. Next I check if required quantity is available in the stock. It conditions met I append the cart file
and add this new item. For editing a product or deleting a product, I have used the dynamic arrays. The data of cart would already be stored in
these arrays, I perform the required function in these arrays. For updating I simply edit these arrays, and for deletion I mark the name of
that product with '0'. When rewiting these updating dynamic arrays back to the file I make sure to skip the products named '0'. For viewing the 
cart is simple view the contents of the file in 'ios::in' mode.*/
void manageCart(const char username[]) {
    int c1, lineCount = 0;
    fstream o1, o2;
    char productName[20], fileUsername[20];
    int productQuantity, productPrice, catalogProductID;
    bool productFound = false;
    int catalogPrice, catalogQuantity;
    char catalogName[20], catalogCategory[20];
    float totalPrice = 0.0;

    do {
        o1.open("cart.txt", ios::in);
        if (o1) {
            while (o1 >> productName >> productQuantity >> productPrice >> fileUsername) {
                lineCount++;
            }
            o1.close();
        }

        char** products = new char*[lineCount];
        int* quantities = new int[lineCount];
        char** users = new char*[lineCount];
        int* productPrices = new int[lineCount];

        for (int i = 0; i < lineCount; i++) {
            products[i] = new char[20];
            users[i] = new char[20];
        }

        o1.open("cart.txt", ios::in);
        int count = 0;
        if (o1) {
            while (o1 >> productName >> productQuantity >> productPrice >> fileUsername) {
                copyString(products[count], productName);
                quantities[count] = productQuantity;
                copyString(users[count], fileUsername); 
                productPrices[count] = productPrice;
                count++;
            }
            o1.close();
        }

        cout << "\n--- Manage Cart ---\n";
        cout << "1. Add Items\n";
        cout << "2. Remove\n";
        cout << "3. Update\n";
        cout << "4. View Cart\n";
        cout << "5. Go Back\n";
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
            cout << "Enter product name: ";
            cin.getline(productName, 20);
            productFound = false;
            o2.open("catalog.txt", ios::in);
            if (o2) {
                while (o2 >> catalogName >> catalogPrice >> catalogQuantity >> catalogCategory >> catalogProductID) {
                    if (arrayComparison(catalogName, productName)) { 
                        productFound = true;
                        break;
                    }
                }
                o2.close();
            }
            if (!productFound) {
                cout << "Product does not exist!\n";
                break;
            }

            cout << "Enter product Quantity: ";
            cin >> productQuantity;

            if (productQuantity > catalogQuantity) {
                cout << "Not enough quantity available in stock!\n";
                break;
            }

            o1.open("cart.txt", ios::app);
            if (o1) {
                o1 << productName << " " << productQuantity << " " << catalogPrice << " " << username << endl;
                cout << "Item added successfully.\n";
            }
            o1.close();
            break;

        case 2:
            
            cout << "Enter product name to remove: ";
            cin.getline(productName, 20);

            for (int i = 0; i < count; i++) {
                if (arrayComparison(products[i], productName) && arrayComparison(users[i], username)) {
                    copyString(products[i], "0"); 
                    cout << "Item removed successfully.\n";
                    break;
                }
            }

            o1.open("cart.txt", ios::out);
            if (o1) {
                for (int i = 0; i < count; i++) {
                    if (!arrayComparison(products[i], "0")) { 
                        o1 << products[i] << " " << quantities[i] << " " << productPrices[i] << " " << users[i] << endl;
                    }
                }
                o1.close();
            }
            break;

        case 3:
            
            cout << "Enter product name to update: ";
            cin.getline(productName, 20);
            cout << "Enter new quantity: ";
            cin >> productQuantity;

            for (int i = 0; i < count; i++) {
                if (arrayComparison(products[i], productName) && arrayComparison(users[i], username)) {
                    quantities[i] = productQuantity;
                    cout << "Item updated successfully.\n";
                    break;
                }
            }

            o1.open("cart.txt", ios::out);
            if (o1) {
                for (int i = 0; i < count; i++) {
                    if (!arrayComparison(products[i], "0")) { 
                        o1 << products[i] << " " << quantities[i] << " " << productPrices[i] << " " << users[i] << endl;
                    }
                }
                o1.close();
            }
            break;

        case 4:
            totalPrice = 0.0;
            cout << "\n--- Your Cart ---\n";
            cout << left
                << setw(20) << "Name"
                << setw(15) << "Quantity"
                << setw(15) << "Price"
                << endl << endl;
            o1.open("cart.txt", ios::in);
            if (o1) {
                while (o1 >> productName >> productQuantity >> productPrice >> fileUsername) {
                    if (arrayComparison(fileUsername, username)) {
                        cout << setw(20) << productName
                            << setw(15) << productQuantity
                            << setw(15) << productPrice
                            << endl;
                        totalPrice += productPrice * productQuantity;
                    }
                }
            }
            cout << "\nTotal = " << totalPrice << endl << endl;
            o1.close();
            break;

        case 5:
            return;

        default:
            cout << "\nInvalid Input!\n";
            break;
        }


        for (int i = 0; i < lineCount; i++) {
            delete[] products[i];
            delete[] users[i];
        }
        delete[] products;
        delete[] quantities;
        delete[] users;
        delete[] productPrices;
        products = NULL;
        quantities = NULL;
        users = NULL;
        productPrices = NULL;

    } while (c1 != 5);
}

/*This is the checkout function available to customers. It gives a few options to the customer and then proforms the appropiate process based 
on user choice. Again here I have used dynamic arrays to manipulate various files used. The same logic for line counting and creation is used.
The user is given the option to apply discount codes stored in discount.txt file. The perecentage of these discounts is decreased from the
total price. If a purchase is confirmed, the quantities of the items purchased are updated in the catalog.txt file. This update is done
in the dynamic arrays. Here all the details of a order are stored in a orders.txt file, with the time of purchase also stored usig the gettime
function declared before.*/
int checkout(const char username[]) {
    double totalPrice = 0.0, discountPercentage = 0.0, finalPrice = 0.0;
    fstream o1, o2;
    char productName[20], fileUsername[20], code[20], fileCode[20], currentTime[26], discountEmployee[20];
    int productQuantity, productPrice, c1, cartLineCount, catalogLineCount;
    char catalogProductName[20], catalogCategory[20], cartProductName[20], cartUsername[20];
    int catalogPrice, catalogQuantity, catalogProductID, cartPrice, cartQuantity;

    do    {
        cartLineCount = 0;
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

        for (int i = 0; i < catalogLineCount; i++)
        {
            catalogProductNames[i] = new char[20];
            catalogCategories[i] = new char[20];
        }

        o1.open("cart.txt", ios::in);
        if (o1)
        {
            while (o1 >> cartProductName >> cartQuantity >> cartPrice >> cartUsername)
            {
                cartLineCount++;
            }
            o1.close();
        }

        char **cartProducts = new char *[cartLineCount];
        int *cartQuantities = new int[cartLineCount];
        char **cartUsers = new char *[cartLineCount];
        int *cartProductPrices = new int[cartLineCount];

        for (int i = 0; i < cartLineCount; i++)
        {
            cartProducts[i] = new char[20];
            cartUsers[i] = new char[20];
        }

        o1.open("cart.txt", ios::in);
        int count = 0;
        if (o1)
        {
            while (o1 >> cartProductName >> cartQuantity >> cartPrice >> cartUsername)
            {
                copyString(cartProducts[count], cartProductName);
                cartQuantities[count] = cartQuantity;
                cartProductPrices[count] = cartPrice;
                copyString(cartUsers[count], cartUsername);
                count++;
            }
            o1.close();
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

        cout << "\n--- Checkout ---\n";
        cout << "1. Review cart\n";
        cout << "2. Apply Discount Code\n";
        cout << "3. Confirm Purchase\n";
        cout << "4. Go back\n";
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
            if (finalPrice == 0.0)
            {
                totalPrice = 0.0;
                cout << endl;
                cout << left
                     << setw(20) << "Name"
                     << setw(15) << "Quantity"
                     << setw(15) << "Price"
                     << endl
                     << endl;
                o1.open("cart.txt", ios::in);
                if (o1)
                {
                    while (o1 >> productName >> productQuantity >> productPrice >> fileUsername)
                    {
                        if (arrayComparison(fileUsername, username))
                        {
                            cout << setw(20) << productName
                                 << setw(15) << productQuantity
                                 << setw(15) << productPrice
                                 << endl;
                            totalPrice += productPrice * productQuantity;
                        }
                    }
                }
                cout << "\nTotal = " << totalPrice << endl << endl;
                o1.close();

                finalPrice = totalPrice;
            }
            else
            {
                cout << endl;
                cout << left
                     << setw(20) << "Name"
                     << setw(15) << "Quantity"
                     << setw(15) << "Price"
                     << endl
                     << endl;
                o1.open("cart.txt", ios::in);
                if (o1)
                {
                    while (o1 >> productName >> productQuantity >> productPrice >> fileUsername)
                    {
                        if (arrayComparison(fileUsername, username))
                        {
                            cout << setw(20) << productName
                                 << setw(15) << productQuantity
                                 << setw(15) << productPrice
                                 << endl;
                        }
                    }
                    o1.close();
                }
                cout << "\nTotal = " << finalPrice << endl << endl;
            }
            break;

        case 2:
            o1.open("cart.txt", ios::in);
                if (o1)
                {
                    while (o1 >> productName >> productQuantity >> productPrice >> fileUsername)
                    {
                        if (arrayComparison(fileUsername, username))
                        {
                            totalPrice += productPrice * productQuantity;
                        }
                    }
                }
                o1.close();
                finalPrice = totalPrice;
            if (finalPrice == totalPrice)
            {
                cout << "Enter discount code: ";
                        
                cin.getline(code, 20); 

                o2.open("discount.txt", ios::in);
                if (o2)
                {
                    bool validCode = false;
                    while (o2 >> fileCode >> discountPercentage >> discountEmployee)
                    { 
                        if (arrayComparison(code, fileCode))
                        {
                            validCode = true;
                            cout << "Discount code applied" << endl;
                            discountPercentage = discountPercentage / 100.0; // If the entered code is valid convert it to a decimal
                            break;
                        }
                    }
                    if (!validCode)
                    {
                        o2.close();
                        cout << "Invalid discount code!" << endl;
                        break;
                    }
                }
                o2.close();

                finalPrice -= finalPrice * discountPercentage;
                cout << "\nTotal after discount = " << finalPrice << endl << endl;
                o2.open("salesreport.txt", ios::app);
                if (o2){
                    o2 << discountEmployee << " " << finalPrice << endl;
                    o2.close();
                }
            }
            else
            {
                cout << "Discount has already been applied!" << endl
                     << endl;
            }
            break;

        case 3:
            if (finalPrice == 0.0)
            {
                totalPrice = 0.0;
                cout << endl;
                cout << left << setw(20) << "Name" << setw(15) << "Quantity" << setw(15) << "Price" << endl << endl;
                o1.open("cart.txt", ios::in);
                if (o1)
                {
                    while (o1 >> productName >> productQuantity >> productPrice >> fileUsername)
                    {
                        if (arrayComparison(fileUsername, username))
                        {
                            cout << setw(20) << productName << setw(15) << productQuantity << setw(15) << productPrice << endl;
                            totalPrice += productPrice * productQuantity;
                        }
                    }
                }
                cout << "\nTotal = " << totalPrice << endl
                     << endl;
                o1.close();
                finalPrice = totalPrice;
            }
            else
            {
                cout << "\nTotal = " << finalPrice << endl
                     << endl;
            }
            cout << "Final Total: " << finalPrice << endl;
            cout << "\nConfirming purchase...\n";
            o1.open("cart.txt", ios::in);
            o2.open("orders.txt", ios::app);
            if (o1 && o2)
            {
                getCurrentDateTime(currentTime);
                while (o1 >> cartProductName >> cartQuantity >> cartPrice >> cartUsername)
                {
                    if (arrayComparison(cartUsername, username))
                    {
                        o2 << cartProductName << "|" << cartQuantity << "|" << cartPrice << "|" << finalPrice << "|" << currentTime << "|" << cartUsername << endl;
                        for (int i = 0; i < catalogLineCount; i++)
                        {
                            if (arrayComparison(catalogProductNames[i], cartProductName))
                            {
                                catalogQuantities[i] -= cartQuantity; 
                            }
                        }
                        for (int i = 0; i < cartLineCount; i++)
                        {
                            if (arrayComparison(cartUsers[i], cartUsername))
                            {
                                copyString(cartUsers[i], "0");
                            }
                        }
                    }
                }
            }
            o1.close();
            o2.close();
            o1.open("cart.txt", ios::out);
            o2.open("catalog.txt", ios::out);
            if (o1)
            {
                for (int i = 0; i < cartLineCount; i++)
                {
                    if (!arrayComparison(cartUsers[i], "0"))
                    { 
                        o1 << cartProducts[i] << " " << cartQuantities[i] << " " << cartProductPrices[i] << " " << cartUsers[i] << endl;
                    }
                }
                o1.close();
            }
            if (o2)
            {
                for (int i = 0; i < catalogLineCount; i++) {
                    o2 << catalogProductNames[i] << " " << catalogPrices[i] << " " << catalogQuantities[i] << " " << catalogCategories[i] << " " << catalogProductIDs[i] << endl;
                }
                o2.close();
            }

            break;

        case 4:
            
            break;

        default:
            cout << "Invalid Choice! \n"; 
            break;
        }
        for (int i = 0; i < catalogLineCount; i++) {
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

        for (int i = 0; i < cartLineCount; i++) {
            delete[] cartProducts[i];
            delete[] cartUsers[i];
        }
        delete[] cartProducts;
        delete[] cartQuantities;
        delete[] cartUsers;
        delete[] cartProductPrices;
        cartProducts = NULL;
        cartQuantities = NULL;
        cartUsers = NULL;
        cartProductPrices = NULL;

    } while (c1 != 4 && c1 != 3); 
    return finalPrice;
}

/*This feature allows the user to manage his wishlist. For adding a item I check if it is a product in the catalog and then store it in the
wishlist with the users name. For removing a item I have used dynamic arrays which are loaded with the data every iteration. If a item is
removed I mark it with '0' and is later skipped when reqriting back to the file. For viewwing I simple view all the content of the file in 
'ios::in' mode.*/
void wishlist(const char username[]){

    int c1, lineCount = 0;
    fstream o1, o2;
    char productName[20], fileUsername[20];
    int productQuantity, productPrice, catalogProductID;
    bool productFound = false;
    int catalogPrice, catalogQuantity, wishlistPrice;
    char catalogName[20], catalogCategory[20], wishlistName[20], wishlistUsername[20];
    float totalPrice = 0.0;

    do {
        o1.open("wishlist.txt", ios::in);
        if (o1) {
            while (o1 >> productName >>  productPrice >> fileUsername) {
                lineCount++;
            }
            o1.close();
        }

        char** products = new char*[lineCount];
        char** users = new char*[lineCount];
        int* productPrices = new int[lineCount];

        for (int i = 0; i < lineCount; i++) {
            products[i] = new char[20];
            users[i] = new char[20];
        }

        o1.open("wishlist.txt", ios::in);
        int count = 0;
        if (o1) {
            while (o1 >> productName >> productPrice >> fileUsername) {
                copyString(products[count], productName); 
                copyString(users[count], fileUsername); 
                productPrices[count] = productPrice;
                count++;
            }
            o1.close();
        }

        cout << "\n--- Wishlist ---\n";
        cout << "1. Add Items\n";
        cout << "2. Remove\n";
        cout << "3. View Wishlist\n";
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

        switch (c1) {
        case 1:
            
            cout << "Enter product name: ";
            cin.getline(productName, 20);
            productFound = false;
            o2.open("catalog.txt", ios::in);
            if (o2) {
                while (o2 >> catalogName >> catalogPrice >> catalogQuantity >> catalogCategory >> catalogProductID) {
                    if (arrayComparison(catalogName, productName)) { 
                        productFound = true;
                        break;
                    }
                }
                o2.close();
            }
            if (!productFound) {
                cout << "Product does not exist!\n";
                break;
            }

            o1.open("wishlist.txt", ios::app);
            if (o1) {
                o1 << productName << " " << catalogPrice << " " << username << endl;
                cout << "Item added successfully.\n";
            }
            o1.close();
            break;

        case 2:
            
            cout << "Enter product name: ";
            cin.getline(productName, 20);
            productFound = false;
            o2.open("wishlist.txt", ios::in);
            if (o2) {
                while (o2 >> wishlistName >> wishlistPrice >> wishlistUsername) {
                    if (arrayComparison(wishlistName, productName) && arrayComparison(wishlistUsername, username)) { 
                        productFound = true;
                        break;
                    }
                }
                o2.close();
            }
            if (!productFound) {
                cout << "Product does not exist!\n";
                break;
            }

            for (int i = 0; i < count; i++) {
                if (arrayComparison(products[i], productName) && arrayComparison(users[i], username)) {
                    copyString(products[i], "0"); // Mark the product as removed
                    cout << "Item removed successfully.\n";
                    break;
                }
            }

            o1.open("wishlist.txt", ios::out);
            if (o1) {
                for (int i = 0; i < count; i++) {
                    if (!arrayComparison(products[i], "0")) { // Skip removed products
                        o1 << products[i] << " " << productPrices[i] << " " << users[i] << endl;
                    }
                }
                o1.close();
            }
            break;

        case 3:

            cout << "\n--- Your Wishlist ---\n";
            cout << left
                << setw(20) << "Name"
                << setw(15) << "Price"
                << endl << endl;
            o1.open("wishlist.txt", ios::in);
            if (o1) {
                while (o1 >> wishlistName >> wishlistPrice >> wishlistUsername) {
                    if (arrayComparison(wishlistUsername, username)) {
                        cout << setw(20) << wishlistName
                            << setw(15) << wishlistPrice
                            << endl;
                    }
                }
            }
            o1.close();
            break;
            

        case 4:
            
            break;

        default:
            cout << "\nInvalid Input!\n";
            break;
        }

        for (int i = 0; i < lineCount; i++) {
            delete[] products[i];
            delete[] users[i];
        }
        delete[] products;
        delete[] users;
        delete[] productPrices;
        products = NULL;
        users = NULL;
        productPrices = NULL;
    } while (c1 != 4);
}

/*In this function user can view his past purchases and give feedback on products. Orders are viewed form orders.txt file of only the logged in
user and fedbacks are appended with username, productname and feedback into the feedback.txt file.*/
void historyAndFeedback(const char username[]) {
    int c1;
    fstream o1;
    char orderName[20], orderUsername[20], productName[20], feedback[100], orderTime[26], orderQuantity[5], orderPrice[10], orderFinalPrice[10];
    bool productFound, firstOrder = true;

    do {
        cout << "\n--- Order History and Feedback ---\n";
        cout << "1. View Your Order History\n";
        cout << "2. Give Feedback on Orders\n";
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
            cout << "\n--- Your Orders ---\n";
            o1.open("orders.txt", ios::in);
            if (o1) {
                char prevTime[26] = "";
                bool finalPricePrinted = false; 

                while (o1.getline(orderName, 20, '|') && o1.getline(orderQuantity, 5, '|') && o1.getline(orderPrice, 10, '|') 
                        && o1.getline(orderFinalPrice, 10, '|') && o1.getline(orderTime, 26, '|') && o1.getline(orderUsername, 20, '\n')) {
                    if (arrayComparison(orderUsername, username)) {
                        if (!arrayComparison(prevTime, orderTime)) {
                            cout << "\nPurchase Time: " << orderTime << endl;
                            cout << left << setw(20) << "Product Name" << setw(10) << "Quantity" << setw(10) << "Price" << setw(15) << "Total Price" << endl;
                            cout << "---------------------------------------------------" << endl;
                            copyString(prevTime, orderTime);
                            finalPricePrinted = false;
                        }

                        if (!finalPricePrinted) {
                            cout << left << setw(20) << orderName << setw(10) << orderQuantity << setw(10) << orderPrice << setw(15) << orderFinalPrice << endl;
                            finalPricePrinted = true; 
                        }
                        else{
                            cout << left << setw(20) << orderName << setw(10) << orderQuantity << setw(10) << orderPrice << endl;
                        }
                    }
                }
                o1.close();
            } 
            break;

        case 2:
            cout << "Enter Product Name to Give Feedback: ";
            
            cin.getline(productName, 20);
            productFound = false;
            o1.open("orders.txt", ios::in);
            if (o1) {
                while (o1.getline(orderName, 20, '|') && o1.getline(orderQuantity, 5, '|') && o1.getline(orderPrice, 10, '|') 
                        && o1.getline(orderFinalPrice, 10, '|') && o1.getline(orderTime, 26, '|') && o1.getline(orderUsername, 20, '\n')) {
                    if (arrayComparison(orderUsername, username) && arrayComparison(productName, orderName)) {
                        productFound = true;
                        break;
                    }
                }
                o1.close();
            }
            if (!productFound) {
                cout << "You do not have this product in your history!\n";
                break;
            }
            cout << "Enter feedback (Don't use '|' in your comment): ";
            cin.getline(feedback, 100);

            o1.open("feedback.txt", ios::app);
            if (o1) {
                o1 << username << "|" << productName << "|" << feedback << "|" << endl;
                cout << "Thank you for your feedback\n";
                o1.close();
            } else {
                cout << "Error: Unable to open feedback.txt file." << endl;
            }
            break;

        case 3:
            break;

        default:
            cout << "\nInvalid Input!\n";
            break;
        }
    } while (c1 != 3);
}

/*Support request is a small feature in which users can send a message in the support.txt file. The user can view his past messages
as these are stored with hus username. These messages can be viewed and responded by the employees aswell. The feature can also serve as a small
messaging platform between customers and employees.*/
void supportRequest(const char username[]){
    fstream o1;
    char message[100], fileusername[20], status[10], response[100];
    int c1;

    do{
        cout << "\n--- Support Request ---\n";
        cout << "1. Send a message\n";
        cout << "2. View Messages\n";
        cout << "3. Go back\n";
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
                cout << "Enter message(Dont use '|' in your message): " ;
                cin.getline(message, 100);
                o1.open("support.txt", ios::app);
                if (o1){
                    o1 << username << "|" << message << "|" << "pending" << "|" << endl;
                    o1.close();
                }
                cout << "Message sent sucessfully\n";
                break;
            
            case 2:
                cout << "\n--- Your Requests ---\n";
                o1.open("support.txt", ios::in);
                if(o1){
                    cout << left << setw(50) << "Message" << setw(20) << "Status" << setw(50) << "Response" << endl << endl;
                    while(o1.getline(fileusername, 20, '|') && o1.getline(message, 50, '|') && o1.getline(status, 20, '|') && o1.getline(response, 50, '\n') ){
                        if(arrayComparison(fileusername, username)){
                            cout << left << setw(50) << message << setw(20) << status << setw(50) << response << endl;
                        }
                    }
                    o1.close();
                }

                break;

            case 3:
                break;
            
            default:
                cout << "\nInvalid Input!\n"; 
                break;
        }
    } while (c1 != 3);
}

/*This function registers a new customer. It allows the user to enter his new credentials, encrypts this information and then 
stores this information in the users.txt file*/
void customerRegister(){
    char username[20], password[20], role[20];
    fstream o1;
    char encryptedUsername[20], encryptedPassword[20], encryptedRole[20];

    cout << "Registring as New Customer\n";
    cout << "Employee and Admin accounts can only be registered by Admins\n";

    cout << "\nEnter a new username: ";
    cin.getline(username, 20);
    while (usernameExists(username)) {
        cout << "Username already taken!\n";
        cout << "Enter username: ";
        cin.getline(username, 20);
    }

    cout << "Enter a new password: ";
    cin.getline(password, 20);

    // Open the file in append mode to save the new users
    o1.open("users.txt", ios::app);
    if (!o1) {
        cout << "Error opening users file!\n";
        return;
    }

    encryptMessage(username, "help", encryptedUsername);
    encryptMessage(password, "help", encryptedPassword);
    encryptMessage("Customer", "help", encryptedRole);

    // Save the new user details
    o1 << encryptedUsername << " " << encryptedPassword << " " << encryptedRole << endl;
    o1.close();

    cout << "\nRegistration successful! You can now Login\n";
}