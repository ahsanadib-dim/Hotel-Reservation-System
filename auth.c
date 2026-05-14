#include "hotel.h"

void guestRegistration() {
    Guest new_guest;
    
    printHeader("GUEST REGISTRATION");
    
    printf("Enter your full name: ");
    fgets(new_guest.name, 50, stdin);
    new_guest.name[strcspn(new_guest.name, "\n")] = 0;
    
    printf("Enter email address: ");
    fgets(new_guest.email, 100, stdin);
    new_guest.email[strcspn(new_guest.email, "\n")] = 0;
    
    printf("Enter phone number: ");
    fgets(new_guest.phone, 15, stdin);
    new_guest.phone[strcspn(new_guest.phone, "\n")] = 0;
    
    printf("Choose a password: ");
    fgets(new_guest.password, 20, stdin);
    new_guest.password[strcspn(new_guest.password, "\n")] = 0;
    
    // Generate guest ID
    strcpy(new_guest.guest_id, generateID('G'));
    
    // Add to array
    if(guest_count < MAX_GUESTS) {
        guests[guest_count] = new_guest;
        guest_count++;
        saveGuests();
        
        printf("\n=== Registration successful! ===\n");
        printf("Your Guest ID: %s\n", new_guest.guest_id);
        printf("Please remember your ID and password.\n");
    } else {
        printf("\nMaximum guest limit reached!\n");
    }
    
    printf("Press Enter to continue...");
    getchar();
}

int guestLogin(char *guest_id) {
    char input_id[20], input_pass[50];
    
    printHeader("GUEST LOGIN");
    
    printf("Enter Guest ID: ");
    fgets(input_id, 20, stdin);
    input_id[strcspn(input_id, "\n")] = 0;
    
    printf("Enter Password: ");
    fgets(input_pass, 50, stdin);
    input_pass[strcspn(input_pass, "\n")] = 0;
    
    for(int i = 0; i < guest_count; i++) {
        if(strcmp(guests[i].guest_id, input_id) == 0 && 
           strcmp(guests[i].password, input_pass) == 0) {
            strcpy(guest_id, input_id);
            return 1;
        }
    }
    
    return 0;
}

int adminLogin() {
    char username[50], password[50];
    
    printHeader("ADMIN LOGIN");
    
    printf("Enter Admin Username: ");
    fgets(username, 50, stdin);
    username[strcspn(username, "\n")] = 0;
    
    printf("Enter Admin Password: ");
    fgets(password, 50, stdin);
    password[strcspn(password, "\n")] = 0;
    
    // Debug output
    printf("\nDEBUG: You entered -> Username: '%s', Password: '%s'\n", username, password);
    printf("DEBUG: Expected -> Username: 'admin', Password: 'admin123'\n");
    
    if(strcmp(username, "admin") == 0 && strcmp(password, "admin123") == 0) {
        return 1;
    }
    
    return 0;
}

void logout() {
    printf("\nLogging out...\n");
    printf("Press Enter to continue...");
    getchar();
}