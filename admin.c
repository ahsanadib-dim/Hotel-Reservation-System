#include "hotel.h"

void adminMenu() {
    int choice;
    
    do {
        clearScreen();
        printHeader("ADMINISTRATION PANEL");
        
        printf("1. View All Rooms\n");
        printf("2. Add New Room\n");
        printf("3. Update Room Details\n");
        printf("4. Delete Room\n");
        printf("5. View All Bookings\n");
        printf("6. View Guest Records\n");
        printf("7. Apply Dynamic Pricing\n");
        printf("8. Generate Reports\n");
        printf("9. Logout\n");
        printf("Enter your choice: ");
        
        if(scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            while(getchar() != '\n');
            continue;
        }
        while(getchar() != '\n');
        
        switch(choice) {
            case 1: viewAllRooms(); break;
            case 2: addRoom(); break;
            case 3: updateRoom(); break;
            case 4: deleteRoom(); break;
            case 5: viewAllBookings(); break;
            case 6: viewGuestRecords(); break;
            case 7: applyDynamicPricing(); break;
            case 8: generateReport(); break;
            case 9: logout(); return;
            default: 
                printf("Invalid choice!\n");
                printf("Press Enter to continue...");
                getchar();
        }
    } while(1);
}

void addRoom() {
    Room new_room;
    
    clearScreen();
    printHeader("ADD NEW ROOM");
    
    printf("Enter Room ID: ");
    if(scanf("%d", &new_room.room_id) != 1) {
        printf("Invalid input!\n");
        while(getchar() != '\n');
        return;
    }
    while(getchar() != '\n');
    
    // Check if room exists
    for(int i = 0; i < room_count; i++) {
        if(rooms[i].room_id == new_room.room_id) {
            printf("Room ID %d already exists!\n", new_room.room_id);
            printf("Press Enter to continue...");
            getchar();
            return;
        }
    }
    
    printf("Enter room type (Single/Double/Suite): ");
    fgets(new_room.type, 20, stdin);
    new_room.type[strcspn(new_room.type, "\n")] = 0;
    
    printf("Enter price per night: ");
    if(scanf("%f", &new_room.price) != 1) {
        printf("Invalid price!\n");
        while(getchar() != '\n');
        return;
    }
    while(getchar() != '\n');
    
    new_room.is_available = 1;
    strcpy(new_room.booked_by, "");
    strcpy(new_room.check_in, "");
    strcpy(new_room.check_out, "");
    
    if(room_count < MAX_ROOMS) {
        rooms[room_count] = new_room;
        room_count++;
        saveRooms();
        
        printf("\n=== Room Added Successfully! ===\n");
        printf("Room ID: %d\n", new_room.room_id);
        printf("Type: %s\n", new_room.type);
        printf("Price: $%.2f per night\n", new_room.price);
    } else {
        printf("\nMaximum room limit reached!\n");
    }
    
    printf("Press Enter to continue...");
    getchar();
}

void viewAllRooms() {
    clearScreen();
    printHeader("ALL ROOMS");
    
    printf("Total Rooms: %d\n\n", room_count);
    
    if(room_count == 0) {
        printf("No rooms available. Add rooms first.\n");
    } else {
        printf("%-10s %-15s %-15s %-15s %-15s\n", 
               "Room ID", "Type", "Price/Night", "Status", "Booked By");
        printf("----------------------------------------------------------------\n");
        
        for(int i = 0; i < room_count; i++) {
            printf("%-10d %-15s $%-14.2f %-15s %-15s\n",
                   rooms[i].room_id,
                   rooms[i].type,
                   rooms[i].price,
                   rooms[i].is_available ? "Available" : "Booked",
                   rooms[i].is_available ? "-" : rooms[i].booked_by);
        }
        
        // Statistics
        int available = 0;
        for(int i = 0; i < room_count; i++) {
            if(rooms[i].is_available) available++;
        }
        printf("\nAvailable: %d | Booked: %d\n", available, room_count - available);
    }
    
    printf("\nPress Enter to continue...");
    getchar();
}

void updateRoom() {
    clearScreen();
    printHeader("UPDATE ROOM");
    
    if(room_count == 0) {
        printf("No rooms to update. Add rooms first.\n");
        printf("Press Enter to continue...");
        getchar();
        return;
    }
    
    viewAllRooms();
    
    printf("\nEnter Room ID to update: ");
    int room_id;
    if(scanf("%d", &room_id) != 1) {
        printf("Invalid input!\n");
        while(getchar() != '\n');
        return;
    }
    while(getchar() != '\n');
    
    int found = -1;
    for(int i = 0; i < room_count; i++) {
        if(rooms[i].room_id == room_id) {
            found = i;
            break;
        }
    }
    
    if(found == -1) {
        printf("Room ID %d not found!\n", room_id);
        printf("Press Enter to continue...");
        getchar();
        return;
    }
    
    printf("\nCurrent details of Room %d:\n", room_id);
    printf("Type: %s\n", rooms[found].type);
    printf("Price: $%.2f\n", rooms[found].price);
    printf("Status: %s\n", rooms[found].is_available ? "Available" : "Booked");
    
    printf("\nWhat would you like to update?\n");
    printf("1. Room Type\n");
    printf("2. Price\n");
    printf("3. Both\n");
    printf("Enter choice: ");
    
    int choice;
    if(scanf("%d", &choice) != 1) {
        printf("Invalid input!\n");
        while(getchar() != '\n');
        return;
    }
    while(getchar() != '\n');
    
    switch(choice) {
        case 1:
            printf("Enter new room type: ");
            fgets(rooms[found].type, 20, stdin);
            rooms[found].type[strcspn(rooms[found].type, "\n")] = 0;
            break;
        case 2:
            printf("Enter new price: ");
            scanf("%f", &rooms[found].price);
            while(getchar() != '\n');
            break;
        case 3:
            printf("Enter new room type: ");
            fgets(rooms[found].type, 20, stdin);
            rooms[found].type[strcspn(rooms[found].type, "\n")] = 0;
            
            printf("Enter new price: ");
            scanf("%f", &rooms[found].price);
            while(getchar() != '\n');
            break;
        default:
            printf("Invalid choice!\n");
            printf("Press Enter to continue...");
            getchar();
            return;
    }
    
    saveRooms();
    printf("\n=== Room Updated Successfully! ===\n");
    printf("Press Enter to continue...");
    getchar();
}

void deleteRoom() {
    clearScreen();
    printHeader("DELETE ROOM");
    
    if(room_count == 0) {
        printf("No rooms to delete. Add rooms first.\n");
        printf("Press Enter to continue...");
        getchar();
        return;
    }
    
    viewAllRooms();
    
    printf("\nEnter Room ID to delete: ");
    int room_id;
    if(scanf("%d", &room_id) != 1) {
        printf("Invalid input!\n");
        while(getchar() != '\n');
        return;
    }
    while(getchar() != '\n');
    
    int found = -1;
    for(int i = 0; i < room_count; i++) {
        if(rooms[i].room_id == room_id) {
            found = i;
            break;
        }
    }
    
    if(found == -1) {
        printf("Room ID %d not found!\n", room_id);
        printf("Press Enter to continue...");
        getchar();
        return;
    }
    
    if(!rooms[found].is_available) {
        printf("Cannot delete! Room %d is currently booked.\n", room_id);
        printf("Press Enter to continue...");
        getchar();
        return;
    }
    
    printf("\nAre you sure you want to delete Room %d? (y/n): ", room_id);
    char confirm;
    scanf("%c", &confirm);
    while(getchar() != '\n');
    
    if(confirm == 'y' || confirm == 'Y') {
        // Shift array
        for(int i = found; i < room_count - 1; i++) {
            rooms[i] = rooms[i + 1];
        }
        room_count--;
        
        saveRooms();
        printf("\n=== Room Deleted Successfully! ===\n");
    } else {
        printf("\nDeletion cancelled.\n");
    }
    
    printf("Press Enter to continue...");
    getchar();
}

void viewAllBookings() {
    clearScreen();
    printHeader("ALL BOOKINGS");
    
    printf("Total Bookings: %d\n\n", booking_count);
    
    if(booking_count == 0) {
        printf("No bookings found.\n");
        printf("Tip: Make some reservations as a guest first.\n");
    } else {
        printf("%-12s %-10s %-10s %-12s %-12s %-8s %-10s %-12s\n",
               "Booking ID", "Guest ID", "Room", "Check-in", "Check-out", "Nights", 
               "Amount", "Status");
        printf("---------------------------------------------------------------------------\n");
        
        for(int i = 0; i < booking_count; i++) {
            printf("%-12s %-10s %-10d %-12s %-12s %-8d $%-9.2f %-12s\n",
                   bookings[i].booking_id,
                   bookings[i].guest_id,
                   bookings[i].room_id,
                   bookings[i].check_in,
                   bookings[i].check_out,
                   bookings[i].nights,
                   bookings[i].total_amount,
                   bookings[i].status);
        }
        
        // Statistics
        printf("\n=== BOOKING STATISTICS ===\n");
        int confirmed = 0, cancelled = 0, checked_out = 0;
        float total_revenue = 0;
        
        for(int i = 0; i < booking_count; i++) {
            if(strcmp(bookings[i].status, "Confirmed") == 0) confirmed++;
            else if(strcmp(bookings[i].status, "Cancelled") == 0) cancelled++;
            else if(strcmp(bookings[i].status, "Checked-out") == 0) {
                checked_out++;
                total_revenue += bookings[i].total_amount;
            }
        }
        
        printf("Confirmed: %d\n", confirmed);
        printf("Cancelled: %d (%.1f%%)\n", cancelled,
               booking_count > 0 ? (float)cancelled/booking_count*100 : 0);
        printf("Checked-out: %d\n", checked_out);
        printf("Total Revenue: $%.2f\n", total_revenue);
        
        if(checked_out > 0) {
            printf("Average Booking Value: $%.2f\n", total_revenue/checked_out);
        }
    }
    
    printf("\nPress Enter to continue...");
    getchar();
}

void viewGuestRecords() {
    clearScreen();
    printHeader("GUEST RECORDS");
    
    printf("Total Guests: %d\n\n", guest_count);
    
    if(guest_count == 0) {
        printf("No guests registered yet.\n");
        printf("Tip: Register some guests first.\n");
    } else {
        printf("%-10s %-20s %-25s %-15s\n", 
               "Guest ID", "Name", "Email", "Phone");
        printf("--------------------------------------------------------------\n");
        
        for(int i = 0; i < guest_count; i++) {
            printf("%-10s %-20s %-25s %-15s\n",
                   guests[i].guest_id,
                   guests[i].name,
                   guests[i].email,
                   guests[i].phone);
        }
        
        // Statistics
        printf("\n=== GUEST STATISTICS ===\n");
        printf("Total Registered Guests: %d\n", guest_count);
        
        // Count guests with bookings
        int guests_with_bookings = 0;
        for(int i = 0; i < guest_count; i++) {
            int has_booking = 0;
            for(int j = 0; j < booking_count; j++) {
                if(strcmp(guests[i].guest_id, bookings[j].guest_id) == 0) {
                    has_booking = 1;
                    break;
                }
            }
            if(has_booking) guests_with_bookings++;
        }
        
        printf("Guests with bookings: %d (%.1f%%)\n", guests_with_bookings,
               guest_count > 0 ? (float)guests_with_bookings/guest_count*100 : 0);
        printf("Guests without bookings: %d (%.1f%%)\n", 
               guest_count - guests_with_bookings,
               guest_count > 0 ? (float)(guest_count - guests_with_bookings)/guest_count*100 : 0);
    }
    
    printf("\nPress Enter to continue...");
    getchar();
}

void applyDynamicPricing() {
    clearScreen();
    printHeader("APPLY DYNAMIC PRICING");
    
    if(room_count == 0) {
        printf("No rooms available. Add rooms first.\n");
        printf("Press Enter to continue...");
        getchar();
        return;
    }
    
    printf("Current Room Prices:\n");
    printf("--------------------------------\n");
    for(int i = 0; i < room_count; i++) {
        printf("%d. Room %d (%s): $%.2f per night\n", 
               i+1, rooms[i].room_id, rooms[i].type, rooms[i].price);
    }
    printf("--------------------------------\n");
    
    printf("\nEnter Room ID to adjust price: ");
    int room_id;
    if(scanf("%d", &room_id) != 1) {
        printf("Invalid input!\n");
        while(getchar() != '\n');
        return;
    }
    while(getchar() != '\n');
    
    int found = -1;
    for(int i = 0; i < room_count; i++) {
        if(rooms[i].room_id == room_id) {
            found = i;
            break;
        }
    }
    
    if(found == -1) {
        printf("Room ID %d not found!\n", room_id);
        printf("Press Enter to continue...");
        getchar();
        return;
    }
    
    printf("\nRoom %d: %s\n", rooms[found].room_id, rooms[found].type);
    printf("Current price: $%.2f per night\n\n", rooms[found].price);
    
    printf("Select pricing adjustment:\n");
    printf("1. Set specific price\n");
    printf("2. Increase by percentage\n");
    printf("3. Decrease by percentage\n");
    printf("4. Set seasonal rate\n");
    printf("Enter choice: ");
    
    int choice;
    if(scanf("%d", &choice) != 1) {
        printf("Invalid input!\n");
        while(getchar() != '\n');
        return;
    }
    while(getchar() != '\n');
    
    float old_price = rooms[found].price;
    
    switch(choice) {
        case 1: {
            printf("Enter new price: $");
            scanf("%f", &rooms[found].price);
            while(getchar() != '\n');
            break;
        }
        case 2: {
            printf("Enter percentage increase (e.g., 10 for 10%%): ");
            float percentage;
            scanf("%f", &percentage);
            while(getchar() != '\n');
            rooms[found].price *= (1 + percentage/100.0);
            break;
        }
        case 3: {
            printf("Enter percentage decrease (e.g., 10 for 10%%): ");
            float percentage;
            scanf("%f", &percentage);
            while(getchar() != '\n');
            rooms[found].price *= (1 - percentage/100.0);
            break;
        }
        case 4: {
            printf("\nSelect season:\n");
            printf("1. Peak Season (+50%%)\n");
            printf("2. Off Season (-30%%)\n");
            printf("3. Holiday Season (+100%%)\n");
            printf("4. Weekend Rate (+25%%)\n");
            printf("Enter choice: ");
            int season;
            scanf("%d", &season);
            while(getchar() != '\n');
            
            switch(season) {
                case 1: rooms[found].price *= 1.5; break;
                case 2: rooms[found].price *= 0.7; break;
                case 3: rooms[found].price *= 2.0; break;
                case 4: rooms[found].price *= 1.25; break;
                default: 
                    printf("Invalid season choice. Price unchanged.\n");
                    printf("Press Enter to continue...");
                    getchar();
                    return;
            }
            break;
        }
        default:
            printf("Invalid choice! Price unchanged.\n");
            printf("Press Enter to continue...");
            getchar();
            return;
    }
    
    saveRooms();
    
    printf("\n=== Price Updated Successfully! ===\n");
    printf("Old price: $%.2f\n", old_price);
    printf("New price: $%.2f\n", rooms[found].price);
    printf("Change: $%.2f (%.1f%%)\n", 
           rooms[found].price - old_price,
           ((rooms[found].price - old_price) / old_price) * 100);
    
    printf("\nPress Enter to continue...");
    getchar();
}

void generateReport() {
    clearScreen();
    printHeader("SYSTEM REPORT");
    
    printf("=== HOTEL MANAGEMENT SYSTEM REPORT ===\n");
    printf("Report generated on: %s\n", __DATE__);
    printf("======================================\n\n");
    
    // Guest Statistics
    printf("=== GUEST STATISTICS ===\n");
    printf("Total Registered Guests: %d\n\n", guest_count);
    
    // Room Statistics
    printf("=== ROOM STATISTICS ===\n");
    printf("Total Rooms: %d\n", room_count);
    
    if(room_count > 0) {
        int available = 0, booked = 0;
        int single = 0, double_r = 0, suite = 0;
        
        for(int i = 0; i < room_count; i++) {
            if(rooms[i].is_available) available++;
            else booked++;
            
            if(strcmp(rooms[i].type, "Single") == 0) single++;
            else if(strcmp(rooms[i].type, "Double") == 0) double_r++;
            else if(strcmp(rooms[i].type, "Suite") == 0) suite++;
        }
        
        printf("Available Rooms: %d (%.1f%%)\n", available, 
               (float)available/room_count*100);
        printf("Booked Rooms: %d (%.1f%%)\n", booked,
               (float)booked/room_count*100);
        
        printf("\nRoom Type Distribution:\n");
        printf("Single Rooms: %d (%.1f%%)\n", single,
               (float)single/room_count*100);
        printf("Double Rooms: %d (%.1f%%)\n", double_r,
               (float)double_r/room_count*100);
        printf("Suite Rooms: %d (%.1f%%)\n", suite,
               (float)suite/room_count*100);
    }
    
    // Booking Statistics
    printf("\n=== BOOKING STATISTICS ===\n");
    printf("Total Bookings: %d\n", booking_count);
    
    if(booking_count > 0) {
        int confirmed = 0, cancelled = 0, checked_out = 0;
        float total_revenue = 0;
        
        for(int i = 0; i < booking_count; i++) {
            if(strcmp(bookings[i].status, "Confirmed") == 0) confirmed++;
            else if(strcmp(bookings[i].status, "Cancelled") == 0) cancelled++;
            else if(strcmp(bookings[i].status, "Checked-out") == 0) {
                checked_out++;
                total_revenue += bookings[i].total_amount;
            }
        }
        
        printf("Confirmed Bookings: %d (%.1f%%)\n", confirmed,
               (float)confirmed/booking_count*100);
        printf("Cancelled Bookings: %d (%.1f%%)\n", cancelled,
               (float)cancelled/booking_count*100);
        printf("Checked-out Bookings: %d (%.1f%%)\n", checked_out,
               (float)checked_out/booking_count*100);
        
        if(checked_out > 0) {
            printf("Total Revenue: $%.2f\n", total_revenue);
            printf("Average Booking Value: $%.2f\n", total_revenue/checked_out);
            printf("Estimated Tax Collected: $%.2f\n", total_revenue * 0.15);
            printf("Net Revenue: $%.2f\n", total_revenue * 0.85);
        }
        
        // Popular room types
        printf("\n=== POPULAR ROOM TYPES ===\n");
        int single_bookings = 0, double_bookings = 0, suite_bookings = 0;
        
        for(int i = 0; i < booking_count; i++) {
            for(int j = 0; j < room_count; j++) {
                if(rooms[j].room_id == bookings[i].room_id) {
                    if(strcmp(rooms[j].type, "Single") == 0) single_bookings++;
                    else if(strcmp(rooms[j].type, "Double") == 0) double_bookings++;
                    else if(strcmp(rooms[j].type, "Suite") == 0) suite_bookings++;
                    break;
                }
            }
        }
        
        int total = single_bookings + double_bookings + suite_bookings;
        if(total > 0) {
            printf("Single Room Bookings: %d (%.1f%%)\n", single_bookings,
                   (float)single_bookings/total*100);
            printf("Double Room Bookings: %d (%.1f%%)\n", double_bookings,
                   (float)double_bookings/total*100);
            printf("Suite Bookings: %d (%.1f%%)\n", suite_bookings,
                   (float)suite_bookings/total*100);
        }
    }
    
    printf("\n=== SYSTEM STATUS ===\n");
    printf("Data files: \n");
    printf("- guests.txt: %s\n", guest_count > 0 ? "✓ Has data" : "✗ Empty");
    printf("- rooms.txt: %s\n", room_count > 0 ? "✓ Has data" : "✗ Empty");
    printf("- bookings.txt: %s\n", booking_count > 0 ? "✓ Has data" : "✗ Empty");
    
    printf("\n=== RECOMMENDATIONS ===\n");
    if(guest_count == 0) {
        printf("1. Register more guests to increase bookings\n");
    }
    if(room_count < 10) {
        printf("2. Consider adding more rooms for variety\n");
    }
    if(booking_count > 0) {
        printf("3. Analyze booking patterns for marketing\n");
    }
    
    printf("\n=== END OF REPORT ===\n");
    printf("\nPress Enter to continue...");
    getchar();
}