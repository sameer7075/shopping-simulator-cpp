# SecureShop - C++ Console Shopping Simulator

## Project Overview
SecureShop is a console-based shopping simulator built in C++ for a university Programming Fundamentals course. The system models a role-based shopping workflow with three user types:
- Customer
- Employee
- Admin

The application is fully file-driven and uses plain text storage for users, catalog data, carts, orders, discounts, support tickets, feedback, logs, and audit records.

## Tech Stack
- Language: C++
- Paradigm: Procedural programming with modular source files
- Data Storage: File-based persistence using `.txt` files
- Core Libraries Used:
  - `<iostream>` for console interaction
  - `<fstream>` for file input/output
  - `<iomanip>` for formatted tabular output
  - `<ctime>` and `<cstdlib>` for timestamps and OTP generation
- Memory Handling: Manual dynamic arrays (`new[]` / `delete[]`) for editable file-backed data operations

## Features
Only features currently implemented in code are listed below.

### Authentication and Access Control
- Role-based login for Customer, Employee, and Admin
- Customer self-registration
- Admin-created account registration for any role (Customer/Employee/Admin)
- Encrypted credential storage and verification (custom printable-ASCII character cipher)
- Optional Admin 2FA (OTP) with enable/disable preferences
- Login activity logging with timestamp and success/failure status

### Catalog and Product Discovery
- View full catalog with product details (name, price, quantity, category, product ID)
- Catalog filtering by:
  - Category
  - Price range
  - Availability
- Product search by:
  - Name
  - Product ID

### Customer Operations
- Cart management:
  - Add items (catalog validation and stock check)
  - Remove items
  - Update quantities
  - View cart and total
- Checkout flow:
  - Review cart
  - Apply discount code
  - Confirm purchase
  - Write order records with timestamp
  - Update inventory quantities after purchase
- Wishlist management:
  - Add items
  - Remove items
  - View wishlist
- Order history viewing per customer
- Product feedback submission (for purchased items)
- Support request messaging and status viewing
- Announcement viewing at login

### Employee Operations
- Support request management:
  - View customer requests
  - Respond to requests
  - Mark requests as resolved
- Inventory management access
- Assisted purchase tools:
  - View discount codes
  - Create promotional codes (up to 20% discount limit)
  - Delete own promotional codes
  - View personal sales contribution
- Feedback management:
  - View feedback
  - Respond to feedback
- Announcement management
- Low-stock alert display on login

### Admin Operations
- Account management:
  - View accounts
  - Add account
  - Remove account
  - Change user role
  - Manage own 2FA setting
- Full inventory management access
- Bulk catalog item import
- Discount management:
  - View/create/delete discount codes
  - Reduce product price directly
- Announcement management
- Activity log viewing with filters:
  - All activity
  - By month
  - By date
- Analysis and reporting:
  - Sales report (today or specific date)
  - Inventory report (with low-stock indicator)
  - Feedback report
  - Top 3 selling products (overall or by month)
  - Employee performance report
- Audit trail viewing with filters:
  - All logs
  - By month
  - By date

## How to Compile and Run
### Prerequisites
- A C++ compiler with C++11+ support (GCC/G++ or Clang++)
- Windows PowerShell, CMD, or any terminal

### Compile (Windows / MinGW g++)
```bash
g++ main.cpp customer.cpp employee.cpp admin.cpp utility.cpp -o shopping-simulator
```

### Run
```bash
./shopping-simulator
```

On Windows Command Prompt, you can also run:
```bash
shopping-simulator.exe
```

## Role in Project
This was a solo project developed as part of a Programming Fundamentals university course. I designed and implemented the complete system, including role-based workflows, file-based data persistence, authentication/encryption logic, reporting modules, and console interaction flows.
