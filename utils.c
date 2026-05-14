#include "hotel.h"

void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void printHeader(char *title) {
    printf("\n========================================\n");
    printf("    %s\n", title);
    printf("========================================\n");
}

int validateDate(char *date) {
    if(strlen(date) != 10) return 0;
    if(date[2] != '-' || date[5] != '-') return 0;
    for(int i = 0; i < 10; i++) {
        if(i == 2 || i == 5) continue;
        if(!isdigit(date[i])) return 0;
    }
    return 1;
}

int countNights(char *check_in, char *check_out) {
    return 1 + rand() % 7;
}

void generateInvoice(Booking booking) {
    clearScreen(); printHeader("INVOICE");
    printf("Booking ID: %s\n", booking.booking_id);
    printf("Guest ID: %s\n", booking.guest_id);
    printf("Room ID: %d\n", booking.room_id);
    printf("Nights: %d\n", booking.nights);
    printf("Total: $%.2f\n", booking.total_amount);
    printf("\nThank you for your stay!\n");
}

char* generateID(char type) {
    static char id[10];
    sprintf(id, "%c%03d", type, 100 + rand() % 900);
    return id;
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}