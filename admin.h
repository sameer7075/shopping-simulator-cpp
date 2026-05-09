#ifndef ADMIN_H
#define ADMIN_H

void adminMenu(const char[]);
void accountManagement(const char[]);
void registerUser();
void bulkAddItems(const char[]);
void adminDiscount(const char[]);
void viewActivity();
void analysis();
void generateSalesReport(const char []);
void salesReport();
void inventoryReport();
void generateFeedbackReport();
void topSellingProducts();
void employeeReport();
void auditTrail();
bool checkOtpEnabled(const char []);
void otpMenu(const char[]);
bool verifyOTP();
void otp(const char []);

#endif
