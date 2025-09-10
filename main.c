#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A constant for the maximum number of students
#define MAX_STUDENTS 100

// Define the Student structure
typedef struct {
    int id;
    char name[50];
    float gpa;
} Student;

// Global array to store student records
Student students[MAX_STUDENTS];
int student_count = 0; // Tracks the number of students currently in the system

// Function prototypes
void add_student();
void view_students();
void delete_student();
void search_student();

// Main function - the entry point of the program
int main() {
    int choice;

    // Main program loop
    while (1) {
        // Display the menu
        printf("\n--- Student Record Management System ---\n");
        printf("1. Add Student\n");
        printf("2. View All Students\n");
        printf("3. Delete Student\n");
        printf("4. Search Student by ID\n");
        printf("5. Exit\n");
        printf("----------------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        // Consume the newline character left in the buffer by scanf()
        // This is a common practice to prevent issues with subsequent scanf() or fgets() calls
        fflush(stdin);

        // Process the user's choice
        switch (choice) {
            case 1:
                add_student();
                break;
            case 2:
                view_students();
                break;
            case 3:
                delete_student();
                break;
            case 4:
                search_student();
                break;
            case 5:
                printf("Exiting program. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}

// Function to add a new student
void add_student() {
    // Check if the student array is full
    if (student_count >= MAX_STUDENTS) {
        printf("Error: Maximum student limit reached.\n");
        return;
    }

    // Prompt for and read student details
    printf("\n--- Add New Student ---\n");
    printf("Enter Student ID: ");
    scanf("%d", &students[student_count].id);
    fflush(stdin);

    printf("Enter Student Name: ");
    fgets(students[student_count].name, sizeof(students[student_count].name), stdin);
    // Remove the newline character added by fgets()
    students[student_count].name[strcspn(students[student_count].name, "\n")] = 0;

    printf("Enter Student GPA: ");
    scanf("%f", &students[student_count].gpa);
    fflush(stdin);

    // Increment the student count
    student_count++;
    printf("Student added successfully!\n");
}

// Function to view all student records
void view_students() {
    // Check if there are any students to display
    if (student_count == 0) {
        printf("\nNo students to display.\n");
        return;
    }

    // Print a header for the student list
    printf("\n--- Student List ---\n");
    printf("%-5s %-20s %-10s\n", "ID", "Name", "GPA");
    printf("--------------------------------------\n");

    // Loop through the array and print each student's details
    for (int i = 0; i < student_count; i++) {
        printf("%-5d %-20s %.2f\n", students[i].id, students[i].name, students[i].gpa);
    }
    printf("--------------------------------------\n");
}

// Function to delete a student record by ID
void delete_student() {
    int id_to_delete;
    int found = 0; // Flag to check if the student was found
    
    // Check if there are any students to delete
    if (student_count == 0) {
        printf("\nNo students to delete.\n");
        return;
    }

    printf("\n--- Delete Student ---\n");
    printf("Enter Student ID to delete: ");
    scanf("%d", &id_to_delete);
    fflush(stdin);

    // Find the student with the matching ID
    for (int i = 0; i < student_count; i++) {
        if (students[i].id == id_to_delete) {
            found = 1;
            // Shift all subsequent students back by one position
            for (int j = i; j < student_count - 1; j++) {
                students[j] = students[j+1];
            }
            student_count--; // Decrement the student count
            printf("Student with ID %d deleted successfully.\n", id_to_delete);
            break;
        }
    }

    // If the loop completes and the student was not found
    if (!found) {
        printf("Error: Student with ID %d not found.\n", id_to_delete);
    }
}

// Function to search for a student by ID
void search_student() {
    int id_to_search;
    int found = 0;

    // Check if there are any students to search
    if (student_count == 0) {
        printf("\nNo students to search.\n");
        return;
    }

    printf("\n--- Search Student ---\n");
    printf("Enter Student ID to search: ");
    scanf("%d", &id_to_search);
    fflush(stdin);

    // Loop through all students to find a match
    for (int i = 0; i < student_count; i++) {
        if (students[i].id == id_to_search) {
            found = 1;
            printf("\nStudent Found:\n");
            printf("ID: %d\n", students[i].id);
            printf("Name: %s\n", students[i].name);
            printf("GPA: %.2f\n", students[i].gpa);
            break; // Exit the loop once the student is found
        }
    }

    // If the student was not found
    if (!found) {
        printf("Error: Student with ID %d not found.\n", id_to_search);
    }
}
