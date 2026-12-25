
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/wait.h>

struct msg_buffer {
    long msg_type;
    int marks[3];
};

int main() {
    key_t key;
    int msqid;
    pid_t pid;

    key = ftok(".", 65);
    if (key == -1) {
        perror("ftok failed");
        exit(1);
    }

    msqid = msgget(key, 0666 | IPC_CREAT);
    if (msqid == -1) {
        perror("msgget failed");
        exit(1);
    }

    pid = fork();

    if (pid < 0) {
        perror("fork failed");
        exit(1);
    } else if (pid == 0) {
        struct msg_buffer message;
        message.msg_type = 1;

        printf("Enter 3 marks: ");
        scanf("%d %d %d", &message.marks[0], &message.marks[1], &message.marks[2]);

        msgsnd(msqid, &message, sizeof(message.marks), 0);
        printf("[Child] Sent marks: %d, %d, %d\n", message.marks[0], message.marks[1], message.marks[2]);
        exit(0);
    } else {
        struct msg_buffer message;

        wait(NULL);

        msgrcv(msqid, &message, sizeof(message.marks), 1, 0);
        printf("[Parent] Received marks: %d, %d, %d\n", message.marks[0], message.marks[1], message.marks[2]);

        float avg = (message.marks[0] + message.marks[1] + message.marks[2]) / 3.0;
        printf("[Parent] Average = %.2f\n", avg);

        msgctl(msqid, IPC_RMID, NULL);
    }

    return 0;
}
