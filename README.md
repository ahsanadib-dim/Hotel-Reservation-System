# Hotel Reservation Management System

##  Project Overview
A complete hotel management system built in C for the Software Development Capstone Project.

## 👥 Team Members
1. **Ahsan Habib Adib** (Team Leader) - ID: 251-35-528
2. **Asif Ahmed** - ID: 251-35-552
3. **Tasfe Alam** - ID: 251-35-407

**Batch:** 44  
**Section:** K1  
**Course:** SE 133 - Software Development Capstone Project  
**Instructor:** Khalid Masum  
**Group:** Team 04

##  Features

### Guest Features:
- User registration and authentication
- Search available rooms by date
- Make reservations
- View booking history
- Cancel bookings
- Check-out with invoice generation

### Admin Features:
- Full room management (Add/Update/Delete)
- View all bookings and guest records
- Apply dynamic pricing strategies
- Generate comprehensive system reports
- Monitor occupancy and revenue

##  Technical Implementation

### Files Structure:

Hotel-Reservation-System:
- hotel.h " Header file with declarations "
- main.c " Main program flow "
- auth.c " Authentication module "
- guest.c " Guest functionality "
- admin.c " Admin functionality "
- utils.c " Utility functions "
- file_ops.c " File operations "
- Makefile " Build configuration "
- README.md " This file "
- guests.txt " Guest data (auto-generated) "
- rooms.txt " Room data (auto-generated) "
- bookings.txt " Booking data (auto-generated) "

##  Testing

Comprehensive test cases have been documented and executed.  
See [test_cases.txt](test_cases.txt) for detailed test results.

### Test Coverage:
-  Authentication (Guest & Admin)
-  Room Management (CRUD operations)
-  Booking Workflow (Search → Book → Cancel)
-  Billing & Invoicing
-  Admin Reporting
-  Data Persistence
-  Error Handling

All 16 functional requirements have been successfully tested and verified.


##  Compilation & Execution

### Using GCC:
```bash
gcc main.c auth.c guest.c admin.c utils.c file_ops.c -o hotel_system

