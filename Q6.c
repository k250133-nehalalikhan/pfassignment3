#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    int studentID;
    char fullName[100];
    char batch[32];
    char membershipType[8]; 
    char registrationDate[11]; 
    char dateOfBirth[11]; 
    char interestIn[8]; 
} Student;

void todayStr(char *out, size_t n) {
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    snprintf(out, n, "%04d-%02d-%02d", tm->tm_year+1900, tm->tm_mon+1, tm->tm_mday);
}

int loadDatabase(const char *filename, Student **arr, size_t *n) {
    FILE *f = fopen(filename, "rb");
    if (!f) {
        *arr = NULL;
        *n = 0;
        return 0;
    }
    fseek(f, 0, SEEK_END);
    long sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (sz <= 0) {
        *arr = NULL; *n = 0; fclose(f); return 0;
    }
    size_t count = sz / sizeof(Student);
    Student *tmp = malloc(sizeof(Student) * count);
    if (!tmp) { fclose(f); return -1; }
    size_t read = fread(tmp, sizeof(Student), count, f);
    if (read != count) {
        free(tmp); fclose(f); return -1;
    }
    fclose(f);
    *arr = tmp;
    *n = count;
    return 0;
}

int saveDatabase(const char *filename, Student *arr, size_t n) {
    FILE *f = fopen(filename, "wb");
    if (!f) return -1;
    if (n > 0) {
        size_t written = fwrite(arr, sizeof(Student), n, f);
        if (written != n) { fclose(f); return -1; }
    }
    fclose(f);
    return 0;
}

int appendStudentToFile(const char *filename, Student *s) {
    FILE *f = fopen(filename, "ab");
    if (!f) return -1;
    size_t w = fwrite(s, sizeof(Student), 1, f);
    fclose(f);
    return (w == 1) ? 0 : -1;
}

int existsID(Student *arr, size_t n, int id) {
    for (size_t i = 0; i < n; ++i) if (arr[i].studentID == id) return 1;
    return 0;
}


int addStudent(Student s, const char *filename, Student **arr, size_t *n) {
    if (existsID(*arr, *n, s.studentID)) return -2;
    Student *tmp = realloc(*arr, sizeof(Student) * (*n + 1));
    if (!tmp) return -1;
    tmp[*n] = s;
    *arr = tmp;
    (*n)++;
    if (appendStudentToFile(filename, &s) != 0) return -1;
    return 0;
}

int updateStudent(Student *arr, size_t n, int studentID) {
    for (size_t i = 0; i < n; ++i) {
        if (arr[i].studentID == studentID) {
            printf("Found student: %s (%s) Membership: %s\n", arr[i].fullName, arr[i].batch, arr[i].membershipType);
            printf("Enter new batch (CS/SE/Cyber Security/AI) or press enter to keep: ");
            char buf[128]; fgets(buf, sizeof buf, stdin);
            if (buf[0] != '\n') {
                buf[strcspn(buf, "\n")] = '\0';
                strncpy(arr[i].batch, buf, sizeof arr[i].batch-1);
                arr[i].batch[sizeof arr[i].batch-1] = '\0';
            }
            printf("Enter new membership (IEEE/ACM) or press enter to keep: ");
            fgets(buf, sizeof buf, stdin);
            if (buf[0] != '\n') {
                buf[strcspn(buf, "\n")] = '\0';
                strncpy(arr[i].membershipType, buf, sizeof arr[i].membershipType-1);
                arr[i].membershipType[sizeof arr[i].membershipType-1] = '\0';
            }
            return 0;
        }
    }
    return -1;
}

int deleteStudent(Student **arr, size_t *n, int studentID, const char *filename) {
    size_t idx = (size_t)-1;
    for (size_t i = 0; i < *n; ++i) {
        if ((*arr)[i].studentID == studentID) { idx = i; break; }
    }
    if (idx == (size_t)-1) return -1;
    if (idx < *n - 1) memmove(&(*arr)[idx], &(*arr)[idx+1], sizeof(Student) * ((*n) - idx - 1));
    Student *tmp = realloc(*arr, sizeof(Student) * (*n - 1));
    if (tmp || (*n - 1) == 0) {
        *arr = tmp;
        (*n)--;
    } else {
        return -1;
    }
    if (saveDatabase(filename, *arr, *n) != 0) return -1;
    return 0;
}

void displayAll(Student *arr, size_t n) {
    printf("\n%-6s | %-20s | %-16s | %-6s | %-10s | %-10s | %-6s\n",
           "ID", "Name", "Batch", "Mem", "RegDate", "DOB", "Interest");
    printf("---------------------------------------------------------------------------------------\n");
    for (size_t i = 0; i < n; ++i) {
        printf("%-6d | %-20s | %-16s | %-6s | %-10s | %-10s | %-6s\n",
               arr[i].studentID, arr[i].fullName, arr[i].batch,
               arr[i].membershipType, arr[i].registrationDate, arr[i].dateOfBirth, arr[i].interestIn);
    }
    printf("\n");
}

void batchReport(Student *arr, size_t n, const char *batch, const char *membership) {
    printf("Report for batch %s and membership %s:\n", batch, membership);
    for (size_t i = 0; i < n; ++i) {
        if (strcmp(arr[i].batch, batch) == 0) {
            if (strcmp(membership, "Both") == 0 || strcmp(arr[i].interestIn, membership) == 0 || strcmp(arr[i].membershipType, membership) == 0) {
                printf("%d: %s (%s) MembershipType:%s Interest:%s\n", arr[i].studentID, arr[i].fullName, arr[i].batch, arr[i].membershipType, arr[i].interestIn);
            }
        }
    }
}

int main(void) {
    const char *filename = "members.dat";
    Student *arr = NULL;
    size_t n = 0;
    if (loadDatabase(filename, &arr, &n) != 0) {
        fprintf(stderr, "Failed to load database\n");
        return 1;
    }
    printf("Loaded %zu records.\n", n);

    while (1) {
        printf("\nMenu:\n1) Register new student\n2) Update student\n3) Delete student\n4) View all\n5) Batch-wise report\n6) Exit\nChoose: ");
        int choice;
        if (scanf("%d", &choice) != 1) break;
        while (getchar() != '\n');
        if (choice == 1) {
            Student s;
            printf("Student ID: "); scanf("%d", &s.studentID); while (getchar() != '\n');
            if (existsID(arr, n, s.studentID)) { printf("Duplicate ID. Aborting.\n"); continue; }
            printf("Full Name: "); fgets(s.fullName, sizeof s.fullName, stdin); s.fullName[strcspn(s.fullName, "\n")] = '\0';
            printf("Batch (CS/SE/Cyber Security/AI): "); fgets(s.batch, sizeof s.batch, stdin); s.batch[strcspn(s.batch, "\n")] = '\0';
            printf("Membership Type (IEEE/ACM): "); fgets(s.membershipType, sizeof s.membershipType, stdin); s.membershipType[strcspn(s.membershipType, "\n")] = '\0';
            todayStr(s.registrationDate, sizeof s.registrationDate);
            printf("Date of Birth (YYYY-MM-DD): "); fgets(s.dateOfBirth, sizeof s.dateOfBirth, stdin); s.dateOfBirth[strcspn(s.dateOfBirth, "\n")] = '\0';
            printf("Interest In (IEEE/ACM/Both): "); fgets(s.interestIn, sizeof s.interestIn, stdin); s.interestIn[strcspn(s.interestIn, "\n")] = '\0';
            if (addStudent(s, filename, &arr, &n) == 0) {
                printf("Student added and saved.\n");
            } else {
                printf("Failed to add student.\n");
            }
        } else if (choice == 2) {
            int id; printf("Enter Student ID to update: "); scanf("%d", &id); while (getchar() != '\n');
            if (updateStudent(arr, n, id) == 0) {
                if (saveDatabase(filename, arr, n) == 0) printf("Updated and saved.\n"); else printf("Failed to save update.\n");
            } else printf("Student not found.\n");
        } else if (choice == 3) {
            int id; printf("Enter Student ID to delete: "); scanf("%d", &id); while (getchar() != '\n');
            if (deleteStudent(&arr, &n, id, filename) == 0) printf("Deleted and saved.\n"); else printf("Not found or error.\n");
        } else if (choice == 4) {
            displayAll(arr, n);
        } else if (choice == 5) {
            char batch[64], membership[16];
            printf("Batch: "); fgets(batch, sizeof batch, stdin); batch[strcspn(batch, "\n")] = '\0';
            printf("Membership filter (IEEE/ACM/Both): "); fgets(membership, sizeof membership, stdin); membership[strcspn(membership, "\n")] = '\0';
            batchReport(arr, n, batch, membership);
        } else if (choice == 6) {
            if (saveDatabase(filename, arr, n) == 0) printf("Saved database. Exiting.\n");
            else printf("Failed to save database on exit.\n");
            break;
        } else {
            printf("Invalid choice.\n");
        }
    }

    free(arr);
    return 0;
}

