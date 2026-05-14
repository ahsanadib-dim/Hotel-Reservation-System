#include "hotel.h"

Guest guests[MAX_GUESTS];
Room rooms[MAX_ROOMS];
Booking bookings[MAX_BOOKINGS];
int guest_count = 0;
int room_count = 0;
int booking_count = 0;

int main() {
    int choice;
    char guest_id[10];
    int logged_in = 0;
    int is_admin = 0;
    
    // Load data
    loadGuests();
    loadRooms();
    loadBookings();
    
    srand(time(NULL));
    
    clearScreen();
    printHeader("HOTEL RESERVATION MANAGEMENT SYSTEM");
    
    while(1) {
        if(!logged_in) {
            printf("\n=== MAIN MENU ===\n");
            printf("1. Register as Guest\n");
            printf("2. Login\n");
            printf("3. View Available Rooms\n");
            printf("4. Exit System\n");
            printf("Enter your choice: ");
            
            if(scanf("%d", &choice) != 1) {
                printf("Invalid input!\n");
                while(getchar() != '\n'); // Clear buffer
                continue;
            }
            while(getchar() != '\n'); // Clear buffer
            
            switch(choice) {
                case 1:
                    guestRegistration();
                    break;
                case 2:
                    printf("\n1. Login as Guest\n");
                    printf("2. Login as Administrator\n");
                    printf("Enter choice: ");
                    
                    if(scanf("%d", &choice) != 1) {
                        printf("Invalid input!\n");
                        while(getchar() != '\n');
                        break;
                    }
                    while(getchar() != '\n');
                    
                    if(choice == 1) {
                        if(guestLogin(guest_id)) {
                            logged_in = 1;
                            is_admin = 0;
                            printf("\n=== Login successful! ===\n");
                        } else {
                            printf("\nLogin failed! Invalid credentials.\n");
                        }
                    } else if(choice == 2) {
                        if(adminLogin()) {
                            logged_in = 1;
                            is_admin = 1;
                            printf("\n=== Admin login successful! ===\n");
                        } else {
                            printf("\nAdmin login failed!\n");
                        }
                    }
                    break;
                case 3:
                    searchAvailableRooms();
                    break;
                case 4:
                    printf("\nSaving data...\n");
                    saveGuests();
                    saveRooms();
                    saveBookings();
                    printf("Thank you for using our system!\n");
                    exit(0);
                default:
                    printf("\nInvalid choice! Please try again.\n");
            }
        } else {
            if(is_admin) {
                adminMenu();
                logged_in = 0;
            } else {
                guestMenu(guest_id);
                logged_in = 0;
            }
        }
    }
    
    return 0;
}