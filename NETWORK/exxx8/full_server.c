#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/wait.h>
#include <signal.h>

int main()
{
    int server_fd, n, pid;
    char msg[100];
    struct sockaddr_in server, client;
    socklen_t len = sizeof(client);

    server_fd = socket(AF_INET, SOCK_DGRAM, 0);

    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(8082);
    server.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_fd, (struct sockaddr *)&server,
             sizeof(server)) < 0) {
        perror("Bind error");
        close(server_fd);
        return 1;
    }

    printf("UDP Server waiting...\n");

    while (1)
    {
        len = sizeof(client);

        n = recvfrom(server_fd, msg, 99, 0,
                     (struct sockaddr *)&client, &len);

        if (n <= 0) continue;

        msg[n] = '\0';

        if (strcmp(msg, "QUIT") == 0)
            continue;

        printf("Client: %s\n", msg);

        pid = fork();

        if (pid == 0)
        {
            int r = fork();

            if (r == 0)
            {
                while (1)
                {
                    n = recvfrom(server_fd, msg, 99, 0,
                                 NULL, NULL);

                    if (n <= 0) continue;

                    msg[n] = '\0';

                    if (strcmp(msg, "QUIT") == 0) {
                        kill(getppid(), SIGTERM);
                        _exit(0);
                    }

                    printf("\nClient: %s\n", msg);
                }
            }

            while (1)
            {
                printf("You: ");

                if (!fgets(msg, sizeof(msg), stdin))
                    break;

                msg[strcspn(msg, "\n")] = '\0';

                sendto(server_fd, msg, strlen(msg), 0,
                       (struct sockaddr *)&client, len);

                if (strcmp(msg, "QUIT") == 0)
                    break;
            }

            kill(r, SIGTERM);
            close(server_fd);
            _exit(0);
        }

        waitpid(pid, NULL, 0);
        printf("Client left. Waiting for next client...\n");
    }

    close(server_fd);
    return 0;
}