#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <signal.h>
#include <sys/wait.h>

int main()
{
    int client_fd, n;
    char msg[100];
    struct sockaddr_in server;
    socklen_t len = sizeof(server);

    client_fd = socket(AF_INET, SOCK_DGRAM, 0);

    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(8082);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    printf("Connected! Type QUIT to exit.\n");

    int r = fork();

    if (r == 0)
    {
        while (1)
        {
            n = recvfrom(client_fd, msg, 99, 0,
                         NULL, NULL);

            if (n <= 0) continue;

            msg[n] = '\0';

            if (strcmp(msg, "QUIT") == 0) {
                kill(getppid(), SIGTERM);
                _exit(0);
            }

            printf("\nServer: %s\n", msg);
        }
    }

    while (1)
    {
        printf("You: ");

        if (!fgets(msg, sizeof(msg), stdin))
            break;

        msg[strcspn(msg, "\n")] = '\0';

        sendto(client_fd, msg, strlen(msg), 0,
               (struct sockaddr *)&server, len);

        if (strcmp(msg, "QUIT") == 0)
            break;
    }

    kill(r, SIGTERM);
    close(client_fd);
    wait(NULL);

    return 0;
}