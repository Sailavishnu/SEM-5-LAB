#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 50

int freeBlock[MAX];
int BLOCK_SIZE = 1024;

void reset() {
    for (int i = 0; i < MAX; i++) freeBlock[i] = 1;
}

void showFree() {
    printf("\nFree blocks: ");
    for (int i = 0; i < MAX; i++)
        if (freeBlock[i]) printf("%d ", i);
    printf("\n");
}

int getFree() {
    int avail[MAX], count = 0;
    for (int i = 0; i < MAX; i++)
        if (freeBlock[i]) avail[count++] = i;
    if (count == 0) return -1;
    int b = avail[rand() % count];
    freeBlock[b] = 0;
    return b;
}

int findContiguous(int len) {
    int count = 0, start = -1;
    for (int i = 0; i < MAX; i++) {
        if (freeBlock[i]) {
            if (count == 0) start = i;
            count++;
            if (count == len) return start;
        } else {
            count = 0;
            start = -1;
        }
    }
    return -1;
}

void contiguous(char name[], int size) {
    int blocks = (size + BLOCK_SIZE - 1) / BLOCK_SIZE;
    printf("\nFile: %s (%d bytes, %d blocks)\n", name, size, blocks);

    int start = findContiguous(blocks);
    if (start == -1) {
        printf("  Not allocated\n");
        return;
    }

    printf("  Blocks: ");
    for (int i = 0; i < blocks; i++) {
        freeBlock[start + i] = 0;
        printf("%d ", start + i);
    }
    printf("\n");
}

void linked(char name[], int size) {
    int blocks = (size + BLOCK_SIZE - 1) / BLOCK_SIZE;
    printf("\nFile: %s (%d bytes, %d blocks)\n", name, size, blocks);

    int first = -1, prev = -1;
    printf("  Chain: ");

    for (int i = 0; i < blocks; i++) {
        int b = getFree();
        if (b == -1) {
            printf("(disk full) ");
            break;
        }
        if (first == -1) first = b;
        if (prev != -1) printf(" -> ");
        printf("%d", b);
        prev = b;
    }
    printf(" -> END\n");
}

int main() {
    srand(time(NULL));
    reset();

    int n, size;
    char name[20];

    printf("Enter block size (bytes): ");
    scanf("%d", &BLOCK_SIZE);

    printf("Enter number of files: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("File %d (name size): ", i + 1);
        scanf("%s %d", name, &size);

        int choice;
        printf("  1=Contiguous  2=Linked  Choice: ");
        scanf("%d", &choice);

        if (choice == 1) contiguous(name, size);
        else if (choice == 2) linked(name, size);
        else printf("Invalid choice\n");
    }

    showFree();
    return 0;
}