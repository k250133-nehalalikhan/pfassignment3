#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int findIndex(int *ids, int count, int x) {
    for (int i = 0; i < count; ++i) if (ids[i] == x) return i;
    return -1;
}

void moveToFront(int *ids, int *pop, int count, int idx) {
    if (idx <= 0) return;
    int id = ids[idx];
    int p = pop[idx];
    memmove(ids + 1, ids, sizeof(int) * idx);
    memmove(pop + 1, pop, sizeof(int) * idx);
    ids[0] = id;
    pop[0] = p;
}

int main(void) {
    int capacity, Q;
    if (scanf("%d %d", &capacity, &Q) != 2) return 0;
    int *ids = malloc(sizeof(int) * capacity);
    int *pop = malloc(sizeof(int) * capacity);
    if (!ids || !pop) { perror("malloc"); return 1; }
    int count = 0;
    for (int qi = 0; qi < Q; ++qi) {
        char op[16];
        if (scanf("%s", op) != 1) break;
        if (strcmp(op, "ADD") == 0) {
            int x, y;
            scanf("%d %d", &x, &y);
            int idx = findIndex(ids, count, x);
            if (idx != -1) {
                pop[idx] = y;
                moveToFront(ids, pop, count, idx);
            } else {
                if (count < capacity) {
                    if (count > 0) {
                        memmove(ids + 1, ids, sizeof(int) * count);
                        memmove(pop + 1, pop, sizeof(int) * count);
                    }
                    ids[0] = x; pop[0] = y; count++;
                } else {
                    memmove(ids + 1, ids, sizeof(int) * (capacity - 1));
                    memmove(pop + 1, pop, sizeof(int) * (capacity - 1));
                    ids[0] = x; pop[0] = y;
                }
            }
        } else if (strcmp(op, "ACCESS") == 0) {
            int x; scanf("%d", &x);
            int idx = findIndex(ids, count, x);
            if (idx == -1) {
                printf("-1\n");
            } else {
                int y = pop[idx];
                moveToFront(ids, pop, count, idx);
                printf("%d\n", y);
            }
        } else {
            char rest[256];
            fgets(rest, sizeof rest, stdin);
        }
    }
    free(ids); free(pop);
    return 0;
}

