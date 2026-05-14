#ifndef HOTEL_H
#define HOTEL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_GUESTS 100
#define MAX_ROOMS 50
#define MAX_BOOKINGS 200
#define ADMIN_USERNAME "admin"
#define ADMIN_PASSWORD "admin123"
#define TAX_RATE 0.15

typedef struct {
    char guest_id[10];
    char name[50];
    char email[100];
    char phone[15];
    char password[20];
} Guest;

typedef struct {
    int room_id;
    char type[20];
    float price;
    int is_available;
    char booked_by[10];
    char check_in[11];
    char check_out[11];
} Room;

typedef struct {
    char booking_id[10];
    char guest_id[10];
    int room_id;
    char check_in[11];
    char check_out[11];
    int nights;
    float room_charge;
    float tax;
    float total_amount;
    int is_cancelled;
    char status[20];
} Booking;

void loadGuests();
void saveGuests();
void loadRooms();
void saveRooms();
void loadBookings();
void saveBookings();
void guestRegistration();
int guestLogin(char *guest_id);
int adminLogin();
void logout();
void guestMenu(char *guest_id);
void searchAvailableRooms();
void makeReservation(char *guest_id);
void viewMyBookings(char *guest_id);
void cancelBooking(char *guest_id);
void checkOut(char *guest_id);
void adminMenu();
void addRoom();
void updateRoom();
void deleteRoom();
void viewAllRooms();
void viewAllBookings();
void viewGuestRecords();
void applyDynamicPricing();
void generateReport();
void clearScreen();
void printHeader(char *title);
int validateDate(char *date);
int compareDates(char *date1, char *date2);
int countNights(char *check_in, char *check_out);
float calculateTotal(float price, int nights);
void generateInvoice(Booking booking);
char* generateID(char type);

extern Guest guests[MAX_GUESTS];
extern Room rooms[MAX_ROOMS];
extern Booking bookings[MAX_BOOKINGS];
extern int guest_count;
extern int room_count;
extern int booking_count;

#endif