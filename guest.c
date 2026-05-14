#include "hotel.h"

void guestMenu(char *guest_id) {
    int choice;
    do {
        clearScreen();
        printHeader("GUEST DASHBOARD");
        printf("Welcome, %s\n\n", guest_id);
        printf("1. Search Available Rooms\n");
        printf("2. Make Reservation\n");
        printf("3. View My Bookings\n");
        printf("4. Cancel Booking\n");
        printf("5. Check Out\n");
        printf("6. Logout\n");
        printf("Enter your choice: ");
        scanf("%d", &choice); getchar();
        
        switch(choice) {
            case 1: searchAvailableRooms(); break;
            case 2: makeReservation(guest_id); break;
            case 3: viewMyBookings(guest_id); break;
            case 4: cancelBooking(guest_id); break;
            case 5: checkOut(guest_id); break;
            case 6: logout(); return;
            default: printf("Invalid choice!\n");
        }
    } while(1);
}

void searchAvailableRooms() {
    char date[11]; int found = 0;
    clearScreen(); printHeader("SEARCH AVAILABLE ROOMS");
    
    printf("Enter date (DD-MM-YYYY): ");
    fgets(date, 11, stdin); date[strcspn(date, "\n")] = 0;
    if(!validateDate(date)) { printf("Invalid date!\n"); getchar(); return; }
    
    printf("\n%-10s %-15s %-15s\n", "Room ID", "Type", "Price/Night");
    printf("-----------------------------------\n");
    for(int i = 0; i < room_count; i++) {
        if(rooms[i].is_available) {
            printf("%-10d %-15s $%-14.2f\n", rooms[i].room_id, rooms[i].type, rooms[i].price);
            found = 1;
        }
    }
    if(!found) printf("No available rooms.\n");
    printf("\nPress Enter to continue..."); getchar();
}

void makeReservation(char *guest_id) {
    char check_in[11], check_out[11];
    int room_id, room_index = -1;
    
    clearScreen(); printHeader("MAKE RESERVATION");
    printf("Available Rooms:\n");
    for(int i = 0; i < room_count; i++) {
        if(rooms[i].is_available) {
            printf("Room %d - %s - $%.2f per night\n", rooms[i].room_id, rooms[i].type, rooms[i].price);
        }
    }
    printf("-----------------------------------\n");
    
    printf("\nEnter Room ID to book: ");
    scanf("%d", &room_id); getchar();
    for(int i = 0; i < room_count; i++) {
        if(rooms[i].room_id == room_id && rooms[i].is_available) { room_index = i; break; }
    }
    if(room_index == -1) { printf("Room not available!\n"); getchar(); return; }
    
    printf("Enter check-in date (DD-MM-YYYY): ");
    fgets(check_in, 11, stdin); check_in[strcspn(check_in, "\n")] = 0;
    printf("Enter check-out date (DD-MM-YYYY): ");
    fgets(check_out, 11, stdin); check_out[strcspn(check_out, "\n")] = 0;
    
    if(!validateDate(check_in) || !validateDate(check_out)) { printf("Invalid date!\n"); getchar(); return; }
    
    int nights = countNights(check_in, check_out);
    Booking new_booking;
    strcpy(new_booking.booking_id, generateID('B'));
    strcpy(new_booking.guest_id, guest_id);
    new_booking.room_id = room_id;
    strcpy(new_booking.check_in, check_in);
    strcpy(new_booking.check_out, check_out);
    new_booking.nights = nights;
    new_booking.room_charge = rooms[room_index].price * nights;
    new_booking.tax = new_booking.room_charge * TAX_RATE;
    new_booking.total_amount = new_booking.room_charge + new_booking.tax;
    new_booking.is_cancelled = 0;
    strcpy(new_booking.status, "Confirmed");
    
    rooms[room_index].is_available = 0;
    strcpy(rooms[room_index].booked_by, guest_id);
    strcpy(rooms[room_index].check_in, check_in);
    strcpy(rooms[room_index].check_out, check_out);
    
    bookings[booking_count++] = new_booking;
    saveRooms(); saveBookings();
    
    printf("\n=== Reservation Successful! ===\n");
    printf("Booking ID: %s\n", new_booking.booking_id);
    printf("Total amount: $%.2f\n", new_booking.total_amount);
    printf("\nPress Enter to continue..."); getchar();
}

// Add these to guest.c

void viewMyBookings(char *guest_id) {
    printf("\n=== MY BOOKINGS ===\n");
    printf("Feature under development...\n");
    printf("Press Enter to continue...");
    getchar();
}

void cancelBooking(char *guest_id) {
    printf("\n=== CANCEL BOOKING ===\n");
    printf("Feature under development...\n");
    printf("Press Enter to continue...");
    getchar();
}

void checkOut(char *guest_id) {
    printf("\n=== CHECK OUT ===\n");
    printf("Feature under development...\n");
    printf("Press Enter to continue...");
    getchar();
}