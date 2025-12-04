#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char **lines;
    size_t count;
    size_t capacity;
} Buffer;

void initBuffer(Buffer *b, size_t cap) {
    b->lines = malloc(sizeof(char *) * cap);
    b->count = 0;
    b->capacity = cap;
}

void freeAll(Buffer *b) {
    for (size_t i = 0; i < b->count; i++)
        free(b->lines[i]);
    free(b->lines);
    b->count = 0;
}

void resize(Buffer *b) {
    b->capacity *= 2;
    b->lines = realloc(b->lines, sizeof(char *) * b->capacity);
}

void insertLine(Buffer *b, size_t index, const char *text) {
    if (index < 1 || index > b->count + 1) {
        printf("Invalid index!\n");
        return;
    }

    if (b->count == b->capacity)
        resize(b);

    for (size_t i = b->count; i >= index; i--)
        b->lines[i] = b->lines[i - 1];

    b->lines[index - 1] = strdup(text);
    b->count++;
}

void deleteLine(Buffer *b, size_t index) {
    if (index < 1 || index > b->count) {
        printf("Invalid index!\n");
        return;
    }

    free(b->lines[index - 1]);
    for (size_t i = index - 1; i < b->count - 1; i++)
        b->lines[i] = b->lines[i + 1];

    b->count--;
}

void replaceLine(Buffer *b, size_t index, const char *newText) {
    if (index < 1 || index > b->count) {
        printf("Invalid index!\n");
        return;
    }

    free(b->lines[index - 1]);
    b->lines[index - 1] = strdup(newText);
}

void display(Buffer *b) {
    if (b->count == 0) {
        printf("[Empty Document]\n");
        return;
    }

    for (size_t i = 0; i < b->count; i++)
        printf("%zu: %s\n", i + 1, b->lines[i]);
}

int saveToFile(Buffer *b, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (!f) return -1;

    for (size_t i = 0; i < b->count; i++)
        fprintf(f, "%s\n", b->lines[i]);

    fclose(f);
    return 0;
}

int loadFromFile(Buffer *b, const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) return -1;

    freeAll(b);
    initBuffer(b, 8);

    char temp[1024];

    while (fgets(temp, sizeof(temp), f)) {
        size_t len = strlen(temp);
        if (len > 0 && temp[len - 1] == '\n')
            temp[len - 1] = '\0';

        insertLine(b, b->count + 1, temp);
    }

    fclose(f);
    return 0;
}

int main() {
    Buffer b;
    initBuffer(&b, 8);

    int choice;
    char text[1024], filename[256];
    size_t index;

    while (1) {
        printf("\n--- TEXT EDITOR MENU ---\n");
        printf("1. Insert Line\n");
        printf("2. Delete Line\n");
        printf("3. Replace Line\n");
        printf("4. Display All\n");
        printf("5. Save To File\n");
        printf("6. Load From File\n");
        printf("7. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar(); 

        switch (choice) {
            case 1:
                printf("Enter index: ");
                scanf("%zu", &index);
                getchar();
                printf("Enter text: ");
                fgets(text, sizeof(text), stdin);
                text[strcspn(text, "\n")] = '\0';
                insertLine(&b, index, text);
                break;

            case 2:
                printf("Enter index to delete: ");
                scanf("%zu", &index);
                getchar();
                deleteLine(&b, index);
                break;

            case 3:
                printf("Enter index to replace: ");
                scanf("%zu", &index);
                getchar();
                printf("Enter new text: ");
                fgets(text, sizeof(text), stdin);
                text[strcspn(text, "\n")] = '\0';
                replaceLine(&b, index, text);
                break;

            case 4:
                display(&b);
                break;

            case 5:
                printf("Enter filename: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = '\0';
                if (saveToFile(&b, filename) == 0)
                    printf("Saved.\n");
                else
                    printf("Error saving file.\n");
                break;

            case 6:
                printf("Enter filename: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = '\0';
                if (loadFromFile(&b, filename) == 0)
                    printf("Loaded.\n");
                else
                    printf("Error loading file.\n");
                break;

            case 7:
                freeAll(&b);
                printf("Goodbye!\n");
                return 0;

            default:
                printf("Invalid choice.\n");
        }
    }
}

