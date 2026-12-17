#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <time.h>


// Structure to store printing/document service details
struct Service {
  char code[10];        // e.g., PR01
  char name[40];        // e.g., Black-and-White Printing
  char description[80]; // Short description
  float price;          // Unit price in RM
  char unit[20];        // e.g., per page, per document, per sheet
};

// Structure to store customer order records (9 pipe-delimited fields in .txt)
// Format:
// order_id|customer_name|student_id|service_code|qty|copies|total|status|timestamp
struct Order {
  char order_id[20];      // e.g., ORD001
  char customer_name[50]; // Spaces allowed, no '|'
  char student_id[20];    // Student or Staff ID
  char service_code[10];  // Matches Service.code
  int quantity;           // Pages, documents, or sheets
  int copies;             // Number of copies
  float total_paid;       // Net charge + finishing fee
  char status[15];        // "Pending" or "Collected"
  char timestamp[25];     // e.g., 24-12-2026 14:30
};

// --- Function Prototypes ---
// Part 1: Aidil (Init, Menu & Input Helpers)
void init_default_services(struct Service services[], int *service_count);
void display_menu(char current_date[]);
void clear_buffer(void);
void pause_screen(void);
void to_uppercase(char text[]);
int is_valid_date(char date[]);
void prompt_session_date(char date_out[]);
void read_date_or_default(char date_out[], char default_date[]);
int read_int(int min, int max);
float read_positive_float(void);
char read_yes_no(char prompt[]);

// Part 2: Batrisyia (Admin Service Management)
void admin_menu(struct Service services[], int *service_count,
                int max_services);
void add_service(struct Service services[], int *service_count,
                 int max_services);
void update_service(struct Service services[], int service_count);
void delete_service(struct Service services[], int *service_count);

// Part 3: Kakak Gwen (New Order & Billing Engine)
void place_order(struct Service services[], int service_count,
                 struct Order orders[], int *order_count, int max_orders,
                 char date[]);

// Part 4: Mai (File Operations & Collection Status)
int load_services(struct Service services[], int *service_count,
                  int max_services);
int save_services(struct Service services[], int service_count);
int append_order(struct Order *order, char date[]);
int load_orders(struct Order orders[], int max_orders, char date[]);
int save_all_orders(struct Order orders[], int order_count, char date[]);
void manage_collection(struct Order orders[], int max_orders,
                       char default_date[]);

// Part 5: Nat (Catalog Display, Search, Audit & Safe Exit)
void display_catalog(struct Service services[], int service_count);
void search_orders(struct Order orders[], int max_orders, char default_date[]);
void daily_audit(struct Service services[], int service_count,
                 struct Order orders[], int max_orders, char default_date[]);
void save_and_exit(struct Service services[], int service_count);

// ============================================================================
// PART 1: AIDIL — MAIN FUNCTION, STRUCT INIT & INPUT HELPERS
// ============================================================================
int main(void) {
  struct Service services[50];
  struct Order orders[500];
  int service_count = 0;
  int order_count = 0;
  int choice;
  char current_date[15];

  printf("==================================================\n");
  printf("  UNIMAS CAMPUS PRINTING & DOCUMENT SERVICES\n");
  printf("==================================================\n\n");

  // Load saved catalog if Services.txt exists; otherwise use default PR01-PR05
  if (!load_services(services, &service_count, 50)) {
    init_default_services(services, &service_count);
    printf("Loaded %d default services into catalog.\n", service_count);
  } else {
    printf("Loaded %d services from Services.txt.\n", service_count);
  }

  // Set operating date (used for Orders_DDMMYYYY.txt)
  prompt_session_date(current_date);

  // Load existing orders for this date
  order_count = load_orders(orders, 500, current_date);
  if (order_count < 0) {
    order_count = 0;
    printf(
        "No existing log for %s. A new file will be created on first order.\n",
        current_date);
  } else {
    printf("Loaded %d existing order(s) from Orders_%s.txt.\n", order_count,
           current_date);
  }

  // Main menu loop
  do {
    display_menu(current_date);
    printf("Enter your choice (1-7): ");
    choice = read_int(1, 7);

    switch (choice) {
    case 1:
      display_catalog(services, service_count);
      pause_screen();
      break;
    case 2:
      place_order(services, service_count, orders, &order_count, 500,
                  current_date);
      pause_screen();
      break;
    case 3:
      manage_collection(orders, 500, current_date);
      order_count = load_orders(orders, 500, current_date);
      if (order_count < 0) {
        order_count = 0;
      }
      pause_screen();
      break;
    case 4:
      admin_menu(services, &service_count, 50);
      pause_screen();
      break;
    case 5:
      daily_audit(services, service_count, orders, 500, current_date);
      order_count = load_orders(orders, 500, current_date);
      if (order_count < 0) {
        order_count = 0;
      }
      pause_screen();
      break;
    case 6:
      search_orders(orders, 500, current_date);
      order_count = load_orders(orders, 500, current_date);
      if (order_count < 0) {
        order_count = 0;
      }
      pause_screen();
      break;
    case 7:
      save_and_exit(services, service_count);
      break;
    }
  } while (choice != 7);

  return 0;
}

// Initialize the 5 default services using a struct pointer
void init_default_services(struct Service services[], int *service_count) {
  struct Service *ptr = services;

  strcpy(ptr->code, "PR01");
  strcpy(ptr->name, "Black-and-White Printing");
  strcpy(ptr->description, "Standard A4 monochrome printing");
  ptr->price = 0.20f;
  strcpy(ptr->unit, "per page");
  ptr++;

  strcpy(ptr->code, "PR02");
  strcpy(ptr->name, "Colour Printing");
  strcpy(ptr->description, "Full-colour A4 printing");
  ptr->price = 1.00f;
  strcpy(ptr->unit, "per page");
  ptr++;

  strcpy(ptr->code, "PR03");
  strcpy(ptr->name, "Photocopying");
  strcpy(ptr->description, "Single/double-sided photocopying");
  ptr->price = 0.15f;
  strcpy(ptr->unit, "per page");
  ptr++;

  strcpy(ptr->code, "PR04");
  strcpy(ptr->name, "Spiral Binding");
  strcpy(ptr->description, "Comb/spiral binding with cover");
  ptr->price = 5.00f;
  strcpy(ptr->unit, "per document");
  ptr++;

  strcpy(ptr->code, "PR05");
  strcpy(ptr->name, "Lamination");
  strcpy(ptr->description, "Protective glossy lamination");
  ptr->price = 2.00f;
  strcpy(ptr->unit, "per sheet");

  *service_count = 5;
}

void display_menu(char current_date[]) {
  printf("\n==================================================\n");
  printf("  MAIN MENU  |  Active File: Orders_%s.txt\n", current_date);
  printf("==================================================\n");
  printf("1. Browse Service Catalog & Prices\n");
  printf("2. Place New Print Order & Payment\n");
  printf("3. Order Collection & Status Management\n");
  printf("4. Admin: Manage Services (Add / Update / Delete)\n");
  printf("5. Daily Order History & Revenue Audit\n");
  printf("6. Search Transaction Records (Order ID / Date)\n");
  printf("7. Save & Exit\n");
  printf("==================================================\n");
}

void clear_buffer(void) {
  int ch;
  while ((ch = getchar()) != '\n' && ch != EOF) {
  }
}

void pause_screen(void) {
  printf("\nPress Enter to continue...");
  clear_buffer();
}

void to_uppercase(char text[]) {
  int i;
  for (i = 0; text[i] != '\0'; i++) {
    text[i] = (char)toupper((unsigned char)text[i]);
  }
}

// Validate DDMMYYYY calendar date (including leap years)
int is_valid_date(char date[]) {
  int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  int i, d, m, y;

  if (strlen(date) != 8) {
    return 0;
  }
  for (i = 0; i < 8; i++) {
    if (!isdigit((unsigned char)date[i])) {
      return 0;
    }
  }

  d = (date[0] - '0') * 10 + (date[1] - '0');
  m = (date[2] - '0') * 10 + (date[3] - '0');
  y = (date[4] - '0') * 1000 + (date[5] - '0') * 100 + (date[6] - '0') * 10 +
      (date[7] - '0');

  if (m < 1 || m > 12 || y < 2000 || y > 2100) {
    return 0;
  }
  if ((y % 4 == 0 && y % 100 != 0) || (y % 400 == 0)) {
    days[1] = 29;
  }
  if (d < 1 || d > days[m - 1]) {
    return 0;
  }
  return 1;
}

void prompt_session_date(char date_out[]) {
  char temp[32];

  while (1) {
    printf("Enter order date (DDMMYYYY, e.g., 24122026): ");
    if (fgets(temp, sizeof(temp), stdin) == NULL) {
      strcpy(date_out, "24122026");
      return;
    }
    if (strchr(temp, '\n') == NULL) {
      clear_buffer();
    }
    temp[strcspn(temp, "\r\n")] = '\0';

    if (is_valid_date(temp)) {
      strcpy(date_out, temp);
      return;
    }
    printf("Invalid date! Enter 8 digits in DDMMYYYY format.\n\n");
  }
}

void read_date_or_default(char date_out[], char default_date[]) {
  char temp[32];

  while (1) {
    printf("Enter date (DDMMYYYY) [Press Enter for %s]: ", default_date);
    if (fgets(temp, sizeof(temp), stdin) == NULL) {
      strcpy(date_out, default_date);
      return;
    }
    if (strchr(temp, '\n') == NULL) {
      clear_buffer();
    }
    temp[strcspn(temp, "\r\n")] = '\0';

    if (temp[0] == '\0') {
      strcpy(date_out, default_date);
      return;
    }
    if (is_valid_date(temp)) {
      strcpy(date_out, temp);
      return;
    }
    printf("Invalid date! Use DDMMYYYY (e.g., 24122026).\n");
  }
}

int read_int(int min, int max) {
  int value, status;

  while (1) {
    status = scanf("%d", &value);
    if (status == EOF) {
      return max;
    }
    if (status == 1 && value >= min && value <= max) {
      clear_buffer();
      return value;
    }
    clear_buffer();
    printf("Invalid input! Enter a number (%d-%d): ", min, max);
  }
}

float read_positive_float(void) {
  float value;
  int status;

  while (1) {
    status = scanf("%f", &value);
    if (status == EOF) {
      return -1.0f;
    }
    if (status == 1 && value > 0.0f) {
      clear_buffer();
      return value;
    }
    clear_buffer();
    printf("Invalid amount! Enter a value greater than 0: ");
  }
}

char read_yes_no(char prompt[]) {
  char ch;
  int status;

  while (1) {
    printf("%s", prompt);
    status = scanf(" %c", &ch);
    if (status == EOF) {
      return 'N';
    }
    clear_buffer();
    ch = (char)toupper((unsigned char)ch);
    if (ch == 'Y' || ch == 'N') {
      return ch;
    }
    printf("Invalid choice! Please enter Y or N.\n");
  }
}

// ============================================================================
// PART 2: BATRISYIA — ADMIN SERVICE MANAGEMENT (ADD, UPDATE, DELETE)
// ============================================================================
void admin_menu(struct Service services[], int *service_count,
                int max_services) {
  int choice;

  do {
    printf("\n--- ADMIN: SERVICE MANAGEMENT ---\n");
    printf("1. Add new service\n");
    printf("2. Update existing service\n");
    printf("3. Delete service\n");
    printf("4. View catalog\n");
    printf("5. Back to main menu\n");
    printf("Enter choice (1-5): ");
    choice = read_int(1, 5);

    switch (choice) {
    case 1:
      add_service(services, service_count, max_services);
      break;
    case 2:
      update_service(services, *service_count);
      break;
    case 3:
      delete_service(services, service_count);
      break;
    case 4:
      display_catalog(services, *service_count);
      break;
    case 5:
      printf("Returning to main menu...\n");
      break;
    }
  } while (choice != 5);
}

void add_service(struct Service services[], int *service_count,
                 int max_services) {
  struct Service new_svc;
  struct Service *ptr;
  int i, duplicate;

  if (*service_count >= max_services) {
    printf("Error: Catalog is full (max %d services).\n", max_services);
    return;
  }

  printf("\n--- ADD NEW SERVICE ---\n");

  // Unique service code
  while (1) {
    printf("Enter Service Code (e.g., PR06): ");
    if (scanf("%9s", new_svc.code) != 1) {
      return;
    }
    clear_buffer();
    to_uppercase(new_svc.code);

    if (strchr(new_svc.code, '|') != NULL) {
      printf("Code cannot contain '|'.\n");
      continue;
    }

    duplicate = 0;
    for (i = 0; i < *service_count; i++) {
      ptr = services + i;
      if (strcmp(ptr->code, new_svc.code) == 0) {
        duplicate = 1;
        break;
      }
    }
    if (duplicate) {
      printf("Service code '%s' already exists! Try another.\n", new_svc.code);
    } else {
      break;
    }
  }

  while (1) {
    printf("Enter Service Name: ");
    if (scanf(" %39[^\n]", new_svc.name) != 1) {
      return;
    }
    clear_buffer();
    if (strchr(new_svc.name, '|') == NULL) {
      break;
    }
    printf("Name cannot contain '|'.\n");
  }

  while (1) {
    printf("Enter Description: ");
    if (scanf(" %79[^\n]", new_svc.description) != 1) {
      return;
    }
    clear_buffer();
    if (strchr(new_svc.description, '|') == NULL) {
      break;
    }
    printf("Description cannot contain '|'.\n");
  }

  printf("Enter Unit Price (RM): ");
  new_svc.price = read_positive_float();
  if (new_svc.price <= 0.0f) {
    return;
  }

  while (1) {
    printf("Enter Unit (e.g., per page): ");
    if (scanf(" %19[^\n]", new_svc.unit) != 1) {
      return;
    }
    clear_buffer();
    if (strchr(new_svc.unit, '|') == NULL) {
      break;
    }
    printf("Unit cannot contain '|'.\n");
  }

  // Store record using pointer arithmetic
  *(services + *service_count) = new_svc;
  (*service_count)++;

  printf("Service '%s - %s' added! (Select Option 7 to save permanently.)\n",
         new_svc.code, new_svc.name);
}

void update_service(struct Service services[], int service_count) {
  char target_code[10];
  struct Service *target = NULL;
  int i, field;
  float new_price;

  if (service_count <= 0) {
    printf("Catalog is empty.\n");
    return;
  }

  display_catalog(services, service_count);
  printf("\nEnter Service Code to update (or 0 to cancel): ");
  if (scanf("%9s", target_code) != 1) {
    return;
  }
  clear_buffer();

  if (strcmp(target_code, "0") == 0) {
    printf("Update cancelled.\n");
    return;
  }
  to_uppercase(target_code);

  for (i = 0; i < service_count; i++) {
    if (strcmp((services + i)->code, target_code) == 0) {
      target = services + i;
      break;
    }
  }

  if (target == NULL) {
    printf("Service code '%s' not found!\n", target_code);
    return;
  }

  printf("\nSelected: %s - %s (RM %.2f %s)\n", target->code, target->name,
         target->price, target->unit);
  printf("1. Update Name\n");
  printf("2. Update Description\n");
  printf("3. Update Unit Price\n");
  printf("4. Update Unit\n");
  printf("0. Cancel\n");
  printf("Choose field (0-4): ");
  field = read_int(0, 4);

  if (field == 0) {
    printf("Update cancelled.\n");
    return;
  } else if (field == 1) {
    while (1) {
      printf("Enter new name: ");
      if (scanf(" %39[^\n]", target->name) != 1) {
        return;
      }
      clear_buffer();
      if (strchr(target->name, '|') == NULL) {
        break;
      }
      printf("Name cannot contain '|'.\n");
    }
  } else if (field == 2) {
    while (1) {
      printf("Enter new description: ");
      if (scanf(" %79[^\n]", target->description) != 1) {
        return;
      }
      clear_buffer();
      if (strchr(target->description, '|') == NULL) {
        break;
      }
      printf("Description cannot contain '|'.\n");
    }
  } else if (field == 3) {
    printf("Enter new unit price (RM): ");
    new_price = read_positive_float();
    if (new_price <= 0.0f) {
      return;
    }
    target->price = new_price;
  } else if (field == 4) {
    while (1) {
      printf("Enter new unit: ");
      if (scanf(" %19[^\n]", target->unit) != 1) {
        return;
      }
      clear_buffer();
      if (strchr(target->unit, '|') == NULL) {
        break;
      }
      printf("Unit cannot contain '|'.\n");
    }
  }

  printf("Service '%s' updated! (Select Option 7 to save permanently.)\n",
         target->code);
}

void delete_service(struct Service services[], int *service_count) {
  char target_code[10];
  int i, found = -1;
  char confirm;

  if (*service_count <= 0) {
    printf("Catalog is empty.\n");
    return;
  }

  display_catalog(services, *service_count);
  printf("\nEnter Service Code to delete (or 0 to cancel): ");
  if (scanf("%9s", target_code) != 1) {
    return;
  }
  clear_buffer();

  if (strcmp(target_code, "0") == 0) {
    printf("Deletion cancelled.\n");
    return;
  }
  to_uppercase(target_code);

  for (i = 0; i < *service_count; i++) {
    if (strcmp((services + i)->code, target_code) == 0) {
      found = i;
      break;
    }
  }

  if (found == -1) {
    printf("Service code '%s' not found!\n", target_code);
    return;
  }

  printf("Found: %s - %s (RM %.2f %s)\n", (services + found)->code,
         (services + found)->name, (services + found)->price,
         (services + found)->unit);
  confirm = read_yes_no("Confirm delete? (Y/N): ");
  if (confirm != 'Y') {
    printf("Deletion cancelled.\n");
    return;
  }

  // Shift remaining records left using pointers
  for (i = found; i < *service_count - 1; i++) {
    *(services + i) = *(services + i + 1);
  }
  (*service_count)--;

  printf("Service '%s' deleted! (Select Option 7 to save permanently.)\n",
         target_code);
}

// ============================================================================
// PART 3: KAKAK GWEN — NEW PRINT ORDER, BILLING ENGINE & RECEIPT
// ============================================================================
void place_order(struct Service services[], int service_count,
                 struct Order orders[], int *order_count, int max_orders,
                 char date[]) {
  struct Order new_order;
  struct Service *selected = NULL;
  int i, max_id = 0, parsed_id, status;
  char is_student, want_finishing;
  double subtotal, discount, net_charge, finishing_fee, total_payable;
  double cash, change;
  time_t now;
  struct tm *t;
  char time_str[10];

  if (service_count <= 0) {
    printf("Error: No services available. Ask admin to add a service first.\n");
    return;
  }
  if (*order_count >= max_orders) {
    printf("Error: Maximum order limit (%d) reached.\n", max_orders);
    return;
  }

  printf("\n===== NEW PRINT ORDER & PAYMENT =====\n");
  display_catalog(services, service_count);

  // 1. Customer Name
  while (1) {
    printf("\nEnter Customer Name: ");
    if (scanf(" %49[^\n]", new_order.customer_name) != 1) {
      return;
    }
    clear_buffer();
    if (strchr(new_order.customer_name, '|') == NULL) {
      break;
    }
    printf("Name cannot contain '|'.\n");
  }

  // 2. Student / Staff ID
  while (1) {
    printf("Enter Student/Staff ID: ");
    if (scanf("%19s", new_order.student_id) != 1) {
      return;
    }
    clear_buffer();
    if (strchr(new_order.student_id, '|') == NULL) {
      break;
    }
    printf("ID cannot contain '|'.\n");
  }

  // 3. Service Code (validated against catalog)
  while (1) {
    printf("Enter Service Code: ");
    if (scanf("%9s", new_order.service_code) != 1) {
      return;
    }
    clear_buffer();
    to_uppercase(new_order.service_code);

    selected = NULL;
    for (i = 0; i < service_count; i++) {
      if (strcmp((services + i)->code, new_order.service_code) == 0) {
        selected = services + i;
        break;
      }
    }
    if (selected != NULL) {
      break;
    }
    printf("Invalid service code '%s'! Please choose from catalog.\n",
           new_order.service_code);
  }

  // 4. Quantity (> 0) and Copies (> 0)
  printf("Enter Quantity (%s): ", selected->unit);
  new_order.quantity = read_int(1, 100000);

  printf("Enter Number of Copies: ");
  new_order.copies = read_int(1, 10000);

  // 5. Discount & Finishing Fee
  is_student = read_yes_no("Valid university student? (10% discount) (Y/N): ");
  want_finishing = read_yes_no("Add finishing service? (+RM 2.00) (Y/N): ");

  // 6. Billing Calculations (rounded to nearest sen)
  subtotal = (double)selected->price * new_order.quantity * new_order.copies;
  subtotal = (long)(subtotal * 100.0 + 0.5) / 100.0;

  if (is_student == 'Y') {
    discount = subtotal * 0.10;
    discount = (long)(discount * 100.0 + 0.5) / 100.0;
  } else {
    discount = 0.0;
  }

  net_charge = subtotal - discount;
  finishing_fee = (want_finishing == 'Y') ? 2.00 : 0.00;
  total_payable = net_charge + finishing_fee;

  printf("\n--------------------------------------------------\n");
  printf("Subtotal              : RM %7.2f\n", subtotal);
  printf("Student Discount (10%%): -RM %6.2f\n", discount);
  printf("Net Service Charge    : RM %7.2f\n", net_charge);
  printf("Finishing Fee         : RM %7.2f\n", finishing_fee);
  printf("TOTAL PAYABLE         : RM %7.2f\n", total_payable);
  printf("--------------------------------------------------\n");

  // 7. Payment & Change Due
  while (1) {
    printf("Enter Cash Tendered (RM): ");
    status = scanf("%lf", &cash);
    if (status == EOF) {
      return;
    }
    if (status == 1 && cash + 0.0001 >= total_payable) {
      clear_buffer();
      break;
    }
    clear_buffer();
    printf("Insufficient or invalid cash! Pay at least RM %.2f.\n",
           total_payable);
  }

  change = cash - total_payable;
  if (change < 0.0) {
    change = 0.0;
  }

  // 8. Generate next unique Order ID (e.g., ORD006)
  for (i = 0; i < *order_count; i++) {
    if (sscanf((orders + i)->order_id, "ORD%d", &parsed_id) == 1) {
      if (parsed_id > max_id) {
        max_id = parsed_id;
      }
    }
  }
  snprintf(new_order.order_id, sizeof(new_order.order_id), "ORD%03d",
           max_id + 1);
  new_order.total_paid = (float)total_payable;
  strcpy(new_order.status, "Pending");

  // Build timestamp using active date + current clock time
  now = time(NULL);
  t = localtime(&now);
  if (t != NULL) {
    strftime(time_str, sizeof(time_str), "%H:%M", t);
  } else {
    strcpy(time_str, "00:00");
  }
  snprintf(new_order.timestamp, sizeof(new_order.timestamp),
           "%.2s-%.2s-%.4s %.5s", date, date + 2, date + 4, time_str);

  // 9. Print Official Receipt before saving to disk
  printf("\n==================================================\n");
  printf("        UNIMAS PRINT CENTRE - RECEIPT\n");
  printf("==================================================\n");
  printf("Order ID         : %s\n", new_order.order_id);
  printf("Date / Time      : %s\n", new_order.timestamp);
  printf("Customer Name    : %s\n", new_order.customer_name);
  printf("Student/Staff ID : %s\n", new_order.student_id);
  printf("--------------------------------------------------\n");
  printf("Service          : %s - %s\n", selected->code, selected->name);
  printf("Unit Price       : RM %.2f (%s)\n", selected->price, selected->unit);
  printf("Quantity         : %d\n", new_order.quantity);
  printf("Copies           : %d\n", new_order.copies);
  printf("--------------------------------------------------\n");
  printf("Subtotal         : RM %7.2f\n", subtotal);
  printf("Student Discount : -RM %6.2f\n", discount);
  printf("Net Charge       : RM %7.2f\n", net_charge);
  printf("Finishing Fee    : RM %7.2f\n", finishing_fee);
  printf("TOTAL PAYABLE    : RM %7.2f\n", total_payable);
  printf("Cash Tendered    : RM %7.2f\n", cash);
  printf("Change Due       : RM %7.2f\n", change);
  printf("Status           : %s\n", new_order.status);
  printf("==================================================\n");

  // 10. Save into memory array and append to file
  *(orders + *order_count) = new_order;
  (*order_count)++;

  if (append_order(&new_order, date)) {
    printf("Order %s saved to Orders_%s.txt.\n", new_order.order_id, date);
  } else {
    printf("Warning: Failed to save order to Orders_%s.txt!\n", date);
  }
}

// ============================================================================
// PART 4: MAI — FILE OPERATIONS & ORDER COLLECTION STATUS
// ============================================================================

// Load service catalog from Services.txt in "r" mode
int load_services(struct Service services[], int *service_count,
                  int max_services) {
  FILE *file = fopen("Services.txt", "r");
  struct Service *ptr = services;
  int count = 0;

  if (file == NULL) {
    return 0;
  }

  while (count < max_services &&
         fscanf(file, " %9[^|]|%39[^|]|%79[^|]|%f|%19[^\r\n]", ptr->code,
                ptr->name, ptr->description, &ptr->price, ptr->unit) == 5) {
    count++;
    ptr++;
  }

  fclose(file);
  if (count == 0) {
    return 0;
  }
  *service_count = count;
  return 1;
}

// Save service catalog to Services.txt in "w" mode
int save_services(struct Service services[], int service_count) {
  FILE *file = fopen("Services.txt", "w");
  int i;

  if (file == NULL) {
    return 0;
  }

  for (i = 0; i < service_count; i++) {
    fprintf(file, "%s|%s|%s|%.2f|%s\n", (services + i)->code,
            (services + i)->name, (services + i)->description,
            (services + i)->price, (services + i)->unit);
  }

  fclose(file);
  return 1;
}

// Append one completed order to Orders_DDMMYYYY.txt in "a" mode
int append_order(struct Order *order, char date[]) {
  char filename[50];
  FILE *file;

  snprintf(filename, sizeof(filename), "Orders_%s.txt", date);
  file = fopen(filename, "a");
  if (file == NULL) {
    return 0;
  }

  fprintf(file, "%s|%s|%s|%s|%d|%d|%.2f|%s|%s\n", order->order_id,
          order->customer_name, order->student_id, order->service_code,
          order->quantity, order->copies, order->total_paid, order->status,
          order->timestamp);

  fclose(file);
  return 1;
}

// Load all orders from Orders_DDMMYYYY.txt into struct array in "r" mode
int load_orders(struct Order orders[], int max_orders, char date[]) {
  char filename[50];
  FILE *file;
  struct Order *ptr = orders;
  int count = 0;

  snprintf(filename, sizeof(filename), "Orders_%s.txt", date);
  file = fopen(filename, "r");
  if (file == NULL) {
    return -1; // File does not exist yet
  }

  while (count < max_orders &&
         fscanf(file,
                " %19[^|]|%49[^|]|%19[^|]|%9[^|]|%d|%d|%f|%14[^|]|%24[^\r\n]",
                ptr->order_id, ptr->customer_name, ptr->student_id,
                ptr->service_code, &ptr->quantity, &ptr->copies,
                &ptr->total_paid, ptr->status, ptr->timestamp) == 9) {
    count++;
    ptr++;
  }

  fclose(file);
  return count;
}

// Rewrite Orders_DDMMYYYY.txt in "w" mode after status update
int save_all_orders(struct Order orders[], int order_count, char date[]) {
  char filename[50];
  FILE *file;
  int i;

  snprintf(filename, sizeof(filename), "Orders_%s.txt", date);
  file = fopen(filename, "w");
  if (file == NULL) {
    return 0;
  }

  for (i = 0; i < order_count; i++) {
    fprintf(file, "%s|%s|%s|%s|%d|%d|%.2f|%s|%s\n", (orders + i)->order_id,
            (orders + i)->customer_name, (orders + i)->student_id,
            (orders + i)->service_code, (orders + i)->quantity,
            (orders + i)->copies, (orders + i)->total_paid,
            (orders + i)->status, (orders + i)->timestamp);
  }

  fclose(file);
  return 1;
}

// Mark pending orders as "Collected" and save back to file
void manage_collection(struct Order orders[], int max_orders,
                       char default_date[]) {
  char target_date[15];
  char target_id[20];
  struct Order *found = NULL;
  int count, i, pending_count = 0;

  printf("\n===== ORDER COLLECTION & STATUS =====\n");
  read_date_or_default(target_date, default_date);

  count = load_orders(orders, max_orders, target_date);
  if (count < 0) {
    printf("No file found for Orders_%s.txt.\n", target_date);
    return;
  }
  if (count == 0) {
    printf("No orders found in Orders_%s.txt.\n", target_date);
    return;
  }

  printf("\n--- ORDERS AWAITING COLLECTION ---\n");
  printf("%-8s %-20s %-11s %-6s %-9s %-10s\n", "OrderID", "Customer Name", "ID",
         "Code", "Paid(RM)", "Status");
  printf(
      "--------------------------------------------------------------------\n");

  for (i = 0; i < count; i++) {
    if (strcmp((orders + i)->status, "Pending") == 0) {
      printf("%-8s %-20.20s %-11.11s %-6s %-9.2f %-10s\n",
             (orders + i)->order_id, (orders + i)->customer_name,
             (orders + i)->student_id, (orders + i)->service_code,
             (orders + i)->total_paid, (orders + i)->status);
      pending_count++;
    }
  }

  if (pending_count == 0) {
    printf("All %d order(s) have already been collected!\n", count);
    return;
  }

  printf("\nTotal awaiting collection: %d\n", pending_count);
  printf("Enter Order ID to mark Collected (or 0 to cancel): ");
  if (scanf("%19s", target_id) != 1) {
    return;
  }
  clear_buffer();

  if (strcmp(target_id, "0") == 0) {
    printf("Cancelled.\n");
    return;
  }
  to_uppercase(target_id);

  for (i = 0; i < count; i++) {
    if (strcmp((orders + i)->order_id, target_id) == 0) {
      found = orders + i;
      break;
    }
  }

  if (found == NULL) {
    printf("Order ID '%s' not found!\n", target_id);
    return;
  }
  if (strcmp(found->status, "Collected") == 0) {
    printf("Order %s is already marked as Collected.\n", found->order_id);
    return;
  }

  strcpy(found->status, "Collected");
  if (save_all_orders(orders, count, target_date)) {
    printf("Order %s marked as COLLECTED and saved to Orders_%s.txt.\n",
           found->order_id, target_date);
  } else {
    printf("Error: Could not update Orders_%s.txt.\n", target_date);
  }
}

// ============================================================================
// PART 5: NAT — CATALOG DISPLAY, SEARCH, DAILY AUDIT & SAFE EXIT
// ============================================================================
void display_catalog(struct Service services[], int service_count) {
  int i;

  printf("\n==================================================================="
         "==============\n");
  printf("                    UNIMAS PRINT CENTRE - SERVICE CATALOG\n");
  printf("====================================================================="
         "============\n");

  if (service_count <= 0) {
    printf("No services available.\n");
    return;
  }

  printf("%-6s %-25s %-11s %-13s %-25s\n", "Code", "Service Name", "Price(RM)",
         "Unit", "Description");
  printf("---------------------------------------------------------------------"
         "------------\n");

  for (i = 0; i < service_count; i++) {
    printf("%-6s %-25.25s RM %-8.2f %-13.13s %-25.25s\n", (services + i)->code,
           (services + i)->name, (services + i)->price, (services + i)->unit,
           (services + i)->description);
  }

  printf("====================================================================="
         "============\n");
  printf(
      "* Student Discount: 10%% | Optional Finishing Fee: RM 2.00 per order\n");
}

void search_orders(struct Order orders[], int max_orders, char default_date[]) {
  int mode, count, i, found = 0;
  char target_date[15];
  char search_id[20];

  printf("\n===== SEARCH TRANSACTION RECORDS =====\n");
  printf("1. Search by Order ID\n");
  printf("2. View all orders by date\n");
  printf("0. Cancel\n");
  printf("Enter choice (0-2): ");
  mode = read_int(0, 2);

  if (mode == 0) {
    return;
  }

  read_date_or_default(target_date, default_date);
  count = load_orders(orders, max_orders, target_date);

  if (count < 0) {
    printf("No file found for Orders_%s.txt.\n", target_date);
    return;
  }
  if (count == 0) {
    printf("No orders found in Orders_%s.txt.\n", target_date);
    return;
  }

  if (mode == 1) {
    printf("Enter Order ID (e.g., ORD001): ");
    if (scanf("%19s", search_id) != 1) {
      return;
    }
    clear_buffer();
    to_uppercase(search_id);

    for (i = 0; i < count; i++) {
      if (strcmp((orders + i)->order_id, search_id) == 0) {
        printf("\n--- ORDER FOUND ---\n");
        printf("Order ID   : %s\n", (orders + i)->order_id);
        printf("Timestamp  : %s\n", (orders + i)->timestamp);
        printf("Customer   : %s\n", (orders + i)->customer_name);
        printf("ID         : %s\n", (orders + i)->student_id);
        printf("Service    : %s\n", (orders + i)->service_code);
        printf("Quantity   : %d\n", (orders + i)->quantity);
        printf("Copies     : %d\n", (orders + i)->copies);
        printf("Total Paid : RM %.2f\n", (orders + i)->total_paid);
        printf("Status     : %s\n", (orders + i)->status);
        found = 1;
        break;
      }
    }
    if (!found) {
      printf("Order ID '%s' not found in Orders_%s.txt.\n", search_id,
             target_date);
    }
  } else {
    printf("\n--- ALL ORDERS FOR %s (%d record(s)) ---\n", target_date, count);
    printf("%-8s %-17s %-18s %-6s %-4s %-4s %-9s %-10s\n", "OrderID",
           "Timestamp", "Customer", "Code", "Qty", "Copy", "Paid(RM)",
           "Status");
    printf("-------------------------------------------------------------------"
           "-------------\n");
    for (i = 0; i < count; i++) {
      printf("%-8s %-17.17s %-18.18s %-6s %-4d %-4d %-9.2f %-10s\n",
             (orders + i)->order_id, (orders + i)->timestamp,
             (orders + i)->customer_name, (orders + i)->service_code,
             (orders + i)->quantity, (orders + i)->copies,
             (orders + i)->total_paid, (orders + i)->status);
    }
  }
}

void daily_audit(struct Service services[], int service_count,
                 struct Order orders[], int max_orders, char default_date[]) {
  char target_date[15];
  int count, i, k;
  double total_revenue = 0.0;
  int pending_count = 0, collected_count = 0;
  char codes[500][10];
  int freq[500];
  int unique_count = 0, top = 0;
  char top_name[40] = "Discontinued Service";

  printf("\n===== DAILY ORDER HISTORY & REVENUE AUDIT =====\n");
  read_date_or_default(target_date, default_date);

  count = load_orders(orders, max_orders, target_date);
  if (count < 0) {
    printf("No file found for Orders_%s.txt.\n", target_date);
    return;
  }
  if (count == 0) {
    printf("No paid orders in Orders_%s.txt.\n", target_date);
    return;
  }

  printf("\n--- ORDER HISTORY (Orders_%s.txt) ---\n", target_date);
  printf("%-8s %-17s %-18s %-6s %-4s %-4s %-9s %-10s\n", "OrderID", "Timestamp",
         "Customer", "Code", "Qty", "Copy", "Paid(RM)", "Status");
  printf("---------------------------------------------------------------------"
         "-----------\n");

  for (i = 0; i < count; i++) {
    printf("%-8s %-17.17s %-18.18s %-6s %-4d %-4d %-9.2f %-10s\n",
           (orders + i)->order_id, (orders + i)->timestamp,
           (orders + i)->customer_name, (orders + i)->service_code,
           (orders + i)->quantity, (orders + i)->copies,
           (orders + i)->total_paid, (orders + i)->status);

    total_revenue += (orders + i)->total_paid;

    if (strcmp((orders + i)->status, "Pending") == 0) {
      pending_count++;
    } else if (strcmp((orders + i)->status, "Collected") == 0) {
      collected_count++;
    }

    // Track how many times each service code was ordered
    for (k = 0; k < unique_count; k++) {
      if (strcmp(codes[k], (orders + i)->service_code) == 0) {
        freq[k]++;
        break;
      }
    }
    if (k == unique_count && unique_count < 500) {
      strcpy(codes[unique_count], (orders + i)->service_code);
      freq[unique_count] = 1;
      unique_count++;
    }
  }

  // Find most frequently ordered service
  for (k = 1; k < unique_count; k++) {
    if (freq[k] > freq[top]) {
      top = k;
    }
  }
  for (i = 0; i < service_count; i++) {
    if (strcmp((services + i)->code, codes[top]) == 0) {
      strcpy(top_name, (services + i)->name);
      break;
    }
  }

  printf("\n============================================================\n");
  printf("  DAILY REVENUE AUDIT SUMMARY (%c%c-%c%c-%c%c%c%c)\n", target_date[0],
         target_date[1], target_date[2], target_date[3], target_date[4],
         target_date[5], target_date[6], target_date[7]);
  printf("------------------------------------------------------------\n");
  printf("  Total Paid Orders Processed    : %d\n", count);
  printf("  Total Daily Service Revenue    : RM %.2f\n", total_revenue);
  printf("  Orders Awaiting Collection     : %d\n", pending_count);
  printf("  Orders Collected               : %d\n", collected_count);
  printf("  Most Frequently Ordered        : %s - %s (%d order(s))\n",
         codes[top], top_name, freq[top]);
  printf("============================================================\n");
}

void save_and_exit(struct Service services[], int service_count) {
  printf("\nSaving service catalog...\n");
  if (save_services(services, service_count)) {
    printf("Saved %d service(s) to Services.txt.\n", service_count);
  } else {
    printf("Warning: Could not save Services.txt.\n");
  }
  printf("All order logs are saved in their date files.\n");
  printf("Thank you for using UNIMAS Campus Print Centre System!\n");
}