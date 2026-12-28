#include <stdio.h>
#include <string.h>

#define TOTAL_SEATS 20

struct Seat {
    int seatNo;
    char passengerName[40];
    int age;
    int isBooked;
};

struct Seat seats[TOTAL_SEATS];

void initializeSeats(void) {
    for (int i = 0; i < TOTAL_SEATS; i++) {
        seats[i].seatNo = i + 1;
        seats[i].passengerName[0] = '\0';
        seats[i].age = 0;
        seats[i].isBooked = 0;
    }
}

void bookSeat(void) {
    int choice, age;

    printf("Enter seat number (1-%d): ", TOTAL_SEATS);
    if (scanf("%d", &choice) != 1) {
        printf("Invalid input!\n");
        return;
    }

    if (choice < 1 || choice > TOTAL_SEATS) {
        printf("Invalid seat number!\n");
        return;
    }

    if (seats[choice - 1].isBooked == 1) {
        printf("Seat already booked!\n");
        return;
    }

    printf("Enter passenger name: ");
    scanf(" %39[^\n]", seats[choice - 1].passengerName);

    printf("Enter passenger age: ");
    if (scanf("%d", &age) != 1 || age <= 0 || age > 120) {
        printf("Invalid age!\n");
        seats[choice - 1].passengerName[0] = '\0';
        return;
    }

    seats[choice - 1].age = age;
    seats[choice - 1].isBooked = 1;
    printf("Seat booked successfully!\n");
}

void cancelSeat(void) {
    int choice;

    printf("Enter seat number to cancel: ");
    if (scanf("%d", &choice) != 1) {
        printf("Invalid input!\n");
        return;
    }

    if (choice < 1 || choice > TOTAL_SEATS) {
        printf("Invalid seat number!\n");
        return;
    }

    if (seats[choice - 1].isBooked == 0) {
        printf("Seat is already empty!\n");
        return;
    }

    seats[choice - 1].isBooked = 0;
    seats[choice - 1].passengerName[0] = '\0';
    seats[choice - 1].age = 0;
    printf("Booking cancelled successfully!\n");
}

void searchPassenger(void) {
    char name[40];
    int found = 0;

    printf("Enter passenger name: ");
    scanf(" %39[^\n]", name);

    for (int i = 0; i < TOTAL_SEATS; i++) {
        if (seats[i].isBooked == 1 &&
            strcmp(seats[i].passengerName, name) == 0) {
            printf("\nPassenger: %s\n", seats[i].passengerName);
            printf("Age: %d\n", seats[i].age);
            printf("Seat Number: %d\n", seats[i].seatNo);
            found = 1;
        }
    }

    if (!found) {
        printf("Passenger not found!\n");
    }
}

void displaySeats(void) {
    int booked = 0;

    printf("\n----- SEAT MAP -----\n");
    printf("[ B ] = Booked    [ A ] = Available\n\n");

    for (int i = 0; i < TOTAL_SEATS; i++) {
        if (seats[i].isBooked == 1) {
            printf("[%2d B] ", seats[i].seatNo);
            booked++;
        } else {
            printf("[%2d A] ", seats[i].seatNo);
        }

        if ((i + 1) % 4 == 0) {
            printf("\n");
        }
    }

    printf("\nTotal seats: %d\n", TOTAL_SEATS);
    printf("Booked seats: %d\n", booked);
    printf("Available seats: %d\n", TOTAL_SEATS - booked);
    printf("Occupancy: %.2f%%\n", booked * 100.0 / TOTAL_SEATS);
}

void autoBookSeat(void) {
    for (int i = 0; i < TOTAL_SEATS; i++) {
        if (seats[i].isBooked == 0) {
            int age;

            printf("Enter passenger name: ");
            scanf(" %39[^\n]", seats[i].passengerName);

            printf("Enter passenger age: ");
            if (scanf("%d", &age) != 1 || age <= 0 || age > 120) {
                printf("Invalid age!\n");
                seats[i].passengerName[0] = '\0';
                return;
            }

            seats[i].age = age;
            seats[i].isBooked = 1;
            printf("Automatically booked seat number: %d\n", seats[i].seatNo);
            return;
        }
    }

    printf("No seats available!\n");
}

int main(void) {
    int choice;

    initializeSeats();

    do {
        printf("\n===== SEAT BOOKING SYSTEM =====\n");
        printf("1. Book Seat\n");
        printf("2. Cancel Booking\n");
        printf("3. Search Passenger\n");
        printf("4. Display Seat Map\n");
        printf("5. Auto Book Seat\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number.\n");
            return 1;
        }

        switch (choice) {
            case 1: bookSeat(); break;
            case 2: cancelSeat(); break;
            case 3: searchPassenger(); break;
            case 4: displaySeats(); break;
            case 5: autoBookSeat(); break;
            case 6: printf("Thank you!\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 6);

    return 0;
}
