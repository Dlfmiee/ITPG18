#include <stdio.h>      // For input and output functions
#include <string.h>     // For string handling functions
#include <ctype.h>      // For character checking and conversion
#include <time.h>       // For getting the current date and time

// ==========================================
// STRUCTURES
// ==========================================

// Store information about each printing service
struct Service {
    char code[10];          // Unique code for the service
    char name[40];          // Name of the service
    char description[80];   // Description of the service
    float price;            // Price for one unit
    char unit[20];          // Unit of measurement, e.g. per page
};

// Store information about each customer order
struct Order {
    char order_id[20];       // Unique order identification number
    char customer_name[50];  // Customer's name
    char student_id[20];     // Student or staff ID
    char service_code[10];   // Code of the selected service
    int quantity;            // Quantity ordered
    int copies;              // Number of copies
    float total_paid;        // Total amount paid
    char status[15];         // Order collection status
    char timestamp[25];      // Date and time of the order
};

// ==========================================
// FUNCTION PROTOTYPES
// ==========================================

// Functions for displaying menus and handling input
void init_default_services(struct Service services[], int *service_count);
void display_menu(char current_date[]);
void clear_buffer(void);
void pause_screen(void);
void to_uppercase(char text[]);
int compare_ignore_case(char first[], char second[]);

// Functions for date validation and handling
int is_valid_date(char date[]);
int get_current_date(char date_out[]);
void read_date_or_default(char date_out[], char default_date[]);

// Functions for receiving user input
int read_int(int min, int max);
float read_positive_float(void);
char read_yes_no(char prompt[]);

// Functions for admin service management
void admin_menu(struct Service services[], int *service_count, int max_services);
void add_service(struct Service services[], int *service_count, int max_services);
void update_service(struct Service services[], int service_count);
void delete_service(struct Service services[], int *service_count);

// Function for placing a new order
void place_order(struct Service services[], int service_count,
                 struct Order orders[], int *order_count, int max_orders,
                 char date[]);

// Functions for reading and saving data using text files
int load_services(struct Service services[], int *service_count, int max_services);
int save_services(struct Service services[], int service_count);
int append_order(struct Order *order, char date[]);
int load_orders(struct Order orders[], int max_orders, char date[]);
int save_all_orders(struct Order orders[], int order_count, char date[]);
void manage_collection(struct Order orders[], int max_orders, char default_date[]);

// Functions for displaying and searching order information
void display_catalog(struct Service services[], int service_count);
void search_orders(struct Order orders[], int max_orders, char default_date[]);
void daily_audit(struct Service services[], int service_count,
                 struct Order orders[], int max_orders, char default_date[]);
void save_and_exit(struct Service services[], int service_count);


// ==========================================
// PART 1: MAIN FUNCTION
// ==========================================

int main(void) {

    // Create arrays to store services and customer orders
    struct Service services[50];
    struct Order orders[500];

    int service_count = 0;  // Total number of available services
    int order_count = 0;    // Total number of orders for the current date
    int choice;             // Stores the user's menu choice

    char current_date[15];  // Stores the current date in DDMMYYYY format

    // Display the system heading
    printf("==================================================\n");
    printf("       UNIMAS CAMPUS PRINTING & DOCUMENT SERVICES\n");
    printf("==================================================\n");

    // Load existing services from Services.txt
    // If the file is unavailable, load the default services instead
    if (!load_services(services, &service_count, 50)) {
        init_default_services(services, &service_count);
    }

    // Repeat the main menu until the user selects option 7
    do {

        // Get the current date from the computer
        if (!get_current_date(current_date)) {
            printf("Unable to read current date.\n");
            return 1;
        }

        // Load orders belonging to the current date
        order_count = load_orders(orders, 500, current_date);

        // Start with zero orders if no valid order file is found
        if (order_count < 0) {
            order_count = 0;
        }

        // Display the main menu
        display_menu(current_date);

        printf("Enter your choice (1-7): ");
        choice = read_int(1, 7);

        // Perform an action based on the selected menu option
        switch (choice) {

            case 1:
                // Display the available services and their prices
                display_catalog(services, service_count);
                pause_screen();
                break;

            case 2:
                // Allow customers to place a new order and make payment
                place_order(services, service_count,
                            orders, &order_count, 500,
                            current_date);
                pause_screen();
                break;

            case 3:
                // Allow staff to update the collection status of orders
                manage_collection(orders, 500, current_date);
                pause_screen();
                break;

            case 4:
                // Allow administrators to manage the service catalog
                admin_menu(services, &service_count, 50);
                pause_screen();
                break;

            case 5:
                // Display daily order history and revenue information
                daily_audit(services, service_count,
                            orders, 500, current_date);
                pause_screen();
                break;

            case 6:
                // Search for transaction records using order ID or date
                search_orders(orders, 500, current_date);
                pause_screen();
                break;

            case 7:
                // Save the service catalog and exit the system
                save_and_exit(services, service_count);
                break;
        }

    } while (choice != 7); // Continue until the user selects Save & Exit

    return 0; // End the program successfully
}


// ==========================================
// INITIALIZE DEFAULT SERVICES
// ==========================================

// Store five default printing services when no service file is available

void init_default_services(struct Service services[], int *service_count) {

    // Use a pointer to access the service array
    struct Service *ptr = services;

    // First default service
    strcpy(ptr->code, "PR01");
    strcpy(ptr->name, "Black-and-White Printing");
    strcpy(ptr->description, "Standard A4 monochrome printing");
    ptr->price = 0.20f;
    strcpy(ptr->unit, "per page");

    ptr++; // Move to the next service record

    // Second default service
    strcpy(ptr->code, "PR02");
    strcpy(ptr->name, "Colour Printing");
    strcpy(ptr->description, "Full-colour A4 printing");
    ptr->price = 1.00f;
    strcpy(ptr->unit, "per page");

    ptr++; // Move to the next service record

    // Third default service
    strcpy(ptr->code, "PR03");
    strcpy(ptr->name, "Photocopying");
    strcpy(ptr->description, "Single/double-sided photocopying");
    ptr->price = 0.15f;
    strcpy(ptr->unit, "per page");

    ptr++; // Move to the next service record

    // Fourth default service
    strcpy(ptr->code, "PR04");
    strcpy(ptr->name, "Spiral Binding");
    strcpy(ptr->description, "Comb/spiral binding with cover");
    ptr->price = 5.00f;
    strcpy(ptr->unit, "per document");

    ptr++; // Move to the next service record

    // Fifth default service
    strcpy(ptr->code, "PR05");
    strcpy(ptr->name, "Lamination");
    strcpy(ptr->description, "Protective glossy lamination");
    ptr->price = 2.00f;
    strcpy(ptr->unit, "per sheet");

    // Update the total number of default services
    *service_count = 5;
}


// ==========================================
// DISPLAY MAIN MENU
// ==========================================

// Display the main menu and current date

void display_menu(char current_date[]) {

    printf("\n==================================================\n");
    printf("              UNIMAS PRINT CENTRE\n");
    printf("                   MAIN MENU\n");

    // Display the date in DD/MM/YYYY format
    printf("                Date: %.2s/%.2s/%.4s\n",
           current_date, current_date + 2, current_date + 4);

    printf("==================================================\n");

    // Display all available system functions
    printf("1. Browse Service Catalog & Prices\n");
    printf("2. Place New Print Order & Payment\n");
    printf("3. Order Collection & Status Management\n");
    printf("4. Admin: Manage Services\n");
    printf("5. Daily Order History & Revenue Audit\n");
    printf("6. Search Transaction Records\n");
    printf("7. Save & Exit\n");

    printf("==================================================\n");
}


// ==========================================
// INPUT HELPER FUNCTIONS
// ==========================================

// Remove leftover characters from the input buffer

void clear_buffer(void) {

    int ch;

    // Read characters until Enter or the end of input is reached
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}


// Pause the program until the user presses Enter

void pause_screen(void) {

    printf("\nPress Enter to continue...");
    clear_buffer();
}


// Convert lowercase letters in a string into uppercase letters

void to_uppercase(char text[]) {

    int i;

    // Go through each character in the string
    for (i = 0; text[i] != '\0'; i++) {
        text[i] = (char)toupper((unsigned char)text[i]);
    }
}


// Compare two strings without considering uppercase or lowercase

int compare_ignore_case(char first[], char second[]) {

    int i = 0;

    // Compare each character after converting it to uppercase
    while (first[i] != '\0' && second[i] != '\0') {

        if (toupper((unsigned char)first[i]) !=
            toupper((unsigned char)second[i])) {

            return 0; // Return 0 if the characters are different
        }

        i++;
    }

    // Return 1 if both strings have the same characters and length
    if (first[i] == '\0' && second[i] == '\0') {
        return 1;
    }

    return 0; // Return 0 if the strings are not equal
}


// Check whether the entered date is valid

int is_valid_date(char date[]) {

    // Store the maximum number of days in each month
    int days[12] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    int i;
    int d, m, y;

    // Check whether the date contains exactly 8 characters
    if (strlen(date) != 8) {
        return 0;
    }

    // Check whether all characters are numbers
    for (i = 0; i < 8; i++) {
        if (!isdigit((unsigned char)date[i])) {
            return 0;
        }
    }

    // Extract day, month and year from the date string
    d = (date[0] - '0') * 10 + (date[1] - '0');
    m = (date[2] - '0') * 10 + (date[3] - '0');

    y = (date[4] - '0') * 1000 +
        (date[5] - '0') * 100 +
        (date[6] - '0') * 10 +
        (date[7] - '0');

    // Check whether the month and year are within the accepted range
    if (m < 1 || m > 12 || y < 2000 || y > 2100) {
        return 0;
    }

    // Check whether the year is a leap year
    // February has 29 days during a leap year
    if ((y % 4 == 0 && y % 100 != 0) || y % 400 == 0) {
        days[1] = 29;
    }

    // Check whether the day is valid for the selected month
    if (d < 1 || d > days[m - 1]) {
        return 0;
    }

    return 1; // Return 1 when the date is valid
}


// Get the current date from the computer system

int get_current_date(char date_out[]) {

    time_t now;
    struct tm *local_time;

    // Get the current system time
    now = time(NULL);

    // Convert the time into local date and time information
    local_time = localtime(&now);

    // Check whether the time information is available
    if (local_time == NULL) {
        return 0;
    }

    // Store the date using DDMMYYYY format
    if (strftime(date_out, 15, "%d%m%Y", local_time) == 0) {
        return 0;
    }

    // Check whether the generated date is valid
    return is_valid_date(date_out);
}


// Allow the user to enter a date or use the default date

void read_date_or_default(char date_out[], char default_date[]) {

    char temp[32];

    while (1) {

        printf("Enter date (DDMMYYYY) [Enter for %s]: ", default_date);

        // Read the date entered by the user
        if (fgets(temp, sizeof(temp), stdin) == NULL) {
            strcpy(date_out, default_date);
            return;
        }

        // Clear extra characters if the input is too long
        if (strchr(temp, '\n') == NULL) {
            clear_buffer();
        }

        // Remove the newline character from the input
        temp[strcspn(temp, "\r\n")] = '\0';

        // Use the default date when the user presses Enter
        if (temp[0] == '\0') {
            strcpy(date_out, default_date);
            return;
        }

        // Accept the date if it passes the validation
        if (is_valid_date(temp)) {
            strcpy(date_out, temp);
            return;
        }

        printf("Invalid date. Please use DDMMYYYY.\n");
    }
}


// Read an integer within the specified minimum and maximum values

int read_int(int min, int max) {

    int value;
    int status;

    while (1) {

        // Read an integer from the user
        status = scanf("%d", &value);

        if (status == EOF) {
            return max;
        }

        // Accept the input if it is within the allowed range
        if (status == 1 && value >= min && value <= max) {
            clear_buffer();
            return value;
        }

        // Clear invalid input before asking again
        clear_buffer();

        printf("Invalid input. Enter a number between %d and %d: ",
               min, max);
    }
}


// Read a positive decimal number from the user

float read_positive_float(void) {

    float value;
    int status;

    while (1) {

        status = scanf("%f", &value);

        if (status == EOF) {
            return -1.0f;
        }

        // Accept only values greater than zero
        if (status == 1 && value > 0.0f) {
            clear_buffer();
            return value;
        }

        // Clear invalid input before asking again
        clear_buffer();

        printf("Invalid amount. Enter a value greater than 0: ");
    }
}


// Ask the user to enter Y or N

char read_yes_no(char prompt[]) {

    char ch;
    int status;

    while (1) {

        printf("%s", prompt);

        // Read one character from the user
        status = scanf(" %c", &ch);

        if (status == EOF) {
            return 'N';
        }

        clear_buffer();

        // Convert the answer into uppercase
        ch = (char)toupper((unsigned char)ch);

        // Accept only Y or N
        if (ch == 'Y' || ch == 'N') {
            return ch;
        }

        printf("Please enter Y or N.\n");
    }
}


// ==========================================
// PART 2: ADMIN SERVICE MANAGEMENT
// ==========================================

// Display the admin menu and allow administrators to manage services

void admin_menu(struct Service services[], int *service_count,
                int max_services) {

    int choice;

    do {

        printf("\n==========================================\n");
        printf("          ADMIN SERVICE MANAGEMENT\n");
        printf("==========================================\n");

        printf("1. Add New Service\n");
        printf("2. Update Existing Service\n");
        printf("3. Delete Service\n");
        printf("4. View Service Catalog\n");
        printf("5. Back to Main Menu\n");

        printf("Enter choice (1-5): ");

        choice = read_int(1, 5);

        // Perform the selected admin operation
        switch (choice) {

            case 1:
                // Add a new service
                add_service(services, service_count, max_services);
                break;

            case 2:
                // Update information about an existing service
                update_service(services, *service_count);
                break;

            case 3:
                // Delete a service from the catalog
                delete_service(services, service_count);
                break;

            case 4:
                // Display the current service catalog
                display_catalog(services, *service_count);
                break;

            case 5:
                // Return to the main menu
                printf("Returning to main menu...\n");
                break;
        }

    } while (choice != 5); // Repeat until the user chooses to go back
}


// Add a new service to the catalog

void add_service(struct Service services[], int *service_count,
                 int max_services) {

    struct Service new_svc; // Temporary storage for the new service
    struct Service *ptr;    // Pointer to check existing services

    int i;
    int duplicate;          // Checks whether the service code already exists

    // Check whether the catalog has reached its maximum capacity
    if (*service_count >= max_services) {
        printf("Service catalog is full.\n");
        return;
    }

    printf("\n========== ADD NEW SERVICE ==========\n");

    // Request a service code and check for duplicate codes
    while (1) {

        printf("Enter Service Code: ");

        if (scanf("%9s", new_svc.code) != 1) {
            return;
        }

        clear_buffer();

        // Convert the code into uppercase before storing it
        to_uppercase(new_svc.code);

        duplicate = 0;

        // Compare the new code with all existing service codes
        for (i = 0; i < *service_count; i++) {

            ptr = services + i;

            if (compare_ignore_case(ptr->code, new_svc.code)) {
                duplicate = 1;
                break;
            }
        }

        // Continue if the code does not already exist
        if (duplicate == 0) {
            break;
        }

        printf("Service code already exists. Try again.\n");
    }

    // Get the service name
    // The '|' character is not allowed because it separates file data
    while (1) {

        printf("Enter Service Name: ");

        if (scanf(" %39[^\n]", new_svc.name) != 1) {
            return;
        }

        clear_buffer();

        if (strchr(new_svc.name, '|') == NULL) {
            break;
        }

        printf("The name cannot contain '|'.\n");
    }

    // Get the service description
    while (1) {

        printf("Enter Description: ");

        if (scanf(" %79[^\n]", new_svc.description) != 1) {
            return;
        }

        clear_buffer();

        if (strchr(new_svc.description, '|') == NULL) {
            break;
        }

        printf("The description cannot contain '|'.\n");
    }

    // Get the price for one unit of the service
    printf("Enter Unit Price (RM): ");

    new_svc.price = read_positive_float();

    if (new_svc.price <= 0.0f) {
        return;
    }

    // Get the unit used for the service
    while (1) {

        printf("Enter Unit (e.g. per page): ");

        if (scanf(" %19[^\n]", new_svc.unit) != 1) {
            return;
        }

        clear_buffer();

        if (strchr(new_svc.unit, '|') == NULL) {
            break;
        }

        printf("The unit cannot contain '|'.\n");
    }

    // Store the new service at the next available array position
    services[*service_count] = new_svc;

    // Increase the number of available services
    *service_count = *service_count + 1;

    printf("\nNew service added successfully!\n");
    printf("Select Save & Exit from the main menu to save changes.\n");
}


// Update information about an existing service

void update_service(struct Service services[], int service_count) {

    char target_code[10]; // Stores the code of the service to update

    struct Service *target = NULL; // Points to the selected service

    int i;
    int field;             // Stores the selected field to update

    float new_price;

    // Check whether there are services available
    if (service_count <= 0) {
        printf("No services available.\n");
        return;
    }

    // Display the current service catalog
    display_catalog(services, service_count);

    printf("\nEnter Service Code to update (0 to cancel): ");

    if (scanf("%9s", target_code) != 1) {
        return;
    }

    clear_buffer();

    // Cancel the operation if the user enters 0
    if (strcmp(target_code, "0") == 0) {
        printf("Update cancelled.\n");
        return;
    }

    // Convert the entered code into uppercase
    to_uppercase(target_code);

    // Search for the selected service
    for (i = 0; i < service_count; i++) {

        if (compare_ignore_case(services[i].code, target_code)) {
            target = services + i;
            break;
        }
    }

    // Display an error if the service code is not found
    if (target == NULL) {
        printf("Service not found.\n");
        return;
    }

    printf("\nSelected Service: %s - %s\n",
           target->code, target->name);

    // Display the information that can be updated
    printf("\n1. Update Service Name\n");
    printf("2. Update Description\n");
    printf("3. Update Unit Price\n");
    printf("4. Update Unit\n");
    printf("0. Cancel\n");

    printf("Choose field: ");

    field = read_int(0, 4);

    // Cancel if the user selects 0
    if (field == 0) {
        printf("Update cancelled.\n");
        return;
    }

    // Update the service name
    if (field == 1) {

        while (1) {

            printf("Enter New Service Name: ");

            if (scanf(" %39[^\n]", target->name) != 1) {
                return;
            }

            clear_buffer();

            if (strchr(target->name, '|') == NULL) {
                break;
            }

            printf("The name cannot contain '|'.\n");
        }
    }

    // Update the service description
    else if (field == 2) {

        while (1) {

            printf("Enter New Description: ");

            if (scanf(" %79[^\n]", target->description) != 1) {
                return;
            }

            clear_buffer();

            if (strchr(target->description, '|') == NULL) {
                break;
            }

            printf("The description cannot contain '|'.\n");
        }
    }

    // Update the service price
    else if (field == 3) {

        printf("Enter New Unit Price (RM): ");

        new_price = read_positive_float();

        if (new_price <= 0.0f) {
            return;
        }

        target->price = new_price;
    }

    // Update the service unit
    else if (field == 4) {

        while (1) {

            printf("Enter New Unit: ");

            if (scanf(" %19[^\n]", target->unit) != 1) {
                return;
            }

            clear_buffer();

            if (strchr(target->unit, '|') == NULL) {
                break;
            }

            printf("The unit cannot contain '|'.\n");
        }
    }

    printf("\nService updated successfully!\n");
}


// Delete a service from the catalog

void delete_service(struct Service services[], int *service_count) {

    char target_code[10]; // Code of the service to delete

    int i;
    int found = -1;       // Stores the array position of the service

    char confirm;         // Stores the user's confirmation

    // Check whether there are services available
    if (*service_count <= 0) {
        printf("No services available.\n");
        return;
    }

    // Display the current catalog
    display_catalog(services, *service_count);

    printf("\nEnter Service Code to delete (0 to cancel): ");

    if (scanf("%9s", target_code) != 1) {
        return;
    }

    clear_buffer();

    // Cancel the operation if the user enters 0
    if (strcmp(target_code, "0") == 0) {
        printf("Deletion cancelled.\n");
        return;
    }

    // Convert the entered code into uppercase
    to_uppercase(target_code);

    // Search for the service code in the array
    for (i = 0; i < *service_count; i++) {

        if (compare_ignore_case(services[i].code, target_code)) {
            found = i;
            break;
        }
    }

    // Stop if the service code cannot be found
    if (found == -1) {
        printf("Service not found.\n");
        return;
    }

    // Display the selected service before deletion
    printf("\nService: %s - %s\n",
           services[found].code,
           services[found].name);

    // Ask the administrator to confirm the deletion
    confirm = read_yes_no("Confirm deletion? (Y/N): ");

    if (confirm != 'Y') {
        printf("Deletion cancelled.\n");
        return;
    }

    // Shift the remaining services one position to the left
    // This removes the selected service from the array
    for (i = found; i < *service_count - 1; i++) {
        services[i] = services[i + 1];
    }

    // Reduce the total number of services by one
    *service_count = *service_count - 1;

    printf("Service deleted successfully!\n");
}


// ==========================================
// PART 3: NEW ORDER AND BILLING
// ==========================================

// Allow customers to select a service, calculate payment and create an order

void place_order(struct Service services[], int service_count,
                 struct Order orders[], int *order_count, int max_orders,
                 char date[]) {

    struct Order new_order;       // Stores the new customer's order
    struct Service *selected = NULL; // Points to the selected service

    int i;
    int max_id = 0;                // Highest existing order number
    int parsed_id;                 // Stores the number extracted from an order ID
    int status;                    // Checks the result of scanf

    char is_student;               // Stores student discount eligibility
    char want_finishing;           // Stores finishing service selection

    double subtotal;
    double discount;
    double net_charge;
    double finishing_fee;
    double total_payable;

    double cash;                   // Amount of cash received
    double change;                 // Balance returned to the customer

    time_t now;
    struct tm *t;

    char time_str[10];

    // Check whether any services are available
    if (service_count <= 0) {
        printf("No services available.\n");
        return;
    }

    // Check whether the maximum order limit has been reached
    if (*order_count >= max_orders) {
        printf("Maximum order limit reached.\n");
        return;
    }

    printf("\n========== NEW PRINT ORDER ==========\n");

    // Display available services for the customer
    display_catalog(services, service_count);

    // Get the customer's name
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

    // Get the customer's student or staff ID
    while (1) {

        printf("Enter Student/Staff ID: ");

        if (scanf("%19s", new_order.student_id) != 1) {
            return;
        }

        clear_buffer();

        // Convert the ID into uppercase
        to_uppercase(new_order.student_id);

        if (strchr(new_order.student_id, '|') == NULL) {
            break;
        }

        printf("ID cannot contain '|'.\n");
    }

    // Ask the customer to select a service using its code
    while (1) {

        printf("Enter Service Code: ");

        if (scanf("%9s", new_order.service_code) != 1) {
            return;
        }

        clear_buffer();

        // Accept lowercase or uppercase service codes
        to_uppercase(new_order.service_code);

        selected = NULL;

        // Search for the selected service in the service array
        for (i = 0; i < service_count; i++) {

            if (compare_ignore_case(services[i].code,
                                    new_order.service_code)) {

                selected = services + i;
                break;
            }
        }

        // Continue if a matching service is found
        if (selected != NULL) {
            break;
        }

        printf("Invalid service code. Please try again.\n");
    }

    // Get the quantity and number of copies
    printf("Enter Quantity (%s): ", selected->unit);
    new_order.quantity = read_int(1, 100000);

    printf("Enter Number of Copies: ");
    new_order.copies = read_int(1, 10000);

    // Ask whether the customer qualifies for the 10% student discount
    is_student = read_yes_no(
        "Valid university student? (10%% discount) (Y/N): ");

    // Ask whether the customer wants the additional finishing service
    want_finishing = read_yes_no(
        "Add finishing service? (+RM 2.00) (Y/N): ");

    // Calculate the subtotal based on price, quantity and copies
    subtotal = (double)selected->price *
               new_order.quantity *
               new_order.copies;

    // Round the subtotal to two decimal places
    subtotal = (long)(subtotal * 100.0 + 0.5) / 100.0;

    // Calculate the 10% student discount if applicable
    if (is_student == 'Y') {
        discount = subtotal * 0.10;
        discount = (long)(discount * 100.0 + 0.5) / 100.0;
    }
    else {
        discount = 0.0;
    }

    // Calculate the amount after deducting the discount
    net_charge = subtotal - discount;

    // Add RM2.00 if the customer chooses finishing service
    if (want_finishing == 'Y') {
        finishing_fee = 2.00;
    }
    else {
        finishing_fee = 0.00;
    }

    // Calculate the final amount payable
    total_payable = net_charge + finishing_fee;

    // Display the payment summary before accepting cash
    printf("\n==========================================\n");
    printf("                 BILL\n");
    printf("==========================================\n");

    printf("Subtotal              : RM %.2f\n", subtotal);
    printf("Student Discount      : RM %.2f\n", discount);
    printf("Net Service Charge    : RM %.2f\n", net_charge);
    printf("Finishing Fee         : RM %.2f\n", finishing_fee);

    printf("------------------------------------------\n");
    printf("TOTAL PAYABLE         : RM %.2f\n", total_payable);
    printf("==========================================\n");

    // Accept cash only when it is equal to or greater than the total payable
    while (1) {

        printf("Enter Cash Tendered (RM): ");

        status = scanf("%lf", &cash);

        if (status == EOF) {
            return;
        }

        if (status == 1 && cash >= total_payable) {
            clear_buffer();
            break;
        }

        clear_buffer();

        printf("Insufficient cash. Please pay at least RM %.2f.\n",
               total_payable);
    }

    // Calculate the change returned to the customer
    change = cash - total_payable;

    // Generate the next order ID based on existing order records
    for (i = 0; i < *order_count; i++) {

        // Extract the number from an ID such as ORD001
        if (sscanf(orders[i].order_id,
                   "ORD%d", &parsed_id) == 1) {

            // Keep track of the highest order number
            if (parsed_id > max_id) {
                max_id = parsed_id;
            }
        }
    }

    // Create the next order ID
    sprintf(new_order.order_id, "ORD%03d", max_id + 1);

    // Store the total amount paid
    new_order.total_paid = (float)total_payable;

    // Set the initial collection status to Pending
    strcpy(new_order.status, "Pending");

    // Get the current time for the order receipt
    now = time(NULL);
    t = localtime(&now);

    if (t != NULL) {
        strftime(time_str, sizeof(time_str), "%H:%M", t);
    }
    else {
        strcpy(time_str, "00:00");
    }

    // Combine the date and time into the order timestamp
    sprintf(new_order.timestamp, "%.2s-%.2s-%.4s %s",
            date, date + 2, date + 4, time_str);

    // Display the completed payment receipt
    printf("\n==================================================\n");
    printf("             UNIMAS PRINT CENTRE\n");
    printf("                    RECEIPT\n");
    printf("==================================================\n");

    printf("Order ID         : %s\n", new_order.order_id);
    printf("Date / Time      : %s\n", new_order.timestamp);
    printf("Customer Name    : %s\n", new_order.customer_name);
    printf("Student/Staff ID : %s\n", new_order.student_id);

    printf("--------------------------------------------------\n");

    printf("Service          : %s - %s\n",
           selected->code, selected->name);

    printf("Unit Price       : RM %.2f\n", selected->price);
    printf("Quantity         : %d\n", new_order.quantity);
    printf("Copies           : %d\n", new_order.copies);

    printf("--------------------------------------------------\n");

    printf("Subtotal         : RM %.2f\n", subtotal);
    printf("Student Discount : RM %.2f\n", discount);
    printf("Net Charge       : RM %.2f\n", net_charge);
    printf("Finishing Fee    : RM %.2f\n", finishing_fee);

    printf("TOTAL PAYABLE    : RM %.2f\n", total_payable);
    printf("Cash Tendered    : RM %.2f\n", cash);
    printf("Change Due       : RM %.2f\n", change);

    printf("Status           : %s\n", new_order.status);

    printf("==================================================\n");

    // Save the new order into its daily transaction file
    if (append_order(&new_order, date)) {

        // Add the order to the current order array
        orders[*order_count] = new_order;

        // Increase the number of stored orders
        *order_count = *order_count + 1;

        printf("\nOrder saved successfully!\n");
        printf("Please keep your receipt for collection.\n");
    }
    else {

        // Display an error if the order cannot be saved
        printf("\nUnable to save order. Please contact the staff.\n");
    }
}


// ==========================================
// PART 4: FILE OPERATIONS
// ==========================================

// Load saved services from Services.txt

int load_services(struct Service services[], int *service_count,
                  int max_services) {

    FILE *file;

    // Pointer to access the service array
    struct Service *ptr = services;

    int count = 0;

    // Open the service file in read mode
    file = fopen("Services.txt", "r");

    // Return 0 if the file does not exist or cannot be opened
    if (file == NULL) {
        return 0;
    }

    // Read service records until the file ends or the array is full
    while (count < max_services) {

        // Read each field separated by the vertical bar
        if (fscanf(file,
                   " %9[^|]|%39[^|]|%79[^|]|%f|%19[^\r\n]",
                   ptr->code,
                   ptr->name,
                   ptr->description,
                   &ptr->price,
                   ptr->unit) != 5) {
            break;
        }

        // Keep service codes in uppercase
        to_uppercase(ptr->code);

        count++;
        ptr++;
    }

    // Close the file after reading
    fclose(file);

    // Return 0 if no service records were loaded
    if (count == 0) {
        return 0;
    }

    // Update the total number of loaded services
    *service_count = count;

    return 1; // Return 1 when loading is successful
}


// Save all service records into Services.txt

int save_services(struct Service services[], int service_count) {

    FILE *file;

    int i;

    // Open the file in write mode
    // Existing content will be replaced with the latest service records
    file = fopen("Services.txt", "w");

    if (file == NULL) {
        return 0;
    }

    // Write every service record into the file
    // The vertical bar separates each field
    for (i = 0; i < service_count; i++) {

        fprintf(file, "%s|%s|%s|%.2f|%s\n",
                services[i].code,
                services[i].name,
                services[i].description,
                services[i].price,
                services[i].unit);
    }

    // Close the file after saving
    fclose(file);

    return 1; // Return 1 when saving is successful
}


// Append a new order to its daily transaction file

int append_order(struct Order *order, char date[]) {

    char filename[50];

    FILE *file;

    // Check whether the date is valid before creating the filename
    if (!is_valid_date(date)) {
        return 0;
    }

    // Create a filename using the order date
    // Example: Orders_22122026.txt
    sprintf(filename, "Orders_%s.txt", date);

    // Open the file in append mode
    // New records will be added without deleting previous records
    file = fopen(filename, "a");

    if (file == NULL) {
        return 0;
    }

    // Write the order information into the daily file
    if (fprintf(file, "%s|%s|%s|%s|%d|%d|%.2f|%s|%s\n",
                order->order_id,
                order->customer_name,
                order->student_id,
                order->service_code,
                order->quantity,
                order->copies,
                order->total_paid,
                order->status,
                order->timestamp) < 0) {

        fclose(file);
        return 0;
    }

    // Check whether the file closes successfully
    if (fclose(file) != 0) {
        return 0;
    }

    return 1; // Return 1 when the order is saved successfully
}


// Load order records from a daily transaction file

int load_orders(struct Order orders[], int max_orders, char date[]) {

    char filename[50];
    char line[250];

    FILE *file;

    int count = 0;
    int result;

    // Check whether the requested date is valid
    if (!is_valid_date(date)) {
        return -1;
    }

    // Create the daily order filename
    sprintf(filename, "Orders_%s.txt", date);

    // Open the file in read mode
    file = fopen(filename, "r");

    // Return -1 if the file cannot be opened
    if (file == NULL) {
        return -1;
    }

    // Read the file one line at a time
    while (fgets(line, sizeof(line), file) != NULL) {

        // Check whether a record is longer than the input buffer
        if (strchr(line, '\n') == NULL && !feof(file)) {
            fclose(file);
            return -1;
        }

        // Check whether the order array has reached its maximum capacity
        if (count >= max_orders) {
            fclose(file);
            return -1;
        }

        // Separate the line into individual order fields
        result = sscanf(line,
            "%19[^|]|%49[^|]|%19[^|]|%9[^|]|%d|%d|%f|%14[^|]|%24[^\r\n]",
            orders[count].order_id,
            orders[count].customer_name,
            orders[count].student_id,
            orders[count].service_code,
            &orders[count].quantity,
            &orders[count].copies,
            &orders[count].total_paid,
            orders[count].status,
            orders[count].timestamp);

        // Check whether all nine fields were read successfully
        if (result != 9) {
            fclose(file);
            printf("Warning: An order record has an invalid format.\n");
            printf("The original file will not be rewritten.\n");
            return -1;
        }

        count++;
    }

    // Close the file after reading all records
    fclose(file);

    return count; // Return the total number of loaded orders
}


// Save all orders after their collection status has been updated

int save_all_orders(struct Order orders[], int order_count, char date[]) {

    char filename[50];
    char temp_filename[60];
    char backup_filename[60];

    FILE *file;

    int i;

    // Check the date and number of orders before saving
    if (!is_valid_date(date) || order_count < 0) {
        return 0;
    }

    // Create the original, temporary and backup filenames
    sprintf(filename, "Orders_%s.txt", date);
    sprintf(temp_filename, "Temp_Orders_%s.txt", date);
    sprintf(backup_filename, "Backup_Orders_%s.txt", date);

    // Create a temporary file to store the updated order records
    file = fopen(temp_filename, "w");

    if (file == NULL) {
        return 0;
    }

    // Write all updated orders into the temporary file
    for (i = 0; i < order_count; i++) {

        if (fprintf(file, "%s|%s|%s|%s|%d|%d|%.2f|%s|%s\n",
                    orders[i].order_id,
                    orders[i].customer_name,
                    orders[i].student_id,
                    orders[i].service_code,
                    orders[i].quantity,
                    orders[i].copies,
                    orders[i].total_paid,
                    orders[i].status,
                    orders[i].timestamp) < 0) {

            fclose(file);
            remove(temp_filename);
            return 0;
        }
    }

    // Close the temporary file after writing
    if (fclose(file) != 0) {
        remove(temp_filename);
        return 0;
    }

    // Remove an older backup file if one exists
    remove(backup_filename);

    // Rename the original file as a backup
    if (rename(filename, backup_filename) != 0) {
        remove(temp_filename);
        printf("Unable to create backup of original file.\n");
        return 0;
    }

    // Replace the original file with the updated temporary file
    if (rename(temp_filename, filename) != 0) {

        // Restore the backup if the replacement fails
        rename(backup_filename, filename);

        remove(temp_filename);

        printf("Unable to update original order file.\n");
        return 0;
    }

    // Remove the backup after the new file is successfully created
    remove(backup_filename);

    return 1; // Return 1 when updating is successful
}


// ==========================================
// ORDER COLLECTION MANAGEMENT
// ==========================================

// Allow staff to view pending orders and update collection status

void manage_collection(struct Order orders[], int max_orders,
                       char default_date[]) {

    char target_date[15]; // Date of the order records
    char target_id[20];   // Order ID selected for collection

    struct Order *found = NULL; // Pointer to the selected order

    int count;
    int i;
    int pending_count = 0;

    printf("\n==========================================\n");
    printf("         ORDER COLLECTION STATUS\n");
    printf("==========================================\n");

    // Ask the staff to select a date or use the current date
    read_date_or_default(target_date, default_date);

    // Load orders belonging to the selected date
    count = load_orders(orders, max_orders, target_date);

    if (count < 0) {
        printf("No valid order records found for this date.\n");
        return;
    }

    if (count == 0) {
        printf("No orders available.\n");
        return;
    }

    // Display orders that are still waiting for collection
    printf("\n========== PENDING ORDERS ==========\n");

    printf("%-8s %-20s %-11s %-6s %-9s %-10s\n",
           "OrderID", "Customer Name", "ID",
           "Code", "Paid(RM)", "Status");

    printf("---------------------------------------------------------------\n");

    for (i = 0; i < count; i++) {

        // Display only orders with Pending status
        if (compare_ignore_case(orders[i].status, "Pending")) {

            printf("%-8s %-20.20s %-11.11s %-6s %-9.2f %-10s\n",
                   orders[i].order_id,
                   orders[i].customer_name,
                   orders[i].student_id,
                   orders[i].service_code,
                   orders[i].total_paid,
                   orders[i].status);

            pending_count++;
        }
    }

    // Check whether there are any pending orders
    if (pending_count == 0) {
        printf("All orders have been collected.\n");
        return;
    }

    printf("\nTotal Pending Orders: %d\n", pending_count);

    // Ask staff to enter the order ID to update
    printf("Enter Order ID to mark as Collected (0 to cancel): ");

    if (scanf("%19s", target_id) != 1) {
        return;
    }

    clear_buffer();

    // Convert the order ID into uppercase
    to_uppercase(target_id);

    // Cancel the operation if the user enters 0
    if (strcmp(target_id, "0") == 0) {
        printf("Collection cancelled.\n");
        return;
    }

    // Search for the selected order
    for (i = 0; i < count; i++) {

        if (compare_ignore_case(orders[i].order_id, target_id)) {
            found = orders + i;
            break;
        }
    }

    // Display an error if the order ID cannot be found
    if (found == NULL) {
        printf("Order ID not found.\n");
        return;
    }

    // Prevent an order from being collected more than once
    if (compare_ignore_case(found->status, "Collected")) {
        printf("This order has already been collected.\n");
        return;
    }

    // Change the order status from Pending to Collected
    strcpy(found->status, "Collected");

    // Save the updated order records into the daily file
    if (save_all_orders(orders, count, target_date)) {

        printf("\nOrder %s marked as COLLECTED.\n", found->order_id);
        printf("Transaction record updated successfully.\n");
    }
    else {

        printf("Unable to update order status.\n");
    }
}


// ==========================================
// PART 5: CATALOG DISPLAY
// ==========================================

// Display all available printing services and their prices

void display_catalog(struct Service services[], int service_count) {

    int i;

    printf("\n===============================================================\n");
    printf("               UNIMAS PRINT CENTRE\n");
    printf("                  SERVICE CATALOG\n");
    printf("===============================================================\n");

    // Check whether there are services available
    if (service_count <= 0) {
        printf("No services available.\n");
        return;
    }

    // Display the table headings
    printf("%-6s %-25s %-13s %-15s %-25s\n",
           "Code", "Service Name", "Price(RM)",
           "Unit", "Description");

    printf("---------------------------------------------------------------\n");

    // Display each service stored in the service array
    for (i = 0; i < service_count; i++) {

        printf("%-6s %-25.25s RM %-10.2f %-15.15s %-25.25s\n",
               services[i].code,
               services[i].name,
               services[i].price,
               services[i].unit,
               services[i].description);
    }

    printf("===============================================================\n");

    // Display the available discounts and additional charges
    printf("Student Discount: 10%%\n");
    printf("Optional Finishing Fee: RM 2.00 per order\n");
}


// ==========================================
// SEARCH TRANSACTION RECORDS
// ==========================================

// Allow users to search for an order or view all orders by date

void search_orders(struct Order orders[], int max_orders,
                   char default_date[]) {

    int mode;       // Stores the selected search method
    int count;      // Number of orders loaded
    int i;
    int found = 0;  // Indicates whether the requested order exists

    char target_date[15];
    char search_id[20];

    printf("\n==========================================\n");
    printf("        SEARCH TRANSACTION RECORDS\n");
    printf("==========================================\n");

    // Display the available search methods
    printf("1. Search by Order ID\n");
    printf("2. View All Orders by Date\n");
    printf("0. Cancel\n");

    printf("Enter choice: ");

    mode = read_int(0, 2);

    // Stop if the user selects Cancel
    if (mode == 0) {
        return;
    }

    // Ask for the date of the transaction records
    read_date_or_default(target_date, default_date);

    // Load orders from the selected daily file
    count = load_orders(orders, max_orders, target_date);

    if (count < 0) {
        printf("No valid order records found for this date.\n");
        return;
    }

    if (count == 0) {
        printf("No orders available.\n");
        return;
    }

    // Search for one specific order using its ID
    if (mode == 1) {

        printf("Enter Order ID: ");

        if (scanf("%19s", search_id) != 1) {
            return;
        }

        clear_buffer();

        // Convert the entered order ID into uppercase
        to_uppercase(search_id);

        // Compare the entered ID with the stored order IDs
        for (i = 0; i < count; i++) {

            if (compare_ignore_case(orders[i].order_id, search_id)) {

                // Display the details of the matching order
                printf("\n========== ORDER DETAILS ==========\n");

                printf("Order ID   : %s\n", orders[i].order_id);
                printf("Timestamp  : %s\n", orders[i].timestamp);
                printf("Customer   : %s\n", orders[i].customer_name);
                printf("ID         : %s\n", orders[i].student_id);
                printf("Service    : %s\n", orders[i].service_code);
                printf("Quantity   : %d\n", orders[i].quantity);
                printf("Copies     : %d\n", orders[i].copies);
                printf("Total Paid : RM %.2f\n", orders[i].total_paid);
                printf("Status     : %s\n", orders[i].status);

                printf("===================================\n");

                found = 1;
                break;
            }
        }

        // Display a message if no matching order is found
        if (found == 0) {
            printf("Order ID not found.\n");
        }
    }

    // Display all orders for the selected date
    else {

        printf("\n========== DAILY ORDER RECORDS ==========\n");

        printf("Date: %s\n", target_date);

        printf("%-8s %-17s %-18s %-6s %-4s %-4s %-9s %-10s\n",
               "OrderID", "Timestamp", "Customer",
               "Code", "Qty", "Copy", "Paid(RM)", "Status");

        printf("--------------------------------------------------------------------------\n");

        // Display every order record in the array
        for (i = 0; i < count; i++) {

            printf("%-8s %-17.17s %-18.18s %-6s %-4d %-4d %-9.2f %-10s\n",
                   orders[i].order_id,
                   orders[i].timestamp,
                   orders[i].customer_name,
                   orders[i].service_code,
                   orders[i].quantity,
                   orders[i].copies,
                   orders[i].total_paid,
                   orders[i].status);
        }
    }
}


// ==========================================
// DAILY ORDER HISTORY AND REVENUE AUDIT
// ==========================================

// Display daily transactions and calculate the revenue summary

void daily_audit(struct Service services[], int service_count,
                 struct Order orders[], int max_orders,
                 char default_date[]) {

    char target_date[15];

    int count;
    int i;
    int k;

    double total_revenue = 0.0; // Stores the total daily revenue

    int pending_count = 0;      // Number of orders awaiting collection
    int collected_count = 0;   // Number of orders already collected

    // Arrays used to count orders for each service
    char codes[500][10];
    int freq[500];

    int unique_count = 0; // Number of different services ordered
    int top = 0;          // Position of the most frequently ordered service

    char top_name[40] = "Discontinued Service";

    printf("\n==========================================\n");
    printf("       DAILY REVENUE AND ORDER AUDIT\n");
    printf("==========================================\n");

    // Ask for the date to view or use the current date
    read_date_or_default(target_date, default_date);

    // Load order records for the selected date
    count = load_orders(orders, max_orders, target_date);

    if (count < 0) {
        printf("No valid order records found for this date.\n");
        return;
    }

    if (count == 0) {
        printf("No paid orders available.\n");
        return;
    }

    // Display the daily order history
    printf("\n========== ORDER HISTORY ==========\n");

    printf("%-8s %-17s %-18s %-6s %-4s %-4s %-9s %-10s\n",
           "OrderID", "Timestamp", "Customer",
           "Code", "Qty", "Copy", "Paid(RM)", "Status");

    printf("--------------------------------------------------------------------------\n");

    // Process every order to calculate the daily summary
    for (i = 0; i < count; i++) {

        // Display the current order record
        printf("%-8s %-17.17s %-18.18s %-6s %-4d %-4d %-9.2f %-10s\n",
               orders[i].order_id,
               orders[i].timestamp,
               orders[i].customer_name,
               orders[i].service_code,
               orders[i].quantity,
               orders[i].copies,
               orders[i].total_paid,
               orders[i].status);

        // Add the order payment to the total daily revenue
        total_revenue += orders[i].total_paid;

        // Count orders based on their collection status
        if (compare_ignore_case(orders[i].status, "Pending")) {
            pending_count++;
        }
        else if (compare_ignore_case(orders[i].status, "Collected")) {
            collected_count++;
        }

        // Check whether the service code already exists in the frequency array
        for (k = 0; k < unique_count; k++) {

            if (compare_ignore_case(codes[k], orders[i].service_code)) {
                freq[k]++;
                break;
            }
        }

        // Add a new service code if it has not been counted before
        if (k == unique_count && unique_count < 500) {

            strcpy(codes[unique_count], orders[i].service_code);
            to_uppercase(codes[unique_count]);

            freq[unique_count] = 1;
            unique_count++;
        }
    }

    // Find the service with the highest order frequency
    for (k = 1; k < unique_count; k++) {

        if (freq[k] > freq[top]) {
            top = k;
        }
    }

    // Find the service name using its service code
    if (unique_count > 0) {

        for (i = 0; i < service_count; i++) {

            if (compare_ignore_case(services[i].code, codes[top])) {
                strcpy(top_name, services[i].name);
                break;
            }
        }
    }

    // Display the final daily audit summary
    printf("\n==================================================\n");
    printf("              DAILY AUDIT SUMMARY\n");
    printf("==================================================\n");

    printf("Date                            : %.2s/%.2s/%.4s\n",
           target_date, target_date + 2, target_date + 4);

    printf("Total Paid Orders               : %d\n", count);

    printf("Total Daily Revenue             : RM %.2f\n",
           total_revenue);

    printf("Orders Awaiting Collection      : %d\n",
           pending_count);

    printf("Orders Collected                : %d\n",
           collected_count);

    // Display the most frequently ordered service
    if (unique_count > 0) {

        printf("Most Frequently Ordered Service : %s - %s\n",
               codes[top], top_name);

        printf("Number of Orders                : %d\n",
               freq[top]);
    }

    printf("==================================================\n");
}


// ==========================================
// SAVE AND EXIT
// ==========================================

// Save the service catalog and close the system

void save_and_exit(struct Service services[], int service_count) {

    printf("\n==================================================\n");
    printf("                 SYSTEM SHUTDOWN\n");
    printf("==================================================\n");

    // Save the latest service information into Services.txt
    if (save_services(services, service_count)) {
        printf("Service catalog saved successfully.\n");
    }
    else {
        printf("Unable to save service catalog.\n");
    }

    // Order records are already stored in their respective daily files
    printf("Transaction records are stored in daily files.\n");

    printf("\nThank you for using UNIMAS Print Centre!\n");

    printf("==================================================\n");
}
