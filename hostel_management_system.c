#include <stdio.h>
#include <string.h>

#define MAX 100

// ------ Structures ------
typedef struct {
    char fname[30];
    char lname[30];
    int id;
    char contact[20];
    char nid[20];
    int validYears;
    int seatType; // 1=VIP+AC, 2=VIP No AC, 3=Normal
    int seatBooked; // 1 = booked, 0 = not booked
} Student;

typedef struct {
    char fname[30];
    char lname[30];
    int id;
    char contact[20];
    char nid[20];
    int validYears;
    int seatBooked; // teacher seat booking
} Teacher;

// ------ Global Arrays ------
Student students[MAX];
Teacher teachers[MAX];
int studentCount = 0;
int teacherCount = 0;

int totalSeats = 50;

// ------ Function Declarations ------
void showHostelName();
void addStudent();
void removeStudent();
void addTeacher();
void removeTeacher();
void showTotalSeats();
void bookSeat();
void availableSeats();
void validateByID();
void seatPriceList();
void showStudentSeatList();
void showTeacherSeatList();
void cancelBooking();

// ------ Main ------
int main() {
    int choice;

    while (1) {
        printf("\n\n===== HOSTEL MANAGEMENT SYSTEM =====\n");
        printf("1. Show Hostel Name\n");
        printf("2. Add Student\n");
        printf("3. Remove Student by ID\n");
        printf("4. Add Teacher\n");
        printf("5. Remove Teacher by ID\n");
        printf("6. Total Seats\n");
        printf("7. Book Seat\n");
        printf("8. Available Seats\n");
        printf("9. Validation Check by ID\n");
        printf("10. Seat Price List\n");
        printf("11. Student Seat Filled-Up List\n");
        printf("12. Teacher Seat Filled-Up List\n");
        printf("13. Cancel Booking (Remove booked seat)\n");
        printf("14. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: showHostelName(); break;
            case 2: addStudent(); break;
            case 3: removeStudent(); break;
            case 4: addTeacher(); break;
            case 5: removeTeacher(); break;
            case 6: showTotalSeats(); break;
            case 7: bookSeat(); break;
            case 8: availableSeats(); break;
            case 9: validateByID(); break;
            case 10: seatPriceList(); break;
            case 11: showStudentSeatList(); break;
            case 12: showTeacherSeatList(); break;
            case 13: cancelBooking(); break;
            case 14: return 0;
            default: printf("Invalid choice!\n");
        }
    }

    return 0;
}

// ------ Function Definitions ------
void showHostelName() {
    printf("\n*** Welcome to Green Leaf Hostel ***\n");
}

void addStudent() {
    if (studentCount >= MAX) {
        printf("Student list full!\n");
        return;
    }

    Student s;
    printf("Enter First Name: ");
    scanf("%s", s.fname);
    printf("Enter Last Name: ");
    scanf("%s", s.lname);
    printf("Enter ID number: ");
    scanf("%d", &s.id);
    printf("Enter Contact number: ");
    scanf("%s", s.contact);
    printf("Enter NID number: ");
    scanf("%s", s.nid);
    printf("Enter Validation (years): ");
    scanf("%d", &s.validYears);
    printf("\nSeat Type:\n1. VIP with AC\n2. VIP without AC\n3. Normal\nChoose: ");
    scanf("%d", &s.seatType);

    s.seatBooked = 0; // not booked yet

    students[studentCount++] = s;

    printf("\nStudent added successfully!\n");
}

void removeStudent() {
    int id, found = 0;
    printf("Enter ID to remove: ");
    scanf("%d", &id);

    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == id) {
            found = 1;

            for (int j = i; j < studentCount - 1; j++)
                students[j] = students[j + 1];

            studentCount--;
            printf("Student removed successfully!\n");
            break;
        }
    }

    if (!found)
        printf("Student not found!\n");
}

void addTeacher() {
    if (teacherCount >= MAX) {
        printf("Teacher list full!\n");
        return;
    }

    Teacher t;
    printf("Enter First Name: ");
    scanf("%s", t.fname);
    printf("Enter Last Name: ");
    scanf("%s", t.lname);
    printf("Enter ID number: ");
    scanf("%d", &t.id);
    printf("Enter Contact number: ");
    scanf("%s", t.contact);
    printf("Enter NID number: ");
    scanf("%s", t.nid);
    printf("Enter Validation (years): ");
    scanf("%d", &t.validYears);

    t.seatBooked = 0; // not booked

    teachers[teacherCount++] = t;

    printf("\nTeacher added successfully!\n");
}

void removeTeacher() {
    int id, found = 0;
    printf("Enter Teacher ID to remove: ");
    scanf("%d", &id);

    for (int i = 0; i < teacherCount; i++) {
        if (teachers[i].id == id) {
            found = 1;

            for (int j = i; j < teacherCount - 1; j++)
                teachers[j] = teachers[j + 1];

            teacherCount--;
            printf("Teacher removed successfully!\n");
            break;
        }
    }

    if (!found)
        printf("Teacher not found!\n");
}

void showTotalSeats() {
    printf("\nTotal Seats: %d\n", totalSeats);
}

void bookSeat() {
    int id, found = 0;
    printf("Enter ID to book seat: ");
    scanf("%d", &id);

    // Search Students
    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == id) {
            found = 1;

            if (students[i].seatBooked == 1) {
                printf("Seat already booked for this student!\n");
                return;
            }

            students[i].seatBooked = 1;
            printf("Seat booked successfully for student!\n");
            return;
        }
    }

    // Search Teachers
    for (int i = 0; i < teacherCount; i++) {
        if (teachers[i].id == id) {
            found = 1;

            if (teachers[i].seatBooked == 1) {
                printf("Seat already booked for this teacher!\n");
                return;
            }

            teachers[i].seatBooked = 1;
            printf("Seat booked successfully for teacher!\n");
            return;
        }
    }

    if (!found)
        printf("ID not found!\n");
}

void availableSeats() {
    int booked = 0;

    for (int i = 0; i < studentCount; i++)
        if (students[i].seatBooked == 1)
            booked++;

    for (int i = 0; i < teacherCount; i++)
        if (teachers[i].seatBooked == 1)
            booked++;

    printf("\nAvailable Seats: %d\n", totalSeats - booked);
}

void validateByID() {
    int id, found = 0;
    printf("Enter ID for validation: ");
    scanf("%d", &id);

    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == id) {
            printf("\n--- Student Found ---\n");
            printf("Name: %s %s\n", students[i].fname, students[i].lname);
            printf("ID: %d\n", students[i].id);
            printf("Validation: %d years\n", students[i].validYears);
            printf("Seat Status: %s\n", students[i].seatBooked ? "Booked" : "Not Booked");
            found = 1;
            break;
        }
    }

    for (int i = 0; i < teacherCount; i++) {
        if (teachers[i].id == id) {
            printf("\n--- Teacher Found ---\n");
            printf("Name: %s %s\n", teachers[i].fname, teachers[i].lname);
            printf("ID: %d\n", teachers[i].id);
            printf("Validation: %d years\n", teachers[i].validYears);
            printf("Seat Status: %s\n", teachers[i].seatBooked ? "Booked" : "Not Booked");
            found = 1;
            break;
        }
    }

    if (!found)
        printf("No record found!\n");
}

void seatPriceList() {
    printf("\n--- Seat Price List ---\n");
    printf("1. VIP Room with AC       : 12000 TK per month\n");
    printf("2. VIP Room without AC    : 8000 TK per month\n");
    printf("3. Normal Room            : 5000 TK per month\n");
}

void showStudentSeatList() {
    int count = 0;

    printf("\n--- Student Seat Filled-Up List ---\n");
    for (int i = 0; i < studentCount; i++) {
        if (students[i].seatBooked == 1) {
            printf("Name: %s %s | ID: %d\n", students[i].fname, students[i].lname, students[i].id);
            count++;
        }
    }

    printf("\nTotal Students with seats: %d\n", count);
}

void showTeacherSeatList() {
    int count = 0;

    printf("\n--- Teacher Seat Filled-Up List ---\n");
    for (int i = 0; i < teacherCount; i++) {
        if (teachers[i].seatBooked == 1) {
            printf("Name: %s %s | ID: %d\n", teachers[i].fname, teachers[i].lname, teachers[i].id);
            count++;
        }
    }

    printf("\nTotal Teachers with seats: %d\n", count);
}

void cancelBooking() {
    int id, found = 0;
    printf("Enter ID to cancel booking: ");
    scanf("%d", &id);

    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == id) {
            found = 1;

            if (students[i].seatBooked == 0) {
                printf("Seat not booked for this student!\n");
                return;
            }

            students[i].seatBooked = 0;
            printf("Seat booking cancelled for student!\n");
            return;
        }
    }

    for (int i = 0; i < teacherCount; i++) {
        if (teachers[i].id == id) {
            found = 1;

            if (teachers[i].seatBooked == 0) {
                printf("Seat not booked for this teacher!\n");
                return;
            }

            teachers[i].seatBooked = 0;
            printf("Seat booking cancelled for teacher!\n");
            return;
        }
    }

    if (!found)
        printf("ID not found!\n");
}
