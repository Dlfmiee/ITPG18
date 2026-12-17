/*
 TMF1414 - CAMPUS PRINTING & DOCUMENT SERVICES SYSTEM
 Aidil: structures, main menu and integration
 Batrisyia: add, update and delete services
 Kakak Gwen: new order, billing, receipt and validation
 Mai: file operations and collection status
 Nat: catalog, search, daily history, revenue audit and exit
 Compile: gcc -Wall -Wextra -std=c99 TMF1414_Group_Project.c -o printing_system
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_SERVICES 20
#define MAX_ORDERS 500

/* AIDIL: derived data types */
struct Service {
    char serviceCode[10];
    char serviceName[50];
    float unitPrice;
    char unit[20];
};

struct Order {
    char orderID[30], name[50], studentID[20], serviceCode[10];
    int quantity, copies, isStudent, finishingRequested, collected;
    float unitPrice, subtotal, discount, finishingFee;
    float totalPayable, cashTendered, changeDue;
    char date[9], timestamp[20];
};

struct Service services[MAX_SERVICES] = {
    {"PR01", "Black-and-White Printing", 0.20f, "per page"},
    {"PR02", "Colour Printing", 1.00f, "per page"},
    {"PR03", "Photocopying", 0.15f, "per page"},
    {"PR04", "Spiral Binding", 5.00f, "per document"},
    {"PR05", "Lamination", 2.00f, "per sheet"}
};
int serviceCount = 5;

/* Function prototypes */
void readText(const char prompt[], char text[], int size);
int readInteger(const char prompt[]);
float readAmount(const char prompt[]);
void getCurrentDate(char date[]);
void getCurrentTimestamp(char timestamp[]);
void createFileName(const char date[], char fileName[]);
int validDate(const char date[]);
int findService(const char code[]);
void displayCatalog(void);
void adminMenu(void);
void addService(void);
void updateService(void);
void deleteService(void);
void newPrintOrder(void);
void printReceipt(struct Order order);
int writeOrder(FILE *fp, struct Order order);
int loadOrders(const char fileName[], struct Order orders[], int limit);
int saveOrder(struct Order order);
void searchOrder(void);
void dailyHistory(void);
void updateCollectionStatus(void);
void dailyRevenueAudit(void);
void safeSaveAndExit(void);
void displayMainMenu(void);

/* Shared input validation */
void readText(const char prompt[], char text[], int size)
{
    int len, ch;
    printf("%s", prompt);
    if (fgets(text, size, stdin) == NULL) {
        text[0] = '\0';
        return;
    }
    len = (int)strlen(text);
    if (len > 0 && text[len - 1] == '\n')
        text[len - 1] = '\0';
    else {
        while ((ch = getchar()) != '\n' && ch != EOF) { }
    }
}

int readInteger(const char prompt[])
{
    char input[100], *end;
    long value;
    while (1) {
        readText(prompt, input, sizeof(input));
        value = strtol(input, &end, 10);
        while (isspace((unsigned char)*end)) end++;
        if (end != input && *end == '\0' &&
            value >= -2147483647L && value <= 2147483647L)
            return (int)value;
        printf("Invalid input. Enter a whole number.\n");
    }
}

float readAmount(const char prompt[])
{
    char input[100], *end;
    float value;
    while (1) {
        readText(prompt, input, sizeof(input));
        value = strtof(input, &end);
        while (isspace((unsigned char)*end)) end++;
        if (end != input && *end == '\0' && value >= 0.0f)
            return value;
        printf("Invalid amount. Enter a non-negative number.\n");
    }
}

int validDate(const char date[])
{
    int i;
    if (strlen(date) != 8) return 0;
    for (i = 0; i < 8; i++)
        if (!isdigit((unsigned char)date[i])) return 0;
    return 1;
}

/* MAI: date and file name operations */
void getCurrentDate(char date[])
{
    time_t now = time(NULL);
    struct tm *info = localtime(&now);
    if (info == NULL) {
        strcpy(date, "01012000");
        return;
    }
    sprintf(date, "%02d%02d%04d", info->tm_mday,
            info->tm_mon + 1, info->tm_year + 1900);
}

void getCurrentTimestamp(char timestamp[])
{
    time_t now = time(NULL);
    struct tm *info = localtime(&now);
    if (info == NULL) {
        strcpy(timestamp, "01-01-2000 00:00:00");
        return;
    }
    strftime(timestamp, 20, "%d-%m-%Y %H:%M:%S", info);
}

void createFileName(const char date[], char fileName[])
{
    sprintf(fileName, "Orders_%s.txt", date);
}

/* NAT: service catalog */
void displayCatalog(void)
{
    int i;
    printf("\n========== UNIMAS PRINT CENTRE SERVICE CATALOG ==========\n");
    printf("%-8s %-30s %-12s %-15s\n",
           "CODE", "SERVICE", "PRICE (RM)", "UNIT");
    for (i = 0; i < serviceCount; i++)
        printf("%-8s %-30s RM%-10.2f %-15s\n",
               services[i].serviceCode, services[i].serviceName,
               services[i].unitPrice, services[i].unit);
    printf("=========================================================\n");
}

int findService(const char code[])
{
    int i;
    for (i = 0; i < serviceCount; i++)
        if (strcmp(code, services[i].serviceCode) == 0) return i;
    return -1;
}

/* BATRISIYA: admin CRUD functions, arrays and pointers */
void addService(void)
{
    struct Service *ptr;
    char code[10], serviceName[50], unit[20];
    if (serviceCount >= MAX_SERVICES) {
        printf("Service catalog is full.\n");
        return;
    }
    printf("\n--- ADD SERVICE ---\n");
    readText("Enter service code: ", code, sizeof(code));
    if (strlen(code) == 0 || strchr(code, '|') != NULL ||
        findService(code) != -1) {
        printf("Invalid or duplicate service code.\n");
        return;
    }
    readText("Enter service name: ", serviceName, sizeof(serviceName));
    if (strlen(serviceName) == 0 || strchr(serviceName, '|') != NULL) {
        printf("Invalid service name.\n");
        return;
    }
    readText("Enter unit (e.g. per page): ", unit, sizeof(unit));
    if (strlen(unit) == 0 || strchr(unit, '|') != NULL) {
        printf("Invalid unit.\n");
        return;
    }
    ptr = &services[serviceCount];
    strcpy(ptr->serviceCode, code);
    strcpy(ptr->serviceName, serviceName);
    strcpy(ptr->unit, unit);
    ptr->unitPrice = readAmount("Enter unit price (RM): ");
    serviceCount++;
    printf("Service added successfully.\n");
}

void updateService(void)
{
    char code[10];
    int index;
    struct Service *ptr;
    printf("\n--- UPDATE SERVICE ---\n");
    readText("Enter service code: ", code, sizeof(code));
    index = findService(code);
    if (index == -1) {
        printf("Service not found.\n");
        return;
    }
    ptr = &services[index];
    printf("Current service: %s (RM%.2f)\n",
           ptr->serviceName, ptr->unitPrice);
    readText("Enter new service name: ",
             ptr->serviceName, sizeof(ptr->serviceName));
    if (strlen(ptr->serviceName) == 0 ||
        strchr(ptr->serviceName, '|') != NULL) {
        printf("Invalid name. Update cancelled.\n");
        return;
    }
    ptr->unitPrice = readAmount("Enter new unit price (RM): ");
    readText("Enter new unit: ", ptr->unit, sizeof(ptr->unit));
    if (strlen(ptr->unit) == 0 || strchr(ptr->unit, '|') != NULL) {
        printf("Invalid unit. Update cancelled.\n");
        return;
    }
    printf("Service updated successfully.\n");
}

void deleteService(void)
{
    char code[10];
    int index, i, confirm;
    printf("\n--- DELETE SERVICE ---\n");
    readText("Enter service code: ", code, sizeof(code));
    index = findService(code);
    if (index == -1) {
        printf("Service not found.\n");
        return;
    }
    confirm = readInteger("Confirm deletion? (1=Yes, 0=No): ");
    if (confirm != 1) {
        printf("Deletion cancelled.\n");
        return;
    }
    for (i = index; i < serviceCount - 1; i++)
        services[i] = services[i + 1];
    serviceCount--;
    printf("Service deleted successfully.\n");
}

void adminMenu(void)
{
    int choice;
    do {
        printf("\n--- ADMIN SERVICE MANAGEMENT ---\n");
        printf("1. Add Service\n2. Update Service\n3. Delete Service\n");
        printf("4. Display Catalog\n0. Back\n");
        choice = readInteger("Enter choice: ");
        switch (choice) {
            case 1: addService(); break;
            case 2: updateService(); break;
            case 3: deleteService(); break;
            case 4: displayCatalog(); break;
            case 0: break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 0);
}

/* MAI: pipe-delimited text file operations */
int writeOrder(FILE *fp, struct Order order)
{
    return fprintf(fp,
        "%s|%s|%s|%s|%d|%d|%.2f|%.2f|%.2f|%.2f|%.2f|%.2f|%d|%s\n",
        order.orderID, order.name, order.studentID, order.serviceCode,
        order.quantity, order.copies, order.subtotal, order.discount,
        order.finishingFee, order.totalPayable, order.cashTendered,
        order.changeDue, order.collected, order.timestamp) >= 0;
}

int loadOrders(const char fileName[], struct Order orders[], int limit)
{
    FILE *fp = fopen(fileName, "r");
    char line[512];
    struct Order order;
    int count = 0;
    int fields, i, validLine;

    if (fp == NULL) return 0;

    /* Read one complete line at a time. Invalid/old-format lines are skipped. */
    while (count < limit && fgets(line, sizeof(line), fp) != NULL) {
        fields = sscanf(line,
            "%29[^|]|%49[^|]|%19[^|]|%9[^|]|%d|%d|%f|%f|%f|%f|%f|%f|%d|%19[^\r\n]",
            order.orderID, order.name, order.studentID, order.serviceCode,
            &order.quantity, &order.copies, &order.subtotal, &order.discount,
            &order.finishingFee, &order.totalPayable, &order.cashTendered,
            &order.changeDue, &order.collected, order.timestamp);

        validLine = (fields == 14 && order.quantity > 0 &&
                     order.copies > 0 && order.collected >= 0 &&
                     order.collected <= 1);

        if (validLine) {
            /* Ignore any extra whitespace at the end of the record. */
            for (i = 0; line[i] != '\0'; i++) {
                if (line[i] == '\n' || line[i] == '\r') break;
            }
            if (i == 0) validLine = 0;
        }

        if (validLine) {
            orders[count++] = order;
        }
        /* A malformed record will not prevent later valid records being read. */
    }

    fclose(fp);
    return count;
}

int saveOrder(struct Order order)
{
    FILE *fp;
    char fileName[40];
    createFileName(order.date, fileName);
    fp = fopen(fileName, "a");
    if (fp == NULL) {
        printf("Unable to open order file.\n");
        return 0;
    }
    if (!writeOrder(fp, order)) {
        fclose(fp);
        printf("Unable to write order record.\n");
        return 0;
    }
    if (fclose(fp) != 0) {
        printf("Unable to close order file.\n");
        return 0;
    }
    return 1;
}

/* GWEN: billing and receipt */
void printReceipt(struct Order order)
{
    printf("\n================================================\n");
    printf("             UNIMAS PRINT CENTRE\n");
    printf("                  ORDER RECEIPT\n");
    printf("================================================\n");
    printf("Order ID          : %s\n", order.orderID);
    printf("Date              : %s\n", order.date);
    printf("Timestamp         : %s\n", order.timestamp);
    printf("Customer Name     : %s\n", order.name);
    printf("Student/Staff ID  : %s\n", order.studentID);
    printf("Service Code      : %s\n", order.serviceCode);
    printf("Quantity          : %d\n", order.quantity);
    printf("Number of Copies  : %d\n", order.copies);
    printf("Unit Price        : RM%.2f\n", order.unitPrice);
    printf("Subtotal          : RM%.2f\n", order.subtotal);
    printf("Student Discount  : RM%.2f\n", order.discount);
    printf("Finishing Fee     : RM%.2f\n", order.finishingFee);
    printf("Total Payable     : RM%.2f\n", order.totalPayable);
    printf("Cash Tendered     : RM%.2f\n", order.cashTendered);
    printf("Change Due        : RM%.2f\n", order.changeDue);
    printf("Collection Status : %s\n",
           order.collected ? "Collected" : "Awaiting Collection");
    printf("================================================\n");
}

void newPrintOrder(void)
{
    struct Order order, oldOrders[MAX_ORDERS];
    struct Service *servicePtr;
    char name[50], studentID[20], serviceCode[10], fileName[40];
    int quantity, copies, index, customerType, finishingChoice, count;

    printf("\n========== NEW PRINT ORDER ==========\n");
    readText("Enter customer name: ", name, sizeof(name));
    if (strlen(name) == 0 || strchr(name, '|') != NULL) {
        printf("Invalid customer name.\n");
        return;
    }

    readText("Enter Student/Staff ID: ", studentID, sizeof(studentID));
    if (strlen(studentID) == 0 || strchr(studentID, '|') != NULL) {
        printf("Invalid Student/Staff ID.\n");
        return;
    }

    printf("\n1. Student (10%% discount)\n2. Staff (no discount)\n");
    do {
        customerType = readInteger("Enter customer type: ");
        if (customerType != 1 && customerType != 2)
            printf("Enter 1 or 2.\n");
    } while (customerType != 1 && customerType != 2);

    displayCatalog();
    readText("Enter service code: ", serviceCode, sizeof(serviceCode));
    index = findService(serviceCode);
    if (index == -1) {
        printf("Invalid service code. Order cancelled.\n");
        return;
    }
    servicePtr = &services[index];

    do {
        quantity = readInteger("Enter quantity of pages/units: ");
        if (quantity <= 0) printf("Quantity must be greater than zero.\n");
    } while (quantity <= 0);

    do {
        copies = readInteger("Enter number of copies: ");
        if (copies <= 0) printf("Copies must be greater than zero.\n");
    } while (copies <= 0);

    printf("\nIs finishing requested?\n1. Yes (RM2.00)\n2. No\n");
    do {
        finishingChoice = readInteger("Enter choice: ");
        if (finishingChoice != 1 && finishingChoice != 2)
            printf("Enter 1 or 2.\n");
    } while (finishingChoice != 1 && finishingChoice != 2);

    /* Keep the original member's variable names */
    strcpy(order.name, name);
    strcpy(order.studentID, studentID);
    strcpy(order.serviceCode, serviceCode);
    order.quantity = quantity;
    order.copies = copies;
    order.isStudent = (customerType == 1);
    order.finishingRequested = (finishingChoice == 1);
    order.collected = 0;
    order.unitPrice = servicePtr->unitPrice;

    /* Required billing formulas */
    order.subtotal = order.unitPrice * quantity * copies;
    order.discount = order.isStudent ? order.subtotal * 0.10f : 0.0f;
    order.finishingFee = order.finishingRequested ? 2.00f : 0.0f;
    order.totalPayable = order.subtotal - order.discount + order.finishingFee;

    printf("\nTotal amount due: RM%.2f\n", order.totalPayable);
    do {
        order.cashTendered = readAmount("Enter cash tendered (RM): ");
        if (order.cashTendered < order.totalPayable)
            printf("Insufficient payment. Minimum RM%.2f\n",
                   order.totalPayable);
    } while (order.cashTendered < order.totalPayable);
    order.changeDue = order.cashTendered - order.totalPayable;

    getCurrentDate(order.date);
    getCurrentTimestamp(order.timestamp);
    createFileName(order.date, fileName);
    count = loadOrders(fileName, oldOrders, MAX_ORDERS);
    sprintf(order.orderID, "ORD-%s-%03d", order.date, count + 1);

    printReceipt(order);
    if (saveOrder(order))
        printf("Order saved successfully.\n");
    else
        printf("Order was not saved. Please contact the administrator.\n");
}

/* NAT: search by Order ID or transaction date */
void searchOrder(void)
{
    struct Order orders[MAX_ORDERS];
    char searchID[30], date[9], fileName[40];
    int choice, count, i, found = 0;

    printf("\n========== SEARCH ORDER ==========\n");
    printf("1. Search by Order ID\n2. Search by Date\n");
    choice = readInteger("Enter choice: ");

    if (choice == 1) {
        readText("Enter Order ID: ", searchID, sizeof(searchID));
        readText("Enter date (DDMMYYYY): ", date, sizeof(date));
    } else if (choice == 2) {
        readText("Enter date (DDMMYYYY): ", date, sizeof(date));
    } else {
        printf("Invalid choice.\n");
        return;
    }

    if (!validDate(date)) {
        printf("Invalid date format. Use DDMMYYYY.\n");
        return;
    }

    createFileName(date, fileName);
    count = loadOrders(fileName, orders, MAX_ORDERS);
    for (i = 0; i < count; i++) {
        if (choice == 2 || strcmp(orders[i].orderID, searchID) == 0) {
            /* Date is reconstructed from the date in the file name. */
            strcpy(orders[i].date, date);
            if (orders[i].quantity > 0 && orders[i].copies > 0)
                orders[i].unitPrice = orders[i].subtotal /
                                      (orders[i].quantity * orders[i].copies);
            printReceipt(orders[i]);
            found = 1;
            if (choice == 1) break;
        }
    }
    if (!found) printf("No matching order found.\n");
}

/* NAT: chronological daily order history */
void dailyHistory(void)
{
    struct Order orders[MAX_ORDERS];
    char date[9], fileName[40];
    int count, i;

    readText("Enter date (DDMMYYYY): ", date, sizeof(date));
    if (!validDate(date)) {
        printf("Invalid date format.\n");
        return;
    }
    createFileName(date, fileName);
    count = loadOrders(fileName, orders, MAX_ORDERS);
    if (count == 0) {
        printf("No order history found.\n");
        return;
    }

    printf("\nDAILY ORDER HISTORY: %s\n", date);
    printf("--------------------------------------------------------------------------\n");
    printf("%-22s %-18s %-9s %-6s %-12s %-10s\n",
           "ORDER ID", "CUSTOMER", "SERVICE", "QTY", "TOTAL (RM)", "STATUS");
    for (i = 0; i < count; i++) {
        printf("%-22s %-18.18s %-9s %-6d RM%-10.2f %-10s\n",
               orders[i].orderID, orders[i].name, orders[i].serviceCode,
               orders[i].quantity, orders[i].totalPayable,
               orders[i].collected ? "Collected" : "Pending");
    }
    printf("Total records: %d\n", count);
}

/* MAI: mark order collected and rewrite file safely via temporary file */
void updateCollectionStatus(void)
{
    struct Order orders[MAX_ORDERS];
    char searchID[30], date[9], fileName[40];
    FILE *tempFile;
    int count, i, found = 0, choice;

    readText("Enter Order ID: ", searchID, sizeof(searchID));
    readText("Enter date (DDMMYYYY): ", date, sizeof(date));
    if (!validDate(date)) {
        printf("Invalid date format.\n");
        return;
    }

    createFileName(date, fileName);
    count = loadOrders(fileName, orders, MAX_ORDERS);
    if (count == 0) {
        printf("No order records found.\n");
        return;
    }

    for (i = 0; i < count; i++) {
        if (strcmp(orders[i].orderID, searchID) == 0) {
            found = 1;
            if (orders[i].collected) {
                printf("This order is already collected.\n");
                return;
            }
            printf("Customer: %s\n", orders[i].name);
            choice = readInteger("Mark as collected? (1=Yes, 0=No): ");
            if (choice != 1) {
                printf("Update cancelled.\n");
                return;
            }
            orders[i].collected = 1;
            break;
        }
    }
    if (!found) {
        printf("Order ID not found.\n");
        return;
    }

    tempFile = fopen("TempOrders.txt", "w");
    if (tempFile == NULL) {
        printf("Unable to create temporary file.\n");
        return;
    }
    for (i = 0; i < count; i++) {
        if (!writeOrder(tempFile, orders[i])) {
            fclose(tempFile);
            remove("TempOrders.txt");
            printf("Error writing temporary file.\n");
            return;
        }
    }
    if (fclose(tempFile) != 0) {
        remove("TempOrders.txt");
        printf("Error closing temporary file.\n");
        return;
    }

    if (remove(fileName) != 0) {
        remove("TempOrders.txt");
        printf("Unable to replace original order file.\n");
        return;
    }
    if (rename("TempOrders.txt", fileName) != 0) {
        printf("Rename failed. Updated data remains in TempOrders.txt.\n");
        return;
    }
    printf("Order marked as collected successfully.\n");
}

/* NAT: daily revenue and most frequently ordered service */
void dailyRevenueAudit(void)
{
    struct Order orders[MAX_ORDERS];
    char date[9], fileName[40];
    int frequency[MAX_SERVICES] = {0};
    int count, pending = 0, i, j, mostIndex = -1, highest = 0;
    float revenue = 0.0f;

    readText("Enter date (DDMMYYYY): ", date, sizeof(date));
    if (!validDate(date)) {
        printf("Invalid date format.\n");
        return;
    }
    createFileName(date, fileName);
    count = loadOrders(fileName, orders, MAX_ORDERS);
    if (count == 0) {
        printf("No records found for this date.\n");
        return;
    }

    for (i = 0; i < count; i++) {
        revenue += orders[i].totalPayable;
        if (!orders[i].collected) pending++;
        for (j = 0; j < serviceCount; j++) {
            if (strcmp(orders[i].serviceCode, services[j].serviceCode) == 0) {
                frequency[j]++;
                break;
            }
        }
    }
    for (i = 0; i < serviceCount; i++) {
        if (frequency[i] > highest) {
            highest = frequency[i];
            mostIndex = i;
        }
    }

    printf("\n========== DAILY REVENUE AUDIT ==========\n");
    printf("Date                         : %s\n", date);
    printf("Total paid orders            : %d\n", count);
    printf("Total daily service revenue  : RM%.2f\n", revenue);
    printf("Orders awaiting collection   : %d\n", pending);
    if (mostIndex >= 0)
        printf("Most frequently ordered      : %s (%s), %d order(s)\n",
               services[mostIndex].serviceName,
               services[mostIndex].serviceCode, highest);
    else
        printf("Most frequently ordered      : No matching service\n");
    printf("=========================================\n");
}

/* NAT: orders are saved immediately after payment; updates rewrite the file */
void safeSaveAndExit(void)
{
    printf("\nAll completed orders have been saved to their date files.\n");
    printf("Collection status changes are saved when updated.\n");
    printf("Thank you for using UNIMAS Print Centre.\n");
}

/* AIDIL: main menu and integration */
void displayMainMenu(void)
{
    printf("\n================================================\n");
    printf("       UNIMAS PRINT CENTRE ORDER SYSTEM\n");
    printf("================================================\n");
    printf("1. Display Service Catalog\n");
    printf("2. Admin Service Management\n");
    printf("3. New Print Order and Payment\n");
    printf("4. Search Order\n");
    printf("5. Daily Order History\n");
    printf("6. Update Order Collection Status\n");
    printf("7. Daily Revenue Audit\n");
    printf("0. Safe Save and Exit\n");
    printf("================================================\n");
}

int main(void)
{
    int choice;
    do {
        displayMainMenu();
        choice = readInteger("Enter your choice: ");
        switch (choice) {
            case 1: displayCatalog(); break;
            case 2: adminMenu(); break;
            case 3: newPrintOrder(); break;
            case 4: searchOrder(); break;
            case 5: dailyHistory(); break;
            case 6: updateCollectionStatus(); break;
            case 7: dailyRevenueAudit(); break;
            case 0: safeSaveAndExit(); break;
            default: printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 0);
    return 0;
}