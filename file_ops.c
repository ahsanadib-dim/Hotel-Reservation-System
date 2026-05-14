#include "hotel.h"

void loadGuests() {
    FILE *file = fopen("guests.txt", "r");
    if(file == NULL) {
        // Create empty file
        file = fopen("guests.txt", "w");
        if(file) {
            fclose(file);
        }
        guest_count = 0;
        printf("DEBUG: Created new guests.txt file\n");
        return;
    }
    
    guest_count = 0;
    char line[256];
    
    while(fgets(line, sizeof(line), file) && guest_count < MAX_GUESTS) {
        // Remove newline
        line[strcspn(line, "\n")] = 0;
        
        // Parse CSV line
        char *token = strtok(line, ",");
        if(token == NULL) continue;
        
        strcpy(guests[guest_count].guest_id, token);
        
        token = strtok(NULL, ",");
        if(token) strcpy(guests[guest_count].name, token);
        
        token = strtok(NULL, ",");
        if(token) strcpy(guests[guest_count].email, token);
        
        token = strtok(NULL, ",");
        if(token) strcpy(guests[guest_count].phone, token);
        
        token = strtok(NULL, ",");
        if(token) strcpy(guests[guest_count].password, token);
        
        guest_count++;
    }
    
    fclose(file);
    printf("DEBUG: Loaded %d guests from file\n", guest_count);
}

void saveGuests() {
    FILE *file = fopen("guests.txt", "w");
    if(file == NULL) {
        printf("Error: Cannot save guests data!\n");
        return;
    }
    
    for(int i = 0; i < guest_count; i++) {
        fprintf(file, "%s,%s,%s,%s,%s\n",
                guests[i].guest_id,
                guests[i].name,
                guests[i].email,
                guests[i].phone,
                guests[i].password);
    }
    
    fclose(file);
    printf("DEBUG: Saved %d guests to file\n", guest_count);
}

void loadRooms() {
    FILE *file = fopen("rooms.txt", "r");
    if(file == NULL) {
        // Create default rooms
        file = fopen("rooms.txt", "w");
        if(file) {
            fprintf(file, "101,Single,100.00,1, , , \n");
            fprintf(file, "102,Double,150.00,1, , , \n");
            fprintf(file, "103,Suite,300.00,1, , , \n");
            fprintf(file, "201,Single,100.00,1, , , \n");
            fprintf(file, "202,Double,150.00,1, , , \n");
            fclose(file);
        }
        
        // Reload
        file = fopen("rooms.txt", "r");
        if(file == NULL) {
            room_count = 0;
            return;
        }
    }
    
    room_count = 0;
    char line[256];
    
    while(fgets(line, sizeof(line), file) && room_count < MAX_ROOMS) {
        // Remove newline
        line[strcspn(line, "\n")] = 0;
        
        // Parse CSV line
        char *token = strtok(line, ",");
        if(token == NULL) continue;
        
        rooms[room_count].room_id = atoi(token);
        
        token = strtok(NULL, ",");
        if(token) strcpy(rooms[room_count].type, token);
        
        token = strtok(NULL, ",");
        if(token) rooms[room_count].price = atof(token);
        
        token = strtok(NULL, ",");
        if(token) rooms[room_count].is_available = atoi(token);
        
        token = strtok(NULL, ",");
        if(token) strcpy(rooms[room_count].booked_by, token);
        
        token = strtok(NULL, ",");
        if(token) strcpy(rooms[room_count].check_in, token);
        
        token = strtok(NULL, ",");
        if(token) strcpy(rooms[room_count].check_out, token);
        
        room_count++;
    }
    
    fclose(file);
    printf("DEBUG: Loaded %d rooms from file\n", room_count);
}

void saveRooms() {
    FILE *file = fopen("rooms.txt", "w");
    if(file == NULL) {
        printf("Error: Cannot save rooms data!\n");
        return;
    }
    
    for(int i = 0; i < room_count; i++) {
        fprintf(file, "%d,%s,%.2f,%d,%s,%s,%s\n",
                rooms[i].room_id,
                rooms[i].type,
                rooms[i].price,
                rooms[i].is_available,
                rooms[i].booked_by,
                rooms[i].check_in,
                rooms[i].check_out);
    }
    
    fclose(file);
    printf("DEBUG: Saved %d rooms to file\n", room_count);
}

void loadBookings() {
    FILE *file = fopen("bookings.txt", "r");
    if(file == NULL) {
        // Create empty file
        file = fopen("bookings.txt", "w");
        if(file) {
            fclose(file);
        }
        booking_count = 0;
        printf("DEBUG: Created new bookings.txt file\n");
        return;
    }
    
    booking_count = 0;
    char line[256];
    
    while(fgets(line, sizeof(line), file) && booking_count < MAX_BOOKINGS) {
        // Remove newline
        line[strcspn(line, "\n")] = 0;
        
        // Parse CSV line
        char *token = strtok(line, ",");
        if(token == NULL) continue;
        
        strcpy(bookings[booking_count].booking_id, token);
        
        token = strtok(NULL, ",");
        if(token) strcpy(bookings[booking_count].guest_id, token);
        
        token = strtok(NULL, ",");
        if(token) bookings[booking_count].room_id = atoi(token);
        
        token = strtok(NULL, ",");
        if(token) strcpy(bookings[booking_count].check_in, token);
        
        token = strtok(NULL, ",");
        if(token) strcpy(bookings[booking_count].check_out, token);
        
        token = strtok(NULL, ",");
        if(token) bookings[booking_count].nights = atoi(token);
        
        token = strtok(NULL, ",");
        if(token) bookings[booking_count].room_charge = atof(token);
        
        token = strtok(NULL, ",");
        if(token) bookings[booking_count].tax = atof(token);
        
        token = strtok(NULL, ",");
        if(token) bookings[booking_count].total_amount = atof(token);
        
        token = strtok(NULL, ",");
        if(token) bookings[booking_count].is_cancelled = atoi(token);
        
        token = strtok(NULL, ",");
        if(token) strcpy(bookings[booking_count].status, token);
        
        booking_count++;
    }
    
    fclose(file);
    printf("DEBUG: Loaded %d bookings from file\n", booking_count);
}

void saveBookings() {
    FILE *file = fopen("bookings.txt", "w");
    if(file == NULL) {
        printf("Error: Cannot save bookings data!\n");
        return;
    }
    
    for(int i = 0; i < booking_count; i++) {
        fprintf(file, "%s,%s,%d,%s,%s,%d,%.2f,%.2f,%.2f,%d,%s\n",
                bookings[i].booking_id,
                bookings[i].guest_id,
                bookings[i].room_id,
                bookings[i].check_in,
                bookings[i].check_out,
                bookings[i].nights,
                bookings[i].room_charge,
                bookings[i].tax,
                bookings[i].total_amount,
                bookings[i].is_cancelled,
                bookings[i].status);
    }
    
    fclose(file);
    printf("DEBUG: Saved %d bookings to file\n", booking_count);
}