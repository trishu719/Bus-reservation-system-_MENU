#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Global variables
int totalBooked = 0, totalCancelled = 0;
char regUser[20];
char regPass[20];

// Bus data
char busTypes[5][20] = {
    "Mini Bus",
    "AC Bus",
    "Non-AC Bus",
    "Sleeper Bus",
    "Luxury Bus"
};
char busNumbers[5][10] = {
    "MB101", "AC202", "NAC303", "SL404", "LX505"
};
char routes[5][20] = {
    "Mathura", "Prayagraj", "Ayodhya", "Jaipur", "Mumbai"
};
int totalSeats[] = {25, 50, 50, 40, 60};
int bookedSeats[] = {0, 0, 0, 0, 0};
int fareRates[] = {300, 600, 400, 700, 900};

// Function declarations
void signup();
int login();
void menu();
void bookTicket();
void cancelTicket();
void checkStatus();

// MAIN FUNCTION
int main() {
    int choice;

    while (1) {
        printf("\n\n===== BUS RESERVATION SYSTEM =====\n");
        printf("1. Sign Up\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1)
            signup();
        else if (choice == 2) {
            if (login()) {
                printf("\nLogin Successful! Welcome, %s\n", regUser);
                menu();
            } else {
                printf("\nInvalid Username or Password!\n");
            }
        } else if (choice == 3) {
            printf("\nThank you for using the system!\n");
            exit(0);
        } else {
            printf("\nInvalid choice! Try again.\n");
        }
    }
    return 0;
}

// SIGNUP FUNCTION
void signup() {
    printf("\n===== SIGN UP =====\n");
    printf("Enter new username: ");
    scanf("%s", regUser);
    printf("Enter new password: ");
    scanf("%s", regPass);
    printf("\nAccount created successfully! Please login.\n");
}

// LOGIN FUNCTION
int login() {
    char user[20], pass[20];
    printf("\n===== LOGIN =====\n");
    printf("Enter username: ");
    scanf("%s", user);
    printf("Enter password: ");
    scanf("%s", pass);

    if (strcmp(user, regUser) == 0 && strcmp(pass, regPass) == 0)
        return 1;
    else
        return 0;
}

// MENU FUNCTION
void menu() {
    int choice;
    while (1) {
        printf("\n===== MAIN MENU =====\n");
        printf("1. Book Ticket\n");
        printf("2. Cancel Ticket\n");
        printf("3. Check Status\n");
        printf("4. Logout\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1)
            bookTicket();
        else if (choice == 2)
            cancelTicket();
        else if (choice == 3)
            checkStatus();
        else if (choice == 4) {
            printf("\nLogging out...\n");
            return;
        } else
            printf("\nInvalid choice! Try again.\n");
    }
}

// BOOK TICKET FUNCTION
void bookTicket() {
    int route, seats;

    printf("\n===== BOOK TICKET =====\n");
    printf("Select Route:\n");
    for (int i = 0; i < 5; i++) {
        printf("%d. Aligarh -> %s (%s - %s, %d seats, Rs.%d)\n",
               i + 1, routes[i], busTypes[i], busNumbers[i],
               totalSeats[i], fareRates[i]);
    }

    printf("Enter your route: ");
    scanf("%d", &route);

    if (route < 1 || route > 5) {
        printf("\nInvalid route!\n");
        return;
    }

    int index = route - 1;

    printf("Enter number of seats: ");
    scanf("%d", &seats);

    if (seats <= 0) {
        printf("Invalid number of seats!\n");
        return;
    }

    if (seats > totalSeats[index]) {
        printf("\nOnly %d seats available in %s!\n",
               totalSeats[index], busTypes[index]);
        return;
    }

    totalSeats[index] -= seats;
    bookedSeats[index] += seats;
    totalBooked += seats;

    printf("\nBooking Successful!\n");
    printf("Route: Aligarh -> %s\n", routes[index]);
    printf("Bus Type: %s\n", busTypes[index]);
    printf("Bus Number: %s\n", busNumbers[index]);
    printf("Seats Booked: %d\n", seats);
    printf("Total Fare: Rs.%d\n", seats * fareRates[index]);
}

// CANCEL TICKET FUNCTION
void cancelTicket() {
    int route, seats;

    printf("\n===== CANCEL TICKET =====\n");
    for (int i = 0; i < 5; i++) {
        printf("%d. Aligarh -> %s (%s - %s)\n",
               i + 1, routes[i], busTypes[i], busNumbers[i]);
    }

    printf("Enter your route: ");
    scanf("%d", &route);

    if (route < 1 || route > 5) {
        printf("\nInvalid route!\n");
        return;
    }

    int index = route - 1;

    printf("Enter number of seats to cancel: ");
    scanf("%d", &seats);

    if (seats <= 0 || seats > bookedSeats[index]) {
        printf("Invalid number of seats to cancel!\n");
        return;
    }

    totalSeats[index] += seats;
    bookedSeats[index] -= seats;
    totalBooked -= seats;

    printf("\nCancellation Successful!\n");
    printf("Route: Aligarh -> %s\n", routes[index]);
    printf("Bus Type: %s\n", busTypes[index]);
    printf("Bus Number: %s\n", busNumbers[index]);
    printf("Seats Cancelled: %d\n", seats);
}

// CHECK SEAT AVAILABILITY FUNCTION
void checkStatus() {
    printf("\n===== SEAT AVAILABILITY =====\n");
    for (int i = 0; i < 5; i++) {
        printf("%d. Aligarh -> %s | Bus: %s | Type: %s | Available: %d | Booked: %d | Fare: Rs.%d\n",
               i + 1, routes[i], busNumbers[i], busTypes[i],
               totalSeats[i], bookedSeats[i], fareRates[i]);
    }
    printf("\nTotal Seats Booked (All Buses): %d\n", totalBooked);
}
