#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 200
#define NAME_LEN 60
#define FILE_NAME "students.csv"

typedef struct {
    int id;
    char name[NAME_LEN];
    float marks;
} Student;

static Student students[MAX_STUDENTS];
static int count = 0;

void trim_newline(char *text) {
    text[strcspn(text, "\n")] = '\0';
}

int find_index(int id) {
    for (int i = 0; i < count; i++) {
        if (students[i].id == id) return i;
    }
    return -1;
}

void load_records(void) {
    FILE *file = fopen(FILE_NAME, "r");
    if (!file) return;
    char line[160];
    while (fgets(line, sizeof line, file) && count < MAX_STUDENTS) {
        Student item;
        if (sscanf(line, "%d,%59[^,],%f", &item.id, item.name, &item.marks) == 3) {
            students[count++] = item;
        }
    }
    fclose(file);
}

int save_records(void) {
    FILE *file = fopen(FILE_NAME, "w");
    if (!file) {
        perror("Could not save records");
        return 0;
    }
    for (int i = 0; i < count; i++) {
        fprintf(file, "%d,%s,%.2f\n", students[i].id, students[i].name, students[i].marks);
    }
    fclose(file);
    return 1;
}

void list_students(void) {
    if (count == 0) {
        puts("\nNo student records yet.");
        return;
    }
    printf("\n%-8s %-30s %s\n", "ID", "NAME", "MARKS");
    puts("----------------------------------------------------");
    for (int i = 0; i < count; i++) {
        printf("%-8d %-30s %.2f\n", students[i].id, students[i].name, students[i].marks);
    }
}

void add_student(void) {
    Student item;
    if (count >= MAX_STUDENTS) {
        puts("Record limit reached.");
        return;
    }
    printf("Student ID: ");
    if (scanf("%d", &item.id) != 1) { puts("Invalid ID."); while (getchar() != '\n'); return; }
    while (getchar() != '\n');
    if (find_index(item.id) >= 0) { puts("That ID already exists."); return; }
    printf("Student name: ");
    if (!fgets(item.name, sizeof item.name, stdin)) return;
    trim_newline(item.name);
    if (strlen(item.name) == 0 || strchr(item.name, ',')) { puts("Name must be non-empty and cannot contain commas."); return; }
    printf("Marks (0-100): ");
    if (scanf("%f", &item.marks) != 1 || item.marks < 0 || item.marks > 100) {
        puts("Enter a valid mark between 0 and 100.");
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');
    students[count++] = item;
    if (save_records()) puts("Student added.");
}

void search_student(void) {
    int id;
    printf("Enter student ID: ");
    if (scanf("%d", &id) != 1) { puts("Invalid ID."); while (getchar() != '\n'); return; }
    while (getchar() != '\n');
    int index = find_index(id);
    if (index < 0) puts("Student not found.");
    else printf("Found: %d | %s | %.2f marks\n", students[index].id, students[index].name, students[index].marks);
}

void update_student(void) {
    int id;
    printf("Enter ID to update: ");
    if (scanf("%d", &id) != 1) { puts("Invalid ID."); while (getchar() != '\n'); return; }
    while (getchar() != '\n');
    int index = find_index(id);
    if (index < 0) { puts("Student not found."); return; }
    printf("New name (current: %s): ", students[index].name);
    char name[NAME_LEN];
    if (!fgets(name, sizeof name, stdin)) return;
    trim_newline(name);
    if (strlen(name) > 0 && !strchr(name, ',')) strcpy(students[index].name, name);
    printf("New marks (0-100): ");
    float marks;
    if (scanf("%f", &marks) != 1 || marks < 0 || marks > 100) {
        puts("Invalid marks; update cancelled.");
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');
    students[index].marks = marks;
    if (save_records()) puts("Student updated.");
}

void delete_student(void) {
    int id;
    printf("Enter ID to delete: ");
    if (scanf("%d", &id) != 1) { puts("Invalid ID."); while (getchar() != '\n'); return; }
    while (getchar() != '\n');
    int index = find_index(id);
    if (index < 0) { puts("Student not found."); return; }
    for (int i = index; i < count - 1; i++) students[i] = students[i + 1];
    count--;
    if (save_records()) puts("Student deleted.");
}

int main(void) {
    load_records();
    int choice;
    do {
        puts("\n=== STUDENT RECORD MANAGER ===");
        puts("1. Add student\n2. List students\n3. Search student\n4. Update student\n5. Delete student\n0. Exit");
        printf("Choose an option: ");
        if (scanf("%d", &choice) != 1) {
            puts("Please enter a number.");
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n');
        switch (choice) {
            case 1: add_student(); break;
            case 2: list_students(); break;
            case 3: search_student(); break;
            case 4: update_student(); break;
            case 5: delete_student(); break;
            case 0: puts("Goodbye."); break;
            default: puts("Unknown option.");
        }
    } while (choice != 0);
    return 0;
}
