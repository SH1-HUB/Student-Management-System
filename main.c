#include <stdio.h>
#include <string.h>

struct Student {
    int id;
    char name[50];
    float cgpa;
};

void addStudent(struct Student s[], int *n) {
    printf("Enter ID: ");
    scanf("%d", &s[*n].id);

    printf("Enter Name: ");
    scanf(" %[^\n]", s[*n].name);

    printf("Enter CGPA: ");
    scanf("%f", &s[*n].cgpa);

    (*n)++;
    printf("Student added.\n");
}

void showStudents(struct Student s[], int n) {
    if (n == 0) {
        printf("No students found.\n");
        return;
    }

    for (int i = 0; i < n; i++) {
        printf("\nID: %d\nName: %s\nCGPA: %.2f\n", s[i].id, s[i].name, s[i].cgpa);
    }
}

void searchStudent(struct Student s[], int n) {
    int id;
    printf("Enter ID to search: ");
    scanf("%d", &id);

    for (int i = 0; i < n; i++) {
        if (s[i].id == id) {
            printf("\nFound:\nID: %d\nName: %s\nCGPA: %.2f\n", s[i].id, s[i].name, s[i].cgpa);
            return;
        }
    }
    printf("Student not found.\n");
}

void saveToFile(struct Student s[], int n) {
    FILE *f = fopen("students.txt", "w");
    for (int i = 0; i < n; i++) {
        fprintf(f, "%d,%s,%.2f\n", s[i].id, s[i].name, s[i].cgpa);
    }
    fclose(f);
    printf("Saved to file.\n");
}

int loadFromFile(struct Student s[]) {
    FILE *f = fopen("students.txt", "r");
    if (!f) return 0;

    int n = 0;
    while (fscanf(f, "%d,%[^,],%f\n", &s[n].id, s[n].name, &s[n].cgpa) != EOF) {
        n++;
    }

    fclose(f);
    return n;
}

int main() {
    struct Student students[100];
    int count = loadFromFile(students);

    int choice;

    while (1) {
        printf("\n1. Add Student\n2. Show Students\n3. Search Student\n4. Save & Exit\n");
        printf("Choose: ");
        scanf("%d", &choice);

        if (choice == 1) addStudent(students, &count);
        else if (choice == 2) showStudents(students, count);
        else if (choice == 3) searchStudent(students, count);
        else if (choice == 4) {
            saveToFile(students, count);
            break;
        }
        else printf("Invalid choice.\n");
    }

    return 0;
}
