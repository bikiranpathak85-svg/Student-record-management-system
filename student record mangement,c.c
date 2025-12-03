/* Student Record Management System - C (Console)
   Features: Add, View, Search, Update, Delete
   Storage: binary file "student.dat"
   Notes: supports names with spaces; robust input handling.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* -------- data model -------- */
struct Student {
    int   roll;
    char  name[50];
    float marks;
};

/* -------- prototypes -------- */
void addRecord(void);
void displayRecords(void);
void searchRecord(void);
void updateRecord(void);
void deleteRecord(void);

/* -------- helpers -------- */
static void flushInput(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
}

static void readLine(char *buf, size_t size) {
    if (fgets(buf, (int)size, stdin)) {
        buf[strcspn(buf, "\n")] = '\0';
    } else {
        buf[0] = '\0';
    }
}

int main(void) {
    int choice;

    do {
        printf("\n===== Student Record Management System =====\n");
        printf("1. Add Record\n");
        printf("2. View Records\n");
        printf("3. Search Record\n");
        printf("4. Update Record\n");
        printf("5. Delete Record\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Try again.\n");
            flushInput();
            continue;
        }

        switch (choice) {
            case 1: addRecord();      break;
            case 2: displayRecords(); break;
            case 3: searchRecord();   break;
            case 4: updateRecord();   break;
            case 5: deleteRecord();   break;
            case 6: printf("Exiting... Thank you!\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 6);

    return 0;
}

/* -------- add -------- */
void addRecord(void) {
    FILE *fp = fopen("student.dat", "ab");  /* append binary */
    if (!fp) { puts("Error opening file!"); return; }

    struct Student s;

    printf("Enter Roll No: ");
    if (scanf("%d", &s.roll) != 1) {
        printf("Invalid roll number. Aborting add.\n");
        flushInput();
        fclose(fp);
        return;
    }
    flushInput();

    printf("Enter Name: ");
    readLine(s.name, sizeof s.name);

    printf("Enter Marks: ");
    if (scanf("%f", &s.marks) != 1) {
        printf("Invalid marks. Aborting add.\n");
        flushInput();
        fclose(fp);
        return;
    }
    flushInput();

    if (fwrite(&s, sizeof (struct Student), 1, fp) != 1) {
        puts("Error writing to file!");
    } else {
        puts("Record added successfully!");
    }

    fclose(fp);
}

/* -------- view all -------- */
void displayRecords(void) {
    FILE *fp = fopen("student.dat", "rb");
    if (!fp) { puts("No records found!"); return; }

    struct Student s;
    int count = 0;

    puts("\n--- Student Records ---");
    while (fread(&s, sizeof (struct Student), 1, fp) == 1) {
        printf("Roll: %d\nName: %s\nMarks: %.2f\n-----------------------\n",
               s.roll, s.name, s.marks);
        count++;
    }
    if (count == 0) puts("No records in file.");
    fclose(fp);
}

/* -------- search by roll -------- */
void searchRecord(void) {
    FILE *fp = fopen("student.dat", "rb");
    if (!fp) { puts("No records found!"); return; }

    int roll, found = 0;
    struct Student s;

    printf("Enter Roll No to search: ");
    if (scanf("%d", &roll) != 1) {
        printf("Invalid roll number.\n");
        flushInput();
        fclose(fp);
        return;
    }
    flushInput();

    while (fread(&s, sizeof (struct Student), 1, fp) == 1) {
        if (s.roll == roll) {
            puts("Record Found:");
            printf("Roll: %d\nName: %s\nMarks: %.2f\n",
                   s.roll, s.name, s.marks);
            found = 1;
            break;
        }
    }
    if (!found) puts("Record not found!");
    fclose(fp);
}

/* -------- update by roll -------- */
void updateRecord(void) {
    FILE *fp = fopen("student.dat", "rb+");  /* read/write */
    if (!fp) { puts("No records found!"); return; }

    int roll, found = 0;
    struct Student s;

    printf("Enter Roll No to update: ");
    if (scanf("%d", &roll) != 1) {
        printf("Invalid roll number.\n");
        flushInput();
        fclose(fp);
        return;
    }
    flushInput();

    while (fread(&s, sizeof (struct Student), 1, fp) == 1) {
        if (s.roll == roll) {
            puts("Enter new details:");
            printf("New Name: ");
            readLine(s.name, sizeof s.name);

            printf("New Marks: ");
            if (scanf("%f", &s.marks) != 1) {
                printf("Invalid marks. Update aborted.\n");
                flushInput();
                break;
            }
            flushInput();

            if (fseek(fp, -(long)sizeof (struct Student), SEEK_CUR) != 0) {
                puts("Error seeking in file.");
                break;
            }

            if (fwrite(&s, sizeof (struct Student), 1, fp) != 1) {
                puts("Error writing updated record.");
            } else {
                fflush(fp);
                puts("Record updated successfully!");
                found = 1;
            }
            break;
        }
    }
    if (!found && feof(fp)) puts("Record not found!");
    fclose(fp);
}

/* -------- delete by roll -------- */
void deleteRecord(void) {
    FILE *fp = fopen("student.dat", "rb");
    if (!fp) { puts("No records found!"); return; }

    FILE *temp = fopen("temp.dat", "wb");
    if (!temp) { puts("Error opening temp file!"); fclose(fp); return; }

    int roll, found = 0;
    struct Student s;

    printf("Enter Roll No to delete: ");
    if (scanf("%d", &roll) != 1) {
        printf("Invalid roll number.\n");
        flushInput();
        fclose(fp);
        fclose(temp);
        return;
    }
    flushInput();

    /* copy all records except the one to delete */
    while (fread(&s, sizeof (struct Student), 1, fp) == 1) {
        if (s.roll == roll) {
            found = 1;              /* skip writing -> deletes it */
        } else {
            fwrite(&s, sizeof (struct Student), 1, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    /* replace original file */
    if (remove("student.dat") != 0) {
        puts("Warning: could not remove original file.");
    }
    if (rename("temp.dat", "student.dat") != 0) {
        puts("Warning: could not rename temp file.");
    }

    if (found) puts("Record deleted successfully!");
    else       puts("Record not found!");
}
