#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// --- Constants ---
#define MAX_FLIGHTS 100
#define MAX_BOOKINGS 100
#define FLIGHT_FILE "flights.dat"
#define BOOKING_FILE "bookings.dat"
#define ADMIN_PASS "admin123"

// --- Structures ---
typedef struct {
    int id;
    char origin[30];
    char destination[30];
    char date[15]; // DD/MM/YYYY
    float price;
    int seats;
} Flight;

typedef struct {
    int bookingId;
    int flightId;
    char passengerName[50];
    char passport[20];
} Booking;

// --- Global Arrays (In-Memory Database) ---
Flight flights[MAX_FLIGHTS];
Booking bookings[MAX_BOOKINGS];
int flightCount = 0;
int bookingCount = 0;

// --- Function Prototypes ---
void loadData();
void saveData();
void adminMenu();
void userMenu();
void addFlight();
void deleteFlight();
void viewAllBookings();
void searchFlights();
void bookFlight();
void cancelFlight();
void myBookings();
void clearBuffer();
int getFlightIndex(int id);

// --- MAIN FUNCTION ---
int main() {
    loadData(); // Load files on startup
    int choice;

    while (1) {
        system("cls || clear");
        printf("\n=== GLOBAL AIRLINE SYSTEM ===\n");
        printf("1. Admin Login\n");
        printf("2. Passenger Menu\n");
        printf("3. Exit\n");
        printf("-----------------------------\n");
        printf("Enter Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                char pass[20];
                printf("Enter Admin Password: ");
                scanf("%s", pass);
                if (strcmp(pass, ADMIN_PASS) == 0) {
                    adminMenu();
                } else {
                    printf("Incorrect Password!\n");
                    clearBuffer(); getchar();
                }
                break;
            }
            case 2: userMenu(); break;
            case 3: 
                saveData(); // Save before exit
                printf("Data Saved. Goodbye!\n");
                exit(0);
            default: printf("Invalid Choice.\n");
        }
    }
    return 0;
}

// --- ADMIN FEATURES ---
void adminMenu() {
    int choice;
    while (1) {
        system("cls || clear");
        printf("\n--- ADMIN DASHBOARD ---\n");
        printf("1. Add New Flight\n");
        printf("2. Delete Flight\n");
        printf("3. View All Bookings\n");
        printf("4. View All Flights\n");
        printf("5. Logout\n");
        printf("-----------------------\n");
        printf("Enter Choice: ");
        scanf("%d", &choice);

        if (choice == 5) break;

        switch (choice) {
            case 1: addFlight(); break;
            case 2: deleteFlight(); break;
            case 3: viewAllBookings(); break;
            case 4: 
                printf("\n%-5s %-15s %-15s %-10s %-8s %s\n", "ID", "Origin", "Dest", "Date", "Price", "Seats");
                for(int i=0; i<flightCount; i++) {
                    printf("%-5d %-15s %-15s %-10s %-8.2f %d\n", 
                        flights[i].id, flights[i].origin, flights[i].destination, 
                        flights[i].date, flights[i].price, flights[i].seats);
                }
                clearBuffer(); getchar();
                break;
        }
    }
}

void addFlight() {
    if (flightCount >= MAX_FLIGHTS) {
        printf("Database full!\n"); return;
    }
    Flight f;
    printf("\nEnter Flight ID: "); scanf("%d", &f.id);
    printf("Origin: "); scanf("%s", f.origin);
    printf("Destination: "); scanf("%s", f.destination);
    printf("Date (DD/MM/YYYY): "); scanf("%s", f.date);
    printf("Price: "); scanf("%f", &f.price);
    printf("Total Seats: "); scanf("%d", &f.seats);

    flights[flightCount++] = f;
    saveData();
    printf("Flight Added Successfully!\n");
    clearBuffer(); getchar();
}

void deleteFlight() {
    int id, found = 0;
    printf("\nEnter Flight ID to delete: ");
    scanf("%d", &id);

    for (int i = 0; i < flightCount; i++) {
        if (flights[i].id == id) {
            // Shift array left to delete
            for (int j = i; j < flightCount - 1; j++) {
                flights[j] = flights[j+1];
            }
            flightCount--;
            found = 1;
            printf("Flight Deleted.\n");
            saveData();
            break;
        }
    }
    if (!found) printf("Flight ID not found.\n");
    clearBuffer(); getchar();
}

void viewAllBookings() {
    printf("\n--- ALL BOOKINGS ---\n");
    for (int i = 0; i < bookingCount; i++) {
        printf("Ticket #%d | Flight %d | Passenger: %s | Passport: %s\n",
            bookings[i].bookingId, bookings[i].flightId, 
            bookings[i].passengerName, bookings[i].passport);
    }
    clearBuffer(); getchar();
}

// --- USER FEATURES ---
void userMenu() {
    int choice;
    while (1) {
        system("cls || clear");
        printf("\n--- PASSENGER MENU ---\n");
        printf("1. Search Flights\n");
        printf("2. Book Ticket\n");
        printf("3. Cancel Ticket\n");
        printf("4. View My Bookings\n");
        printf("5. Back to Main Menu\n");
        printf("----------------------\n");
        printf("Enter Choice: ");
        scanf("%d", &choice);

        if (choice == 5) break;

        switch (choice) {
            case 1: searchFlights(); break;
            case 2: bookFlight(); break;
            case 3: cancelFlight(); break;
            case 4: myBookings(); break;
        }
    }
}

void searchFlights() {
    char dest[30];
    printf("Enter Destination: ");
    scanf("%s", dest);
    
    printf("\nAvailable Flights to %s:\n", dest);
    printf("%-5s %-15s %-10s %-8s\n", "ID", "Origin", "Date", "Price");
    
    int found = 0;
    for (int i = 0; i < flightCount; i++) {
        if (strcasecmp(flights[i].destination, dest) == 0) { // Case insensitive
            printf("%-5d %-15s %-10s $%-8.2f\n", 
                flights[i].id, flights[i].origin, flights[i].date, flights[i].price);
            found = 1;
        }
    }
    if (!found) printf("No flights found.\n");
    clearBuffer(); getchar();
}

void bookFlight() {
    int flightId, idx;
    printf("Enter Flight ID: ");
    scanf("%d", &flightId);

    idx = getFlightIndex(flightId);
    if (idx == -1) { printf("Invalid Flight ID.\n"); clearBuffer(); getchar(); return; }
    if (flights[idx].seats <= 0) { printf("Flight Full!\n"); clearBuffer(); getchar(); return; }

    Booking b;
    b.bookingId = rand() % 9000 + 1000;
    b.flightId = flightId;
    
    printf("Enter Name: "); 
    clearBuffer(); 
    fgets(b.passengerName, 50, stdin);
    b.passengerName[strcspn(b.passengerName, "\n")] = 0; // Remove newline
    
    printf("Enter Passport Number: ");
    scanf("%s", b.passport);

    bookings[bookingCount++] = b;
    flights[idx].seats--; // Reduce seat count
    saveData();

    printf("Booking Confirmed! Your Ticket ID is %d\n", b.bookingId);
    clearBuffer(); getchar();
}

void cancelFlight() {
    int ticketId, found = 0;
    printf("Enter Ticket ID to Cancel: ");
    scanf("%d", &ticketId);

    for (int i = 0; i < bookingCount; i++) {
        if (bookings[i].bookingId == ticketId) {
            // Restore seat
            int fIdx = getFlightIndex(bookings[i].flightId);
            if (fIdx != -1) flights[fIdx].seats++;

            // Remove booking
            for (int j = i; j < bookingCount - 1; j++) {
                bookings[j] = bookings[j+1];
            }
            bookingCount--;
            found = 1;
            saveData();
            printf("Booking Cancelled. Refund Initiated.\n");
            break;
        }
    }
    if (!found) printf("Ticket ID not found.\n");
    clearBuffer(); getchar();
}

void myBookings() {
    char passport[20];
    printf("Enter your Passport Number: ");
    scanf("%s", passport);

    printf("\n--- YOUR BOOKINGS ---\n");
    int found = 0;
    for (int i = 0; i < bookingCount; i++) {
        if (strcmp(bookings[i].passport, passport) == 0) {
            printf("Ticket: %d | Flight: %d | Name: %s\n", 
                bookings[i].bookingId, bookings[i].flightId, bookings[i].passengerName);
            found = 1;
        }
    }
    if (!found) printf("No bookings found for this passport.\n");
    clearBuffer(); getchar();
}

// --- FILE HANDLING & UTILS ---
void loadData() {
    FILE *fp = fopen(FLIGHT_FILE, "rb");
    if (fp) {
        fread(&flightCount, sizeof(int), 1, fp);
        fread(flights, sizeof(Flight), flightCount, fp);
        fclose(fp);
    }

    fp = fopen(BOOKING_FILE, "rb");
    if (fp) {
        fread(&bookingCount, sizeof(int), 1, fp);
        fread(bookings, sizeof(Booking), bookingCount, fp);
        fclose(fp);
    }
}

void saveData() {
    FILE *fp = fopen(FLIGHT_FILE, "wb");
    if (fp) {
        fwrite(&flightCount, sizeof(int), 1, fp);
        fwrite(flights, sizeof(Flight), flightCount, fp);
        fclose(fp);
    }

    fp = fopen(BOOKING_FILE, "wb");
    if (fp) {
        fwrite(&bookingCount, sizeof(int), 1, fp);
        fwrite(bookings, sizeof(Booking), bookingCount, fp);
        fclose(fp);
    }
}

int getFlightIndex(int id) {
    for (int i = 0; i < flightCount; i++) {
        if (flights[i].id == id) return i;
    }
    return -1;
}

void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}