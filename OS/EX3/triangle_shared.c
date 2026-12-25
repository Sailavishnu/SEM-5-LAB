#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t pid = fork();
    key_t key = ftok(".", 65);
    int shmid;
    int *sides;

    if (pid < 0) {
        perror("fork failed");
        exit(1);
    } else if (pid == 0) {
        // Child: create shared memory, write 3 sides
        shmid = shmget(key, 3 * sizeof(int), IPC_CREAT | 0666);
        if (shmid == -1) {
            perror("child shmget failed");
            exit(1);
        }

        sides = (int *)shmat(shmid, NULL, 0);
        if (sides == (void *)-1) {
            perror("child shmat failed");
            exit(1);
        }

        printf("Enter 3 sides of triangle: ");
        scanf("%d %d %d", &sides[0], &sides[1], &sides[2]);
        printf("[Child] Sides written: %d, %d, %d\n", sides[0], sides[1], sides[2]);

        shmdt(sides);
        exit(0);
    } else {
        // Parent: wait, attach to same shared memory, read and check
        wait(NULL);

        shmid = shmget(key, 3 * sizeof(int), 0666);
        if (shmid == -1) {
            perror("parent shmget failed");
            exit(1);
        }

        sides = (int *)shmat(shmid, NULL, 0);
        if (sides == (void *)-1) {
            perror("parent shmat failed");
            exit(1);
        }

        int a = sides[0];
        int b = sides[1];
        int c = sides[2];

        printf("[Parent] Sides read: %d, %d, %d\n", a, b, c);

        if (a <= 0 || b <= 0 || c <= 0) {
            printf("[Parent] Not a Valid Triangle (side cannot be 0 or negative).\n");
        } else if (a + b > c && b + c > a && a + c > b) {
            printf("[Parent] Valid Triangle!\n");
        } else {
            printf("[Parent] Not a Valid Triangle (triangle inequality failed).\n");
        }

        shmdt(sides);
        shmctl(shmid, IPC_RMID, NULL);
    }

    return 0;
}