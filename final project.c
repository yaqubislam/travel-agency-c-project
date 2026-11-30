#include <stdio.h>
#include <string.h>
/* ---------- 1. Structures ---------- */
struct Package {
    int id;
    char destination[30];
    int days;
    float price;
    char time[20];
};
struct Group {
    char name[15];
    int people;
    char bed[20];
    float discount;
};
struct User {
    char username[30];
    char password[30];
};
struct Booking {
    int id;
    char username[30];
    char phone[15];
    int pkgIndex;
    int grpIndex;
    float total;
    float grpDiscount;
    float specDiscount;
    float finalPay;
    char customerName[50];
};
/* ---------- 2. Predefined Data (Global Arrays) ---------- */
struct Package packages[5] = {
    {1, "Cox's Bazar",  7, 5000, "10:00 PM (Via Bus)"},
    {2, "Rangamati",    4, 4500, "10:30 PM (Via Bus)"},
    {3, "Sajek    ",    5, 3500, "5:30 PM (Via Bus)"},
    {4, "Saint Martin", 5, 6000, "5:00 PM (Via Bus)"},
    {5, "Sreemangal",   4, 4000, "11:30 PM (Via Bus)"}
};

struct Group groups[4] = {
    {"Single", 1, "1 Single Bed",  0},
    {"Duo",    2, "1 Double Bed",  5},
    {"Four",   4, "2 Double Beds", 10},
    {"Eight",  8, "4 Double Beds", 15}
};
/* Global variables to track logged-in user and current selection */
char currentUser[30] = "";
int selectedPackage = -1;
int selectedGroup = -1;
/* ---------- 3. Helper Functions ---------- */
/* Checks if phone number is 11 digits and starts with 01 */
int checkPhone(char phone[]) {
    if (strlen(phone) != 11) {
        return 0;
    }
    if (phone[0] != '0' || phone[1] != '1') {
        return 0;
    }
    for (int i = 0; i < 11; i++) {
        if (phone[i] < '0' || phone[i] > '9') {
            return 0;
        }
    }
    return 1;
}
/* ---------- 4. Booking & Dashboard Functions ---------- */
void bookPackage() {
    int package_choice , group_choice;
    printf("\n--- TOUR PACKAGES ---\n");
    printf("ID\tDestination\tDays\tPrice (Per Person)\n");
    for (int i = 0; i < 5; i++) {
        printf("%d\t%s\t%d\tTk %.2f\n",
               packages[i].id, packages[i].destination,
               packages[i].days, packages[i].price);
    }
    printf("Includes: 4-star hotel, Breakfast, Snacks, Lunch, Dinner .\n");

    printf("Select Package (1-5): ");
    scanf("%d", &package_choice);
    if (package_choice < 1 || package_choice > 5) {
        printf("\nInvalid package number!\n");
        return;
    }

    printf("\n--- GROUP OPTIONS ---\n");
    printf("No\tGroup\tPeople\tBeds\t\tDiscount\n");
    for (int i = 0; i < 4; i++) {
        printf("%d\t%s\t%d\t%s\t%.2f%%\n",
               i + 1, groups[i].name, groups[i].people,
               groups[i].bed, groups[i].discount);
    }

    printf("Select Group (1-4): ");
    scanf("%d", &group_choice);
    if (group_choice < 1 || group_choice > 4) {
        printf("\nInvalid group number!\n");
        return;
    }

    /* Subtract 1 because array index starts from 0 */
    selectedPackage = package_choice - 1;
    selectedGroup = group_choice - 1;

    printf("\nSelected: %s (%s group)\n",
           packages[selectedPackage].destination,
           groups[selectedGroup].name);
    printf("Now go to 'Checkout' (Option 2) to confirm your booking.\n");
}

void checkoutBooking() {
    if (selectedPackage == -1 || selectedGroup == -1) {
        printf("\nPlease select a package from 'Book Packages' first!\n");
        return;
    }

    struct Booking booking_information, temp;
    printf("\n--- CHECKOUT ---\n");

    printf("Enter customer full name: ");
    scanf(" %[^\n]", booking_information.customerName);

    printf("Enter phone number (11 digits, starts with 01): ");
    scanf("%s", booking_information.phone);

    if (checkPhone(booking_information.phone) == 0) {
        printf("\nInvalid phone number! Must be 11 digits starting with 01.\n");
        return;
    }

    /* Count existing bookings in file to get the next Booking ID */
    int count = 0;
    FILE *fp = fopen("bookings.txt", "r");
    if (fp != NULL) {
        while (fscanf(fp, "%d %s %s %d %d %f %f %f %f %[^\n]",
                      &temp.id, temp.username, temp.phone, &temp.pkgIndex,
                      &temp.grpIndex, &temp.total, &temp.grpDiscount,
                      &temp.specDiscount, &temp.finalPay, temp.customerName) == 10) {
            count++;
        }
        fclose(fp);
    }

    booking_information.id = count + 1;
    strcpy(booking_information.username, currentUser);
    booking_information.pkgIndex = selectedPackage;
    booking_information.grpIndex = selectedGroup;

    /* Simple price and discount calculation */
    float pricePerPerson = packages[booking_information.pkgIndex].price;
    int people = groups[booking_information.grpIndex].people;
    float discountRate = groups[booking_information.grpIndex].discount;

    booking_information.total = pricePerPerson * people;
    booking_information.grpDiscount = (booking_information.total * discountRate) / 100;

    float afterGroupDiscount = booking_information.total - booking_information.grpDiscount;
    booking_information.specDiscount = (afterGroupDiscount * 40) / 100;   /* 40% checkout discount */
    booking_information.finalPay = afterGroupDiscount - booking_information.specDiscount;

    /* Save booking to file */
    fp = fopen("bookings.txt", "a");
    if (fp == NULL) {
        printf("\nError saving booking!\n");
        return;
    }
    fprintf(fp, "%d %s %s %d %d %f %f %f %f %s\n",
            booking_information.id, booking_information.username, booking_information.phone, booking_information.pkgIndex, booking_information.grpIndex,
            booking_information.total, booking_information.grpDiscount, booking_information.specDiscount, booking_information.finalPay, booking_information.customerName);
    fclose(fp);

    /* Print Receipt */
    printf("\n========================================\n");
    printf("            BOOKING RECEIPT\n");
    printf("========================================\n");
    printf("Booking ID        : %d\n", booking_information.id);
    printf("Customer Name     : %s\n", booking_information.customerName);
    printf("Phone Number      : %s\n", booking_information.phone);
    printf("Destination       : %s (%d days)\n", packages[booking_information.pkgIndex].destination, packages[booking_information.pkgIndex].days);
    printf("Group & People    : %s (%d people)\n", groups[booking_information.grpIndex].name, groups[booking_information.grpIndex].people);
    printf("Bed Allocation    : %s\n", groups[booking_information.grpIndex].bed);
    printf("----------------------------------------\n");
    printf("Package Total     : Tk %.2f\n", booking_information.total);
    printf("Group Discount    : Tk %.2f (%.2f%%)\n", booking_information.grpDiscount, groups[booking_information.grpIndex].discount);
    printf("Checkout Discount : Tk %.2f (40%%)\n", booking_information.specDiscount);
    printf("Final Payable     : Tk %.2f\n", booking_information.finalPay);
    printf("Reporting Time    : %s\n", packages[booking_information.pkgIndex].time);
    printf("----------------------------------------\n");
    printf("Please pay at our office counter minimum 3 days before departure.\n");
    printf("\nNOTE: If payment is not completed at least 3 days before the scheduled\n       departure date, the booking will be automatically cancelled.\n");
    printf("========================================\n");

    /* Reset selection after checkout */
    selectedPackage = -1;
    selectedGroup = -1;
}

void myBookings() {
    struct Booking booking_record  ;
    int found = 0;

    printf("\n--- MY BOOKINGS ---\n");
    FILE *fp = fopen("bookings.txt", "r");
    if (fp != NULL) {
        while (fscanf(fp, "%d %s %s %d %d %f %f %f %f %[^\n]",
                      &booking_record.id, booking_record.username, booking_record.phone, &booking_record.pkgIndex,
                      &booking_record.grpIndex, &booking_record.total, &booking_record.grpDiscount,
                      &booking_record.specDiscount, &booking_record.finalPay, booking_record.customerName) == 10) {

            if (strcmp(booking_record.username, currentUser) == 0) {
                found = 1;
                printf("Booking ID     : %d\n", booking_record.id);
                printf("Customer       : %s (%s)\n", booking_record.customerName, booking_record.phone);
                printf("Destination    : %s (%d days)\n",
                       packages[booking_record.pkgIndex].destination, packages[booking_record.pkgIndex].days);
                printf("Group          : %s (%d people)\n",
                       groups[booking_record.grpIndex].name, groups[booking_record.grpIndex].people);
                printf("Final Payable  : Tk %.2f\n", booking_record.finalPay);
                printf("Reporting Time : %s\n", packages[booking_record.pkgIndex].time);
                printf("----------------------------------\n");
            }
        }
        fclose(fp);
    }

    if (found == 0) {
        printf("\nYou have no bookings yet.\n");
    }
}

void userDashboard() {
    int choice = 0;
    selectedPackage = -1;
    selectedGroup = -1;

    while (choice != 4) {
        printf("\n========== USER DASHBOARD ==========\n");
        printf("1. Book Packages\n");
        printf("2. Checkout\n");
        printf("3. My Bookings\n");
        printf("4. Log Out\n");
        printf("Enter choice (1-4): ");
        scanf("%d", &choice);

        if (choice == 1) {
            bookPackage();
        } else if (choice == 2) {
            checkoutBooking();
        } else if (choice == 3) {
            myBookings();
        } else if (choice == 4) {
            printf("\nLogged out successfully.\n");
        } else {
            printf("\nInvalid choice! Try again.\n");
        }
    }
}
/* ---------- 5. Sign Up & Log In Functions ---------- */
void signUp() {
    struct User input, saved;
    printf("\n--- SIGN UP ---\n");
    printf("Enter username(without spaces): ");
    scanf("%s", input.username);
    printf("Enter password : ");
    scanf("%s", input.password);
    /* Check if username already exists in users.txt */
    FILE *fp = fopen("users.txt", "r");
    if (fp != NULL) {
        while (fscanf(fp, "%s %s", saved.username, saved.password) == 2) {
            if (strcmp(saved.username, input.username) == 0) {
                printf("\nUsername already exists! Choose another one.\n");
                fclose(fp);
                return;
            }
        }
        fclose(fp);
    }

    /* Save new user to users.txt */
    fp = fopen("users.txt", "a");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }
    fprintf(fp, "%s %s\n", input.username, input.password);
    fclose(fp);

    printf("\nRegistration successful! Please log in.\n");
}

void loginUser() {
    struct User input, saved;
    int found = 0;

    printf("\n--- LOG IN ---\n");
    printf("Enter username: ");
    scanf("%s", input.username);
    printf("Enter password: ");
    scanf("%s", input.password);

    FILE *fp = fopen("users.txt", "r");
    if (fp != NULL) {
        while (fscanf(fp, "%s %s", saved.username, saved.password) == 2) {
            if (strcmp(saved.username, input.username) == 0 &&
                strcmp(saved.password, input.password) == 0) {
                found = 1;
                break;
            }
        }
        fclose(fp);
    }

    if (found == 1) {
        strcpy(currentUser, input.username);
        printf("\nLogin successful! Welcome, %s.\n", currentUser);
        userDashboard();
    } else {
        printf("\nIncorrect username or password.\n");
    }
}

/* ---------- 6. Main Function ---------- */

int main() {
    int choice = 0;

    while (choice != 3) {
        printf("\n================================\n");
        printf("    NINE-ELEVEN TRAVEL AGENCY\n");
        printf("================================\n");
        printf("1. Sign Up\n");
        printf("2. Log In\n");
        printf("3. Exit\n");
        printf("Enter choice (1-3): ");
        scanf("%d", &choice);

        if (choice == 1) {
            signUp();
        } else if (choice == 2) {
            loginUser();
        } else if (choice == 3) {
            printf("\nThank you for using our system. Goodbye!\n");
        } else {
            printf("\nInvalid choice! Please try again.\n");
        }
    }

    return 0;
}
