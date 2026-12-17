/*
 * TMF1414 Introduction to Programming - Semester 1, 2026/2027
 * Project : Campus Printing & Document Services System (UNIMAS)
 * File    : LGXX_GroupXX.c
 *
 * Group Members & Modules:
 *   1. Aidil (Leader) : Structs, Default Catalog Init, Main Menu Loop, Input
 * Helpers
 *   2. Batrisyia      : Admin Service Management (Add / Update / Delete)
 *   3. Kakak Gwen     : New Print Order, Billing Engine, Payment & Receipt
 *   4. Mai            : File Operations (fopen/fclose/fprintf/fscanf) &
 * Collection Status
 *   5. Nat            : Service Catalog Display, Search, Daily Audit & Safe
 * Save/Exit
 *
 * Compile: gcc -Wall -Wextra -std=c11 -o print_system LGXX_GroupXX.c
 */

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>


/* ============================================================================
 * PART 1: AIDIL — DERIVED DATA TYPES (STRUCTS)
 * ============================================================================
 */

/* Represents one printing/document service in the catalog */
typedef struct {
  char code[10];        /* e.g., PR01 */
  char name[40];        /* e.g., Black-and-White Printing */
  char description[80]; /* Short service description */
  float unitPrice;      /* Unit price in RM */
  char unit[20];        /* e.g., "per page", "per document", "per sheet" */
} Service;

/*
 * Represents one customer transaction record.
 * Pipe-delimited format in Orders_DDMMYYYY.txt (9 fields):
 * orderID|customerName|userID|serviceCode|quantity|copies|totalPaid|status|timestamp
 */
typedef struct {
  char orderID[20];      /* Unique ID, e.g., ORD001 */
  char customerName[50]; /* Full name (spaces allowed, no '|') */
  char userID[20];       /* Student / Staff ID */
  char serviceCode[10];  /* Matches Service.code */
  int quantity;          /* Pages, documents, or sheets */
  int copies;            /* Number of copies */
  float totalPaid;       /* Net charge + finishing fee */
  char status[15];       /* "Pending" or "Collected" */
  char timestamp[25];    /* e.g., "24-12-2026 14:30" */
} Order;

/* ============================================================================
 * FUNCTION PROTOTYPES (ALL MODULES)
 * ============================================================================
 */

/* --- Aidil: Initialization, Main Menu & Input Validation Helpers --- */
void initDefaultServices(Service *services, int *serviceCount);
void displayMainMenu(const char *currentDate);
void clearInputBuffer(void);
void pauseScreen(void);
int isValidDateStr(const char *dateStr);
void promptSessionDate(char *dateOut, int bufferSize);
void readDateOrDefault(char *dateOut, int bufferSize, const char *defaultDate);
int readIntInRange(const char *prompt, int minVal, int maxVal);
char readYesNo(const char *prompt);

/* --- Batrisyia: Admin Service Management (CRUD) --- */
void adminManageServices(Service *services, int *serviceCount, int maxServices);
void addService(Service *services, int *serviceCount, int maxServices);
void updateService(Service *services, int serviceCount);
void deleteService(Service *services, int *serviceCount);

/* --- Kakak Gwen: New Print Order, Billing Engine & Receipt --- */
void placeNewOrder(const Service *services, int serviceCount, Order *orders,
                   int *orderCount, int maxOrders, const char *dateStr);

/* --- Mai: File Operations & Order Collection Status --- */
int loadServicesFromFile(Service *services, int *serviceCount, int maxServices);
int saveServicesToFile(const Service *services, int serviceCount);
int appendOrderToFile(const Order *order, const char *dateStr);
int loadOrdersFromFile(Order *orders, int maxOrders, const char *dateStr);
int saveAllOrdersToFile(const Order *orders, int orderCount,
                        const char *dateStr);
void manageOrderCollection(Order *orders, int maxOrders,
                           const char *defaultDate);

/* --- Nat: Catalog Display, Search, Daily Revenue Audit & Safe Exit --- */
void displayServiceCatalog(const Service *services, int serviceCount);
void searchOrderRecords(Order *orders, int maxOrders, const char *defaultDate);
void displayDailyAudit(const Service *services, int serviceCount, Order *orders,
                       int maxOrders, const char *defaultDate);
void saveAndExit(const Service *services, int serviceCount);

/* ============================================================================
 * PART 1: AIDIL — MAIN FUNCTION & MENU LOOP
 * ============================================================================
 */
int main(void) {
  Service services[50];
  Order orders[500];
  int serviceCount = 0;
  int orderCount = 0;
  int choice;
  char currentDate[12];

  printf("============================================================\n");
  printf("   UNIMAS CAMPUS PRINTING & DOCUMENT SERVICES SYSTEM\n");
  printf("============================================================\n\n");

  /* Load saved service catalog if Services.txt exists; else initialize
   * PR01-PR05 */
  if (!loadServicesFromFile(services, &serviceCount, 50)) {
    initDefaultServices(services, &serviceCount);
    printf("[Info] Loaded %d default services into catalog.\n", serviceCount);
  } else {
    printf("[Info] Loaded %d services from Services.txt.\n", serviceCount);
  }

  /* Prompt for active operating date (DDMMYYYY) */
  promptSessionDate(currentDate, (int)sizeof(currentDate));

  /* Load any existing orders for the active date */
  orderCount = loadOrdersFromFile(orders, 500, currentDate);
  if (orderCount < 0) {
    orderCount = 0;
    printf("[Info] No existing log for %s. A new file will be created on first "
           "order.\n",
           currentDate);
  } else {
    printf("[Info] Loaded %d existing order(s) from Orders_%s.txt.\n",
           orderCount, currentDate);
  }

  /* Continuous interactive console menu loop */
  do {
    displayMainMenu(currentDate);
    choice = readIntInRange("Enter your choice (1-7): ", 1, 7);

    switch (choice) {
    case 1:
      displayServiceCatalog(services, serviceCount);
      pauseScreen();
      break;

    case 2:
      placeNewOrder(services, serviceCount, orders, &orderCount, 500,
                    currentDate);
      pauseScreen();
      break;

    case 3:
      manageOrderCollection(orders, 500, currentDate);
      /* Refresh active session array in case another date was loaded */
      orderCount = loadOrdersFromFile(orders, 500, currentDate);
      if (orderCount < 0) {
        orderCount = 0;
      }
      pauseScreen();
      break;

    case 4:
      adminManageServices(services, &serviceCount, 50);
      pauseScreen();
      break;

    case 5:
      displayDailyAudit(services, serviceCount, orders, 500, currentDate);
      orderCount = loadOrdersFromFile(orders, 500, currentDate);
      if (orderCount < 0) {
        orderCount = 0;
      }
      pauseScreen();
      break;

    case 6:
      searchOrderRecords(orders, 500, currentDate);
      orderCount = loadOrdersFromFile(orders, 500, currentDate);
      if (orderCount < 0) {
        orderCount = 0;
      }
      pauseScreen();
      break;

    case 7:
      saveAndExit(services, serviceCount);
      break;

    default:
      printf("[Error] Invalid option selected.\n");
      break;
    }
  } while (choice != 7);

  return 0;
}

/* Initializes the 5 standard campus print services using pointer traversal */
void initDefaultServices(Service *services, int *serviceCount) {
  Service *ptr = services;

  strcpy(ptr->code, "PR01");
  strcpy(ptr->name, "Black-and-White Printing");
  strcpy(ptr->description, "Standard A4 monochrome printing");
  ptr->unitPrice = 0.20f;
  strcpy(ptr->unit, "per page");
  ptr++;

  strcpy(ptr->code, "PR02");
  strcpy(ptr->name, "Colour Printing");
  strcpy(ptr->description, "Full-colour A4 inkjet/laser printing");
  ptr->unitPrice = 1.00f;
  strcpy(ptr->unit, "per page");
  ptr++;

  strcpy(ptr->code, "PR03");
  strcpy(ptr->name, "Photocopying");
  strcpy(ptr->description, "Fast single/double-sided photocopying");
  ptr->unitPrice = 0.15f;
  strcpy(ptr->unit, "per page");
  ptr++;

  strcpy(ptr->code, "PR04");
  strcpy(ptr->name, "Spiral Binding");
  strcpy(ptr->description, "Plastic comb/spiral binding with cover");
  ptr->unitPrice = 5.00f;
  strcpy(ptr->unit, "per document");
  ptr++;

  strcpy(ptr->code, "PR05");
  strcpy(ptr->name, "Lamination");
  strcpy(ptr->description, "Protective glossy pouch lamination");
  ptr->unitPrice = 2.00f;
  strcpy(ptr->unit, "per sheet");

  *serviceCount = 5;
}

void displayMainMenu(const char *currentDate) {
  printf("\n============================================================\n");
  printf("   MAIN MENU   |   Active Log: Orders_%s.txt\n", currentDate);
  printf("============================================================\n");
  printf("  1. Browse Service Catalog & Prices\n");
  printf("  2. Place New Print Order & Payment\n");
  printf("  3. Order Collection & Status Management\n");
  printf("  4. Admin: Manage Services (Add / Update / Delete)\n");
  printf("  5. Daily Order History & Revenue Audit\n");
  printf("  6. Search Transaction Records (Order ID / Date)\n");
  printf("  7. Save & Exit\n");
  printf("============================================================\n");
}

/* Clears leftover characters in stdin up to newline or EOF */
void clearInputBuffer(void) {
  int ch;
  while ((ch = getchar()) != '\n' && ch != EOF) {
    /* Discard remaining characters */
  }
}

void pauseScreen(void) {
  printf("\nPress Enter to continue...");
  clearInputBuffer();
}

/* Validates DDMMYYYY calendar date including leap years */
int isValidDateStr(const char *dateStr) {
  int daysInMonth[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  int i, day, month, year;

  if (strlen(dateStr) != 8) {
    return 0;
  }
  for (i = 0; i < 8; i++) {
    if (!isdigit((unsigned char)dateStr[i])) {
      return 0;
    }
  }

  day = (dateStr[0] - '0') * 10 + (dateStr[1] - '0');
  month = (dateStr[2] - '0') * 10 + (dateStr[3] - '0');
  year = (dateStr[4] - '0') * 1000 + (dateStr[5] - '0') * 100 +
         (dateStr[6] - '0') * 10 + (dateStr[7] - '0');

  if (month < 1 || month > 12 || year < 2000 || year > 2100) {
    return 0;
  }
  if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) {
    daysInMonth[1] = 29;
  }
  if (day < 1 || day > daysInMonth[month - 1]) {
    return 0;
  }
  return 1;
}

/* Prompts user for the active session date at program startup */
void promptSessionDate(char *dateOut, int bufferSize) {
  char temp[32];

  while (1) {
    printf("Enter active order date (DDMMYYYY, e.g., 24122026): ");
    if (fgets(temp, (int)sizeof(temp), stdin) == NULL) {
      strcpy(dateOut, "24122026");
      return;
    }
    if (strchr(temp, '\n') == NULL) {
      clearInputBuffer();
    }
    temp[strcspn(temp, "\r\n")] = '\0';

    if (isValidDateStr(temp) && (int)strlen(temp) < bufferSize) {
      strcpy(dateOut, temp);
      return;
    }
    printf(
        "[Error] Invalid date. Please enter 8 digits in DDMMYYYY format.\n\n");
  }
}

/* Lets user press Enter for defaultDate or enter another valid DDMMYYYY date */
void readDateOrDefault(char *dateOut, int bufferSize, const char *defaultDate) {
  char temp[32];

  while (1) {
    printf("Enter date (DDMMYYYY) [Press Enter for %s]: ", defaultDate);
    if (fgets(temp, (int)sizeof(temp), stdin) == NULL) {
      strcpy(dateOut, defaultDate);
      return;
    }
    if (strchr(temp, '\n') == NULL) {
      clearInputBuffer();
    }
    temp[strcspn(temp, "\r\n")] = '\0';

    if (temp[0] == '\0') {
      strcpy(dateOut, defaultDate);
      return;
    }
    if (isValidDateStr(temp) && (int)strlen(temp) < bufferSize) {
      strcpy(dateOut, temp);
      return;
    }
    printf("[Error] Invalid date. Use DDMMYYYY (e.g., 24122026).\n");
  }
}

/* Reusable validated integer reader rejecting letters and trailing junk */
int readIntInRange(const char *prompt, int minVal, int maxVal) {
  int value, result, nextChar;

  while (1) {
    printf("%s", prompt);
    result = scanf("%d", &value);

    if (result == EOF) {
      return maxVal;
    }
    if (result == 1) {
      nextChar = getchar();
      if (nextChar == '\n' || nextChar == EOF) {
        if (value >= minVal && value <= maxVal) {
          return value;
        }
        printf("[Error] Please enter a number between %d and %d.\n", minVal,
               maxVal);
      } else {
        clearInputBuffer();
        printf("[Error] Invalid input. Enter a whole number only.\n");
      }
    } else {
      clearInputBuffer();
      printf("[Error] Invalid input. Please enter digits only.\n");
    }
  }
}

/* Reusable validated Y/N confirmation reader */
char readYesNo(const char *prompt) {
  char ch;
  int result, nextChar;

  while (1) {
    printf("%s", prompt);
    result = scanf(" %c", &ch);

    if (result == EOF) {
      return 'N';
    }
    nextChar = getchar();
    if (nextChar != '\n' && nextChar != EOF) {
      clearInputBuffer();
      printf("[Error] Please enter only Y or N.\n");
      continue;
    }
    ch = (char)toupper((unsigned char)ch);
    if (ch == 'Y' || ch == 'N') {
      return ch;
    }
    printf("[Error] Invalid choice. Please enter Y or N.\n");
  }
}

/* ============================================================================
 * PART 2: BATRISYIA — ADMIN RECORD MANAGEMENT (ADD, UPDATE, DELETE SERVICES)
 * ============================================================================
 */
void adminManageServices(Service *services, int *serviceCount,
                         int maxServices) {
  int choice;

  do {
    printf("\n============================================================\n");
    printf("   ADMIN PANEL - SERVICE CATALOG MANAGEMENT\n");
    printf("============================================================\n");
    printf("  1. Add New Service\n");
    printf("  2. Update Existing Service\n");
    printf("  3. Delete Discontinued Service\n");
    printf("  4. View Current Catalog\n");
    printf("  5. Return to Main Menu\n");
    printf("============================================================\n");

    choice = readIntInRange("Select admin option (1-5): ", 1, 5);

    switch (choice) {
    case 1:
      addService(services, serviceCount, maxServices);
      break;
    case 2:
      updateService(services, *serviceCount);
      break;
    case 3:
      deleteService(services, serviceCount);
      break;
    case 4:
      displayServiceCatalog(services, *serviceCount);
      break;
    case 5:
      printf("[Info] Returning to main menu...\n");
      break;
    default:
      break;
    }
  } while (choice != 5);
}

void addService(Service *services, int *serviceCount, int maxServices) {
  Service newSvc;
  Service *ptr;
  int i, duplicate, result, nextChar;
  float price;

  if (*serviceCount >= maxServices) {
    printf("\n[Error] Service catalog is full (maximum %d services).\n",
           maxServices);
    return;
  }

  printf("\n--- ADD NEW SERVICE ---\n");

  /* 1. Service Code (uppercase, unique, no '|') */
  while (1) {
    printf("Enter New Service Code (e.g., PR06): ");
    if (scanf("%9s", newSvc.code) != 1) {
      return;
    }
    clearInputBuffer();

    if (strchr(newSvc.code, '|') != NULL) {
      printf("[Error] Code cannot contain '|'.\n");
      continue;
    }
    for (i = 0; newSvc.code[i] != '\0'; i++) {
      newSvc.code[i] = (char)toupper((unsigned char)newSvc.code[i]);
    }

    duplicate = 0;
    for (i = 0; i < *serviceCount; i++) {
      ptr = services + i;
      if (strcmp(ptr->code, newSvc.code) == 0) {
        duplicate = 1;
        break;
      }
    }
    if (duplicate) {
      printf("[Error] Service code '%s' already exists. Enter a unique code.\n",
             newSvc.code);
    } else {
      break;
    }
  }

  /* 2. Service Name */
  while (1) {
    printf("Enter Service Name                 : ");
    if (scanf(" %39[^\n]", newSvc.name) != 1) {
      return;
    }
    clearInputBuffer();
    if (strchr(newSvc.name, '|') != NULL) {
      printf("[Error] Name cannot contain '|'.\n");
    } else {
      break;
    }
  }

  /* 3. Description */
  while (1) {
    printf("Enter Short Description            : ");
    if (scanf(" %79[^\n]", newSvc.description) != 1) {
      return;
    }
    clearInputBuffer();
    if (strchr(newSvc.description, '|') != NULL) {
      printf("[Error] Description cannot contain '|'.\n");
    } else {
      break;
    }
  }

  /* 4. Unit Price (> 0) */
  while (1) {
    printf("Enter Unit Price (RM)              : ");
    result = scanf("%f", &price);
    if (result == EOF) {
      return;
    }
    if (result == 1) {
      nextChar = getchar();
      if (nextChar == '\n' || nextChar == EOF) {
        if (price > 0.0f) {
          newSvc.unitPrice = price;
          break;
        }
        printf("[Error] Price must be greater than RM 0.00.\n");
      } else {
        clearInputBuffer();
        printf("[Error] Invalid amount. Enter numbers only.\n");
      }
    } else {
      clearInputBuffer();
      printf("[Error] Invalid amount. Enter a numeric value.\n");
    }
  }

  /* 5. Unit of Measurement */
  while (1) {
    printf("Enter Unit (e.g., per page)        : ");
    if (scanf(" %19[^\n]", newSvc.unit) != 1) {
      return;
    }
    clearInputBuffer();
    if (strchr(newSvc.unit, '|') != NULL) {
      printf("[Error] Unit cannot contain '|'.\n");
    } else {
      break;
    }
  }

  /* Append to array using pointer arithmetic and increment count */
  *(services + *serviceCount) = newSvc;
  (*serviceCount)++;

  printf("[Success] Service '%s - %s' added! (Select Option 7 to save "
         "permanently.)\n",
         newSvc.code, newSvc.name);
}

void updateService(Service *services, int serviceCount) {
  char targetCode[10];
  Service *target = NULL;
  int i, fieldChoice, result, nextChar;
  float newPrice;

  if (serviceCount <= 0) {
    printf("\n[Info] Service catalog is empty.\n");
    return;
  }

  displayServiceCatalog(services, serviceCount);
  printf("\n--- UPDATE SERVICE ---\n");
  printf("Enter Service Code to update (or 0 to cancel): ");
  if (scanf("%9s", targetCode) != 1) {
    return;
  }
  clearInputBuffer();

  if (strcmp(targetCode, "0") == 0) {
    printf("[Info] Update cancelled.\n");
    return;
  }

  for (i = 0; targetCode[i] != '\0'; i++) {
    targetCode[i] = (char)toupper((unsigned char)targetCode[i]);
  }

  /* Locate service using pointer traversal */
  for (i = 0; i < serviceCount; i++) {
    if (strcmp((services + i)->code, targetCode) == 0) {
      target = services + i;
      break;
    }
  }

  if (target == NULL) {
    printf("[Error] Service code '%s' not found.\n", targetCode);
    return;
  }

  printf("\nSelected: %s - %s (RM %.2f %s)\n", target->code, target->name,
         target->unitPrice, target->unit);
  printf("  1. Update Service Name\n");
  printf("  2. Update Description\n");
  printf("  3. Update Unit Price\n");
  printf("  4. Update Unit of Measurement\n");
  printf("  0. Cancel\n");

  fieldChoice = readIntInRange("Choose field to update (0-4): ", 0, 4);

  if (fieldChoice == 0) {
    printf("[Info] Update cancelled.\n");
    return;
  } else if (fieldChoice == 1) {
    while (1) {
      printf("Enter new Service Name: ");
      if (scanf(" %39[^\n]", target->name) != 1) {
        return;
      }
      clearInputBuffer();
      if (strchr(target->name, '|') == NULL) {
        break;
      }
      printf("[Error] Name cannot contain '|'.\n");
    }
  } else if (fieldChoice == 2) {
    while (1) {
      printf("Enter new Description: ");
      if (scanf(" %79[^\n]", target->description) != 1) {
        return;
      }
      clearInputBuffer();
      if (strchr(target->description, '|') == NULL) {
        break;
      }
      printf("[Error] Description cannot contain '|'.\n");
    }
  } else if (fieldChoice == 3) {
    while (1) {
      printf("Enter new Unit Price (RM): ");
      result = scanf("%f", &newPrice);
      if (result == EOF) {
        return;
      }
      if (result == 1) {
        nextChar = getchar();
        if (nextChar == '\n' || nextChar == EOF) {
          if (newPrice > 0.0f) {
            target->unitPrice = newPrice;
            break;
          }
          printf("[Error] Price must be greater than RM 0.00.\n");
        } else {
          clearInputBuffer();
          printf("[Error] Invalid amount. Enter numbers only.\n");
        }
      } else {
        clearInputBuffer();
        printf("[Error] Invalid amount. Enter a numeric value.\n");
      }
    }
  } else if (fieldChoice == 4) {
    while (1) {
      printf("Enter new Unit of Measurement: ");
      if (scanf(" %19[^\n]", target->unit) != 1) {
        return;
      }
      clearInputBuffer();
      if (strchr(target->unit, '|') == NULL) {
        break;
      }
      printf("[Error] Unit cannot contain '|'.\n");
    }
  }

  printf("[Success] Service '%s' updated! (Select Option 7 to save "
         "permanently.)\n",
         target->code);
}

void deleteService(Service *services, int *serviceCount) {
  char targetCode[10];
  int i, foundIdx = -1;
  char confirm;

  if (*serviceCount <= 0) {
    printf("\n[Info] Service catalog is empty.\n");
    return;
  }

  displayServiceCatalog(services, *serviceCount);
  printf("\n--- DELETE SERVICE ---\n");
  printf("Enter Service Code to delete (or 0 to cancel): ");
  if (scanf("%9s", targetCode) != 1) {
    return;
  }
  clearInputBuffer();

  if (strcmp(targetCode, "0") == 0) {
    printf("[Info] Deletion cancelled.\n");
    return;
  }

  for (i = 0; targetCode[i] != '\0'; i++) {
    targetCode[i] = (char)toupper((unsigned char)targetCode[i]);
  }

  for (i = 0; i < *serviceCount; i++) {
    if (strcmp((services + i)->code, targetCode) == 0) {
      foundIdx = i;
      break;
    }
  }

  if (foundIdx == -1) {
    printf("[Error] Service code '%s' not found.\n", targetCode);
    return;
  }

  printf("Found: %s - %s (RM %.2f %s)\n", (services + foundIdx)->code,
         (services + foundIdx)->name, (services + foundIdx)->unitPrice,
         (services + foundIdx)->unit);

  confirm = readYesNo("Confirm deletion? (Y/N): ");
  if (confirm != 'Y') {
    printf("[Info] Deletion cancelled.\n");
    return;
  }

  /* Shift remaining records left using pointer notation */
  for (i = foundIdx; i < *serviceCount - 1; i++) {
    *(services + i) = *(services + i + 1);
  }
  (*serviceCount)--;

  printf("[Success] Service '%s' removed! (Select Option 7 to save "
         "permanently.)\n",
         targetCode);
}

/* ============================================================================
 * PART 3: KAKAK GWEN — NEW PRINT ORDER, BILLING ENGINE & RECEIPT
 * ============================================================================
 */
void placeNewOrder(const Service *services, int serviceCount, Order *orders,
                   int *orderCount, int maxOrders, const char *dateStr) {
  Order newOrder;
  const Service *selected = NULL;
  int i, selectedIndex = -1;
  int maxNum = 0, parsedNum;
  int result, nextChar;
  char isStudent, wantFinishing;
  double subtotal, discount, netCharge, finishingFee, totalPayable;
  double cashTendered, changeDue;
  time_t now;
  struct tm *t;
  char timeOnly[10];

  if (serviceCount <= 0) {
    printf(
        "\n[Error] No services available in catalog. Add a service first.\n");
    return;
  }
  if (*orderCount >= maxOrders) {
    printf("\n[Error] Maximum daily order limit (%d) reached.\n", maxOrders);
    return;
  }

  printf("\n============================================================\n");
  printf("   UNIMAS PRINT CENTRE - NEW PRINT ORDER & PAYMENT\n");
  printf("============================================================\n");

  printf("Available Services:\n");
  for (i = 0; i < serviceCount; i++) {
    printf("  %-6s - %-26s (RM %.2f %s)\n", (services + i)->code,
           (services + i)->name, (services + i)->unitPrice,
           (services + i)->unit);
  }
  printf("------------------------------------------------------------\n");

  /* 1. Customer Name (allows spaces; blocks '|' delimiter) */
  while (1) {
    printf("Enter Customer Name      : ");
    if (scanf(" %49[^\n]", newOrder.customerName) != 1) {
      return;
    }
    clearInputBuffer();

    if (strchr(newOrder.customerName, '|') != NULL) {
      printf("[Error] Name cannot contain the '|' character.\n");
    } else {
      break;
    }
  }

  /* 2. Student / Staff ID */
  while (1) {
    printf("Enter Student/Staff ID   : ");
    if (scanf("%19s", newOrder.userID) != 1) {
      return;
    }
    clearInputBuffer();

    if (strchr(newOrder.userID, '|') != NULL) {
      printf("[Error] ID cannot contain the '|' character.\n");
    } else {
      break;
    }
  }

  /* 3. Service Code lookup (case-insensitive) */
  while (1) {
    printf("Enter Service Code       : ");
    if (scanf("%9s", newOrder.serviceCode) != 1) {
      return;
    }
    clearInputBuffer();

    for (i = 0; newOrder.serviceCode[i] != '\0'; i++) {
      newOrder.serviceCode[i] =
          (char)toupper((unsigned char)newOrder.serviceCode[i]);
    }

    selectedIndex = -1;
    for (i = 0; i < serviceCount; i++) {
      if (strcmp((services + i)->code, newOrder.serviceCode) == 0) {
        selectedIndex = i;
        break;
      }
    }

    if (selectedIndex != -1) {
      selected = &services[selectedIndex];
      break;
    }
    printf("[Error] Invalid service code '%s'. Choose from the list above.\n",
           newOrder.serviceCode);
  }

  /* 4. Quantity of pages/units (> 0) */
  while (1) {
    printf("Enter Quantity (%s): ", selected->unit);
    result = scanf("%d", &newOrder.quantity);
    if (result == EOF) {
      return;
    }
    if (result == 1) {
      nextChar = getchar();
      if (nextChar == '\n' || nextChar == EOF) {
        if (newOrder.quantity > 0) {
          break;
        }
        printf("[Error] Quantity must be greater than 0.\n");
      } else {
        clearInputBuffer();
        printf("[Error] Invalid input. Enter a whole number only.\n");
      }
    } else {
      clearInputBuffer();
      printf("[Error] Invalid input. Enter a valid integer.\n");
    }
  }

  /* 5. Number of copies (> 0) */
  while (1) {
    printf("Enter Number of Copies   : ");
    result = scanf("%d", &newOrder.copies);
    if (result == EOF) {
      return;
    }
    if (result == 1) {
      nextChar = getchar();
      if (nextChar == '\n' || nextChar == EOF) {
        if (newOrder.copies > 0) {
          break;
        }
        printf("[Error] Number of copies must be greater than 0.\n");
      } else {
        clearInputBuffer();
        printf("[Error] Invalid input. Enter a whole number only.\n");
      }
    } else {
      clearInputBuffer();
      printf("[Error] Invalid input. Enter a valid integer.\n");
    }
  }

  /* 6. Student discount & finishing prompts */
  isStudent = readYesNo("Is customer a valid student? (Y/N)      : ");
  wantFinishing = readYesNo("Add finishing service? (+RM 2.00) (Y/N) : ");

  /* 7. Billing Calculation (rounded to nearest sen) */
  subtotal = (double)selected->unitPrice * newOrder.quantity * newOrder.copies;
  subtotal = (double)(long)(subtotal * 100.0 + 0.5) / 100.0;

  discount = (isStudent == 'Y') ? (subtotal * 0.10) : 0.00;
  discount = (double)(long)(discount * 100.0 + 0.5) / 100.0;

  netCharge = subtotal - discount;
  finishingFee = (wantFinishing == 'Y') ? 2.00 : 0.00;
  totalPayable = netCharge + finishingFee;

  printf("\n------------------------------------------------------------\n");
  printf("   Subtotal              : RM %7.2f\n", subtotal);
  printf("   Student Discount (10%%): -RM %6.2f\n", discount);
  printf("   Net Service Charge    : RM %7.2f\n", netCharge);
  printf("   Finishing Fee         : RM %7.2f\n", finishingFee);
  printf("   TOTAL PAYABLE         : RM %7.2f\n", totalPayable);
  printf("------------------------------------------------------------\n");

  /* 8. Payment & Change Processing */
  while (1) {
    printf("Enter Cash Tendered (RM) : ");
    result = scanf("%lf", &cashTendered);
    if (result == EOF) {
      return;
    }
    if (result == 1) {
      nextChar = getchar();
      if (nextChar == '\n' || nextChar == EOF) {
        if (cashTendered + 0.0001 >= totalPayable) {
          break;
        }
        printf("[Error] Insufficient cash. Please pay at least RM %.2f.\n",
               totalPayable);
      } else {
        clearInputBuffer();
        printf("[Error] Invalid amount. Enter numbers only (e.g., 10.00).\n");
      }
    } else {
      clearInputBuffer();
      printf("[Error] Invalid amount. Enter a numeric value.\n");
    }
  }

  changeDue = cashTendered - totalPayable;
  if (changeDue < 0.0) {
    changeDue = 0.0;
  }

  /* 9. Generate unique Order ID (next number after highest existing ORD###) */
  for (i = 0; i < *orderCount; i++) {
    if (sscanf((orders + i)->orderID, "ORD%d", &parsedNum) == 1) {
      if (parsedNum > maxNum) {
        maxNum = parsedNum;
      }
    }
  }
  snprintf(newOrder.orderID, sizeof(newOrder.orderID), "ORD%03d", maxNum + 1);
  newOrder.totalPaid = (float)totalPayable;
  strcpy(newOrder.status, "Pending");

  /* Build timestamp string using active date + current clock time */
  now = time(NULL);
  t = localtime(&now);
  if (t != NULL) {
    strftime(timeOnly, sizeof(timeOnly), "%H:%M", t);
  } else {
    strcpy(timeOnly, "00:00");
  }
  snprintf(newOrder.timestamp, sizeof(newOrder.timestamp), "%.2s-%.2s-%.4s %s",
           dateStr, dateStr + 2, dateStr + 4, timeOnly);

  /* 10. Display full invoice receipt before saving to disk */
  printf("\n============================================================\n");
  printf("            UNIMAS CAMPUS PRINT CENTRE - RECEIPT\n");
  printf("============================================================\n");
  printf("  Order ID         : %s\n", newOrder.orderID);
  printf("  Date / Time      : %s\n", newOrder.timestamp);
  printf("  Customer Name    : %s\n", newOrder.customerName);
  printf("  Student/Staff ID : %s\n", newOrder.userID);
  printf("------------------------------------------------------------\n");
  printf("  Service          : %s - %s\n", selected->code, selected->name);
  printf("  Unit Price       : RM %.2f (%s)\n", selected->unitPrice,
         selected->unit);
  printf("  Quantity         : %d\n", newOrder.quantity);
  printf("  Number of Copies : %d\n", newOrder.copies);
  printf("------------------------------------------------------------\n");
  printf("  Subtotal         : RM %7.2f\n", subtotal);
  printf("  Student Discount : -RM %6.2f%s\n", discount,
         (isStudent == 'Y') ? " (10%)" : " (N/A)");
  printf("  Net Charge       : RM %7.2f\n", netCharge);
  printf("  Finishing Fee    : RM %7.2f%s\n", finishingFee,
         (wantFinishing == 'Y') ? " (Applied)" : " (None)");
  printf("  TOTAL PAYABLE    : RM %7.2f\n", totalPayable);
  printf("  Cash Tendered    : RM %7.2f\n", cashTendered);
  printf("  Change Due       : RM %7.2f\n", changeDue);
  printf("  Status           : %s\n", newOrder.status);
  printf("============================================================\n");

  /* 11. Store in array & append permanently to Orders_DDMMYYYY.txt */
  *(orders + *orderCount) = newOrder;
  (*orderCount)++;

  if (appendOrderToFile(&newOrder, dateStr)) {
    printf("[Success] Order %s logged permanently to Orders_%s.txt.\n",
           newOrder.orderID, dateStr);
  } else {
    printf("[Warning] Failed to write order %s to Orders_%s.txt.\n",
           newOrder.orderID, dateStr);
  }
}

/* ============================================================================
 * PART 4: MAI — FILE OPERATIONS & ORDER COLLECTION STATUS MANAGEMENT
 * ============================================================================
 */

/* Reads service catalog from Services.txt in "r" mode using fscanf */
int loadServicesFromFile(Service *services, int *serviceCount,
                         int maxServices) {
  FILE *fp;
  Service *ptr = services;
  int count = 0;

  fp = fopen("Services.txt", "r");
  if (fp == NULL) {
    return 0;
  }

  while (count < maxServices &&
         fscanf(fp, " %9[^|]|%39[^|]|%79[^|]|%f|%19[^\r\n]", ptr->code,
                ptr->name, ptr->description, &ptr->unitPrice, ptr->unit) == 5) {
    count++;
    ptr++;
  }

  fclose(fp);

  if (count == 0) {
    return 0;
  }
  *serviceCount = count;
  return 1;
}

/* Saves the service catalog to Services.txt in "w" mode using fprintf */
int saveServicesToFile(const Service *services, int serviceCount) {
  FILE *fp;
  int i;

  fp = fopen("Services.txt", "w");
  if (fp == NULL) {
    return 0;
  }

  for (i = 0; i < serviceCount; i++) {
    fprintf(fp, "%s|%s|%s|%.2f|%s\n", (services + i)->code,
            (services + i)->name, (services + i)->description,
            (services + i)->unitPrice, (services + i)->unit);
  }

  fclose(fp);
  return 1;
}

/* Appends one completed order to Orders_DDMMYYYY.txt using "a" (append) mode */
int appendOrderToFile(const Order *order, const char *dateStr) {
  FILE *fp;
  char filename[40];

  snprintf(filename, sizeof(filename), "Orders_%s.txt", dateStr);
  fp = fopen(filename, "a");
  if (fp == NULL) {
    return 0;
  }

  fprintf(fp, "%s|%s|%s|%s|%d|%d|%.2f|%s|%s\n", order->orderID,
          order->customerName, order->userID, order->serviceCode,
          order->quantity, order->copies, order->totalPaid, order->status,
          order->timestamp);

  fclose(fp);
  return 1;
}

/* Loads all order records from Orders_DDMMYYYY.txt into struct array using "r"
 * mode */
int loadOrdersFromFile(Order *orders, int maxOrders, const char *dateStr) {
  FILE *fp;
  Order *ptr = orders;
  char filename[40];
  int count = 0;

  snprintf(filename, sizeof(filename), "Orders_%s.txt", dateStr);
  fp = fopen(filename, "r");
  if (fp == NULL) {
    return -1; /* File does not exist yet */
  }

  while (count < maxOrders &&
         fscanf(fp,
                " %19[^|]|%49[^|]|%19[^|]|%9[^|]|%d|%d|%f|%14[^|]|%24[^\r\n]",
                ptr->orderID, ptr->customerName, ptr->userID, ptr->serviceCode,
                &ptr->quantity, &ptr->copies, &ptr->totalPaid, ptr->status,
                ptr->timestamp) == 9) {
    count++;
    ptr++;
  }

  fclose(fp);
  return count;
}

/* Rewrites Orders_DDMMYYYY.txt in "w" mode after collection status updates */
int saveAllOrdersToFile(const Order *orders, int orderCount,
                        const char *dateStr) {
  FILE *fp;
  char filename[40];
  int i;

  snprintf(filename, sizeof(filename), "Orders_%s.txt", dateStr);
  fp = fopen(filename, "w");
  if (fp == NULL) {
    return 0;
  }

  for (i = 0; i < orderCount; i++) {
    fprintf(fp, "%s|%s|%s|%s|%d|%d|%.2f|%s|%s\n", (orders + i)->orderID,
            (orders + i)->customerName, (orders + i)->userID,
            (orders + i)->serviceCode, (orders + i)->quantity,
            (orders + i)->copies, (orders + i)->totalPaid, (orders + i)->status,
            (orders + i)->timestamp);
  }

  fclose(fp);
  return 1;
}

/* Displays outstanding orders and marks a chosen paid order as "Collected" */
void manageOrderCollection(Order *orders, int maxOrders,
                           const char *defaultDate) {
  char targetDate[12];
  char targetID[20];
  int count, i, pendingCount = 0;
  Order *foundOrder = NULL;

  printf("\n============================================================\n");
  printf("   ORDER COLLECTION & STATUS MANAGEMENT\n");
  printf("============================================================\n");

  readDateOrDefault(targetDate, (int)sizeof(targetDate), defaultDate);
  count = loadOrdersFromFile(orders, maxOrders, targetDate);

  if (count < 0) {
    printf("\n[Info] No log file found for Orders_%s.txt.\n", targetDate);
    return;
  }
  if (count == 0) {
    printf("\n[Info] Orders_%s.txt contains no order records.\n", targetDate);
    return;
  }

  printf("\n--- ORDERS AWAITING COLLECTION (Orders_%s.txt) ---\n", targetDate);
  printf("%-9s %-20s %-12s %-7s %-10s %-10s\n", "OrderID", "Customer Name",
         "ID", "Code", "Paid(RM)", "Status");
  printf("---------------------------------------------------------------------"
         "---\n");

  for (i = 0; i < count; i++) {
    if (strcmp((orders + i)->status, "Pending") == 0) {
      printf("%-9s %-20.20s %-12s %-7s %-10.2f %-10s\n", (orders + i)->orderID,
             (orders + i)->customerName, (orders + i)->userID,
             (orders + i)->serviceCode, (orders + i)->totalPaid,
             (orders + i)->status);
      pendingCount++;
    }
  }

  if (pendingCount == 0) {
    printf("  All %d order(s) for %s have already been collected.\n", count,
           targetDate);
    return;
  }

  printf("---------------------------------------------------------------------"
         "---\n");
  printf("Total Awaiting Collection: %d\n\n", pendingCount);
  printf("Enter Order ID to mark as Collected (or 0 to cancel): ");
  if (scanf("%19s", targetID) != 1) {
    return;
  }
  clearInputBuffer();

  if (strcmp(targetID, "0") == 0) {
    printf("[Info] Action cancelled.\n");
    return;
  }

  for (i = 0; targetID[i] != '\0'; i++) {
    targetID[i] = (char)toupper((unsigned char)targetID[i]);
  }

  for (i = 0; i < count; i++) {
    if (strcmp((orders + i)->orderID, targetID) == 0) {
      foundOrder = orders + i;
      break;
    }
  }

  if (foundOrder == NULL) {
    printf("[Error] Order ID '%s' not found in Orders_%s.txt.\n", targetID,
           targetDate);
    return;
  }

  if (strcmp(foundOrder->status, "Collected") == 0) {
    printf("[Info] Order %s was already marked as Collected.\n",
           foundOrder->orderID);
    return;
  }

  strcpy(foundOrder->status, "Collected");

  if (saveAllOrdersToFile(orders, count, targetDate)) {
    printf("[Success] Order %s (%s) marked as COLLECTED and saved to "
           "Orders_%s.txt.\n",
           foundOrder->orderID, foundOrder->customerName, targetDate);
  } else {
    printf("[Error] Could not update Orders_%s.txt.\n", targetDate);
  }
}

/* ============================================================================
 * PART 5: NAT — SERVICE CATALOG, SEARCH, DAILY REVENUE AUDIT & SAFE EXIT
 * ============================================================================
 */

/* Displays all services in a cleanly aligned console table */
void displayServiceCatalog(const Service *services, int serviceCount) {
  int i;

  printf("\n==================================================================="
         "=======================\n");
  printf(
      "                        UNIMAS CAMPUS PRINT CENTRE - SERVICE CATALOG\n");
  printf("====================================================================="
         "=====================\n");

  if (serviceCount <= 0) {
    printf("  No services available in the catalog.\n");
    printf("==================================================================="
           "=======================\n");
    return;
  }

  printf("%-6s %-26s %-11s %-14s %-30s\n", "Code", "Service Name", "Price(RM)",
         "Unit", "Description");
  printf("---------------------------------------------------------------------"
         "---------------------\n");

  for (i = 0; i < serviceCount; i++) {
    printf("%-6s %-26.26s RM %-8.2f %-14.14s %-30.30s\n", (services + i)->code,
           (services + i)->name, (services + i)->unitPrice,
           (services + i)->unit, (services + i)->description);
  }

  printf("====================================================================="
         "=====================\n");
  printf("  * Student Privilege: 10%% discount on subtotal for valid "
         "university students.\n");
  printf("  * Optional Finishing Service: RM 2.00 flat fee per order.\n");
}

/* Searches previous transactions by unique Order ID or by Transaction Date */
void searchOrderRecords(Order *orders, int maxOrders, const char *defaultDate) {
  int searchMode, count, i, found = 0;
  char targetDate[12];
  char searchID[20];

  printf("\n============================================================\n");
  printf("   TRANSACTION RECORD SEARCH\n");
  printf("============================================================\n");
  printf("  1. Search by Unique Order ID\n");
  printf("  2. View All Orders by Transaction Date\n");
  printf("  0. Cancel\n");
  printf("============================================================\n");

  searchMode = readIntInRange("Choose search option (0-2): ", 0, 2);
  if (searchMode == 0) {
    return;
  }

  readDateOrDefault(targetDate, (int)sizeof(targetDate), defaultDate);
  count = loadOrdersFromFile(orders, maxOrders, targetDate);

  if (count < 0) {
    printf("\n[Info] No log file found for Orders_%s.txt.\n", targetDate);
    return;
  }
  if (count == 0) {
    printf("\n[Info] Orders_%s.txt has no recorded transactions.\n",
           targetDate);
    return;
  }

  if (searchMode == 1) {
    printf("Enter Order ID to search (e.g., ORD001): ");
    if (scanf("%19s", searchID) != 1) {
      return;
    }
    clearInputBuffer();

    for (i = 0; searchID[i] != '\0'; i++) {
      searchID[i] = (char)toupper((unsigned char)searchID[i]);
    }

    for (i = 0; i < count; i++) {
      if (strcmp((orders + i)->orderID, searchID) == 0) {
        printf("\n----------------- ORDER RECORD FOUND -----------------\n");
        printf("  Order ID         : %s\n", (orders + i)->orderID);
        printf("  Timestamp        : %s\n", (orders + i)->timestamp);
        printf("  Customer Name    : %s\n", (orders + i)->customerName);
        printf("  Student/Staff ID : %s\n", (orders + i)->userID);
        printf("  Service Code     : %s\n", (orders + i)->serviceCode);
        printf("  Quantity         : %d\n", (orders + i)->quantity);
        printf("  Copies           : %d\n", (orders + i)->copies);
        printf("  Total Paid       : RM %.2f\n", (orders + i)->totalPaid);
        printf("  Status           : %s\n", (orders + i)->status);
        printf("------------------------------------------------------\n");
        found = 1;
        break;
      }
    }

    if (!found) {
      printf("\n[Info] Order ID '%s' was not found in Orders_%s.txt.\n",
             searchID, targetDate);
    }
  } else if (searchMode == 2) {
    printf("\n--- ALL TRANSACTIONS FOR DATE %s (%d record(s)) ---\n",
           targetDate, count);
    printf("%-8s %-17s %-18s %-10s %-6s %-4s %-4s %-9s %-10s\n", "OrderID",
           "Timestamp", "Customer", "ID", "Code", "Qty", "Cop", "Paid(RM)",
           "Status");
    printf("-------------------------------------------------------------------"
           "--------------------------\n");

    for (i = 0; i < count; i++) {
      printf("%-8s %-17.17s %-18.18s %-10.10s %-6s %-4d %-4d %-9.2f %-10s\n",
             (orders + i)->orderID, (orders + i)->timestamp,
             (orders + i)->customerName, (orders + i)->userID,
             (orders + i)->serviceCode, (orders + i)->quantity,
             (orders + i)->copies, (orders + i)->totalPaid,
             (orders + i)->status);
    }
    printf("-------------------------------------------------------------------"
           "--------------------------\n");
  }
}

/* Generates chronological order history & daily revenue management summary */
void displayDailyAudit(const Service *services, int serviceCount, Order *orders,
                       int maxOrders, const char *defaultDate) {
  char targetDate[12];
  int count, i, k;
  double totalRevenue = 0.0;
  int pendingCount = 0;
  int collectedCount = 0;
  char uniqueCodes[500][10];
  int codeFreq[500];
  int uniqueCount = 0;
  int topIdx = 0;
  char topServiceName[50] = "Discontinued / Custom Service";

  printf("\n============================================================\n");
  printf("   DAILY ORDER HISTORY & REVENUE AUDIT\n");
  printf("============================================================\n");

  readDateOrDefault(targetDate, (int)sizeof(targetDate), defaultDate);
  count = loadOrdersFromFile(orders, maxOrders, targetDate);

  if (count < 0) {
    printf("\n[Info] No log file found for Orders_%s.txt.\n", targetDate);
    return;
  }
  if (count == 0) {
    printf("\n[Info] No paid orders recorded in Orders_%s.txt.\n", targetDate);
    return;
  }

  /* 1. Chronological Order History Table */
  printf("\n--- CHRONOLOGICAL ORDER LOG (Orders_%s.txt) ---\n", targetDate);
  printf("%-8s %-17s %-18s %-6s %-5s %-5s %-9s %-10s\n", "OrderID", "Timestamp",
         "Customer", "Code", "Qty", "Copy", "Paid(RM)", "Status");
  printf("---------------------------------------------------------------------"
         "----------------\n");

  for (i = 0; i < count; i++) {
    printf("%-8s %-17.17s %-18.18s %-6s %-5d %-5d %-9.2f %-10s\n",
           (orders + i)->orderID, (orders + i)->timestamp,
           (orders + i)->customerName, (orders + i)->serviceCode,
           (orders + i)->quantity, (orders + i)->copies,
           (orders + i)->totalPaid, (orders + i)->status);

    totalRevenue += (orders + i)->totalPaid;

    if (strcmp((orders + i)->status, "Pending") == 0) {
      pendingCount++;
    } else if (strcmp((orders + i)->status, "Collected") == 0) {
      collectedCount++;
    }

    /* Count service frequency for top-service analysis */
    for (k = 0; k < uniqueCount; k++) {
      if (strcmp(uniqueCodes[k], (orders + i)->serviceCode) == 0) {
        codeFreq[k]++;
        break;
      }
    }
    if (k == uniqueCount && uniqueCount < 500) {
      strcpy(uniqueCodes[uniqueCount], (orders + i)->serviceCode);
      codeFreq[uniqueCount] = 1;
      uniqueCount++;
    }
  }
  printf("---------------------------------------------------------------------"
         "----------------\n");

  /* Identify most frequently ordered service */
  for (k = 1; k < uniqueCount; k++) {
    if (codeFreq[k] > codeFreq[topIdx]) {
      topIdx = k;
    }
  }

  for (i = 0; i < serviceCount; i++) {
    if (strcmp((services + i)->code, uniqueCodes[topIdx]) == 0) {
      strncpy(topServiceName, (services + i)->name, sizeof(topServiceName) - 1);
      topServiceName[sizeof(topServiceName) - 1] = '\0';
      break;
    }
  }

  /* 2. Tabular Daily Revenue Audit & Management Summary */
  printf("\n+---------------------------------------+--------------------------"
         "-------------+\n");
  printf("| DAILY REVENUE AUDIT SUMMARY           | VALUE                      "
         "           |\n");
  printf("+---------------------------------------+----------------------------"
         "-----------+\n");
  printf("| Audit Date                            | %.2s-%.2s-%.4s             "
         "               |\n",
         targetDate, targetDate + 2, targetDate + 4);
  printf("| Total Paid Orders Processed           | %-37d |\n", count);
  printf("| Total Daily Service Revenue           | RM %-34.2f |\n",
         totalRevenue);
  printf("| Orders Awaiting Collection (Pending)  | %-37d |\n", pendingCount);
  printf("| Orders Collected                      | %-37d |\n", collectedCount);
  printf("| Most Frequently Ordered Service       | %s (%d order(s))           "
         "           \n",
         uniqueCodes[topIdx], codeFreq[topIdx]);
  printf("|   -> Service Name                     | %-37.37s |\n",
         topServiceName);
  printf("+---------------------------------------+----------------------------"
         "-----------+\n");
}

/* Safely saves catalog data before clean termination */
void saveAndExit(const Service *services, int serviceCount) {
  printf("\n============================================================\n");
  printf("   SAVING DATA & EXITING SYSTEM\n");
  printf("============================================================\n");

  if (saveServicesToFile(services, serviceCount)) {
    printf("[Success] Service catalog saved to Services.txt (%d service(s)).\n",
           serviceCount);
  } else {
    printf("[Warning] Could not save Services.txt.\n");
  }

  printf("[Info] All order logs are safely stored in their date files.\n");
  printf("Thank you for using UNIMAS Campus Print Centre System. Goodbye!\n");
  printf("============================================================\n");
}