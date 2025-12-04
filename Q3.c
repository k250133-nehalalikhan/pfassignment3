#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[101];
    char designation[101];
    double salary;
} Employee;

void readLine(char *buf, size_t n) {
    if (!fgets(buf, n, stdin)) {
        buf[0] = '\0';
        return;
    }
    size_t len = strlen(buf);
    if (len && buf[len-1] == '\n') buf[len-1] = '\0';
}

Employee *inputEmployees(int n) {
    Employee *arr = malloc(sizeof(Employee) * n);
    if (!arr) {
        perror("malloc");
        return NULL;
    }
    for (int i = 0; i < n; ++i) {
        printf("Employee %d ID: ", i+1);
        scanf("%d", &arr[i].id);
        while (getchar() != '\n'); 
        printf("Employee %d Name: ", i+1);
        readLine(arr[i].name, sizeof arr[i].name);
        printf("Employee %d Designation: ", i+1);
        readLine(arr[i].designation, sizeof arr[i].designation);
        printf("Employee %d Salary: ", i+1);
        scanf("%lf", &arr[i].salary);
        while (getchar() != '\n');
    }
    return arr;
}

void displayEmployees(Employee *arr, int n) {
    printf("\n%-8s | %-25s | %-20s | %10s\n", "ID", "Name", "Designation", "Salary");
    printf("--------------------------------------------------------------------------------\n");
    for (int i = 0; i < n; ++i) {
        printf("%-8d | %-25s | %-20s | %10.2f\n", arr[i].id, arr[i].name, arr[i].designation, arr[i].salary);
    }
    printf("\n");
}

void findHighestSalary(Employee *arr, int n) {
    if (n <= 0) {
        printf("No employees.\n");
        return;
    }
    int idx = 0;
    for (int i = 1; i < n; ++i) {
        if (arr[i].salary > arr[idx].salary) idx = i;
    }
    printf("Highest salary:\n");
    printf("ID: %d, Name: %s, Designation: %s, Salary: %.2f\n",
           arr[idx].id, arr[idx].name, arr[idx].designation, arr[idx].salary);
}

void searchEmployee(Employee *arr, int n, int mode) {
    if (mode == 0) {
        int id;
        printf("Enter ID to search: ");
        scanf("%d", &id);
        while (getchar() != '\n');
        for (int i = 0; i < n; ++i) {
            if (arr[i].id == id) {
                printf("Found: ID: %d, Name: %s, Designation: %s, Salary: %.2f\n",
                       arr[i].id, arr[i].name, arr[i].designation, arr[i].salary);
                return;
            }
        }
        printf("Employee with ID %d not found.\n", id);
    } else {
        char name[101];
        printf("Enter Name to search (case-sensitive): ");
        readLine(name, sizeof name);
        for (int i = 0; i < n; ++i) {
            if (strcmp(arr[i].name, name) == 0) {
                printf("Found: ID: %d, Name: %s, Designation: %s, Salary: %.2f\n",
                       arr[i].id, arr[i].name, arr[i].designation, arr[i].salary);
                return;
            }
        }
        printf("Employee with Name '%s' not found.\n", name);
    }
}

void applyBonusBelowThreshold(Employee *arr, int n, double threshold) {
    for (int i = 0; i < n; ++i) {
        if (arr[i].salary < threshold) {
            arr[i].salary *= 1.10; 
        }
    }
}

int main(void) {
    int n;
    printf("Enter number of employees: ");
    scanf("%d", &n);
    while (getchar() != '\n');
    if (n <= 0) {
        printf("No employees to input.\n");
        return 0;
    }

    Employee *arr = inputEmployees(n);
    if (!arr) return 1;

    displayEmployees(arr, n);
    findHighestSalary(arr, n);

    printf("\nSearching by ID:\n");
    searchEmployee(arr, n, 0);
    printf("\nSearching by Name:\n");
    searchEmployee(arr, n, 1);

    printf("\nApplying 10%% bonus to salaries below 50000...\n");
    applyBonusBelowThreshold(arr, n, 50000.0);
    displayEmployees(arr, n);

    free(arr);
    return 0;
}

