#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    int roll;
    char name[50];
    float marks;
};

// Function declarations
void addStudent();
void displayStudents();
void searchStudent();
void averageMarks();
void updateStudent();

int main() {
    int choice;

    while (1) {
        printf("\n--- Student Monitoring System ---\n");
        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Search Student\n");
        printf("4. Average Marks\n");
        printf("5. Update Student\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: averageMarks(); break;
            case 5: updateStudent(); break;
            case 6: exit(0);
            default: printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}

// Add new student to file
void addStudent() {
    FILE *fp = fopen("students.txt", "ab");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return;
    }

    struct Student s;

    printf("Enter Roll Number: ");
    scanf("%d", &s.roll);
    printf("Enter Name: ");
    scanf(" %[^\n]", s.name);  // To accept spaces in name
    printf("Enter Marks: ");
    scanf("%f", &s.marks);

    fwrite(&s, sizeof(struct Student), 1, fp);
    fclose(fp);

    printf("Student added successfully!\n");
}

// Display all students
void displayStudents() {
    FILE *fp = fopen("students.txt", "rb");
    if (fp == NULL) {
        printf("No student records found.\n");
        return;
    }

    struct Student s;
    printf("\n-- Student Records --\n");

    while (fread(&s, sizeof(struct Student), 1, fp)) {
        printf("Roll: %d\tName: %s\tMarks: %.2f\n", s.roll, s.name, s.marks);
    }

    fclose(fp);
}

// Search for a student by roll number
void searchStudent() {
    FILE *fp = fopen("students.txt", "rb");
    if (fp == NULL) {
        printf("No student records found.\n");
        return;
    }

    struct Student s;
    int roll, found = 0;

    printf("Enter Roll Number to search: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(struct Student), 1, fp)) {
        if (s.roll == roll) {
            printf("Student Found:\n");
            printf("Roll: %d\tName: %s\tMarks: %.2f\n", s.roll, s.name, s.marks);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Student with Roll Number %d not found.\n", roll);

    fclose(fp);
}

// Calculate average marks
void averageMarks() {
    FILE *fp = fopen("students.txt", "rb");
    if (fp == NULL) {
        printf("No student records found.\n");
        return;
    }

    struct Student s;
    int count = 0;
    float total = 0.0;

    while (fread(&s, sizeof(struct Student), 1, fp)) {
        total += s.marks;
        count++;
    }

    fclose(fp);

    if (count == 0)
        printf("No records to calculate average.\n");
    else
        printf("Average Marks of %d Students: %.2f\n", count, total / count);
}

// Update student record by roll number
void updateStudent() {
    FILE *fp = fopen("students.txt", "r+b");
    if (fp == NULL) {
        printf("No student records found.\n");
        return;
    }

    struct Student s;
    int roll, found = 0;
    long pos;

    printf("Enter Roll Number of student to update: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(struct Student), 1, fp)) {
        if (s.roll == roll) {
            found = 1;
            pos = ftell(fp) - sizeof(struct Student);

            printf("Current Data:\n");
            printf("Name: %s\tMarks: %.2f\n", s.name, s.marks);

            printf("Enter New Name: ");
            scanf(" %[^\n]", s.name);
            printf("Enter New Marks: ");
            scanf("%f", &s.marks);

            fseek(fp, pos, SEEK_SET);
            fwrite(&s, sizeof(struct Student), 1, fp);
            printf("Student record updated successfully!\n");
            break;
        }
    }

    if (!found)
        printf("Student with Roll Number %d not found.\n", roll);

    fclose(fp);
}