
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <signal.h>

int main()
{
    int s, c, n, pid;
    char msg[100];

    struct sockaddr_in server , client;
    socklen_t len = sizeof(client);

    signal(SIGCHLD, SIG_IGN);

    s = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(8082);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(s, (struct sockaddr *)&server, sizeof(server));

    listen(s, 5);

    printf("TCP Server Waiting...\n");

    while (1)
    {
        c = accept(s, (struct sockaddr *)&client, &len);

        printf("Client connected\n");

        pid = fork();

        if (pid == 0)
        {
            close(s);

            int r = fork();

            if (r == 0)
            {
                while (1)
                {
                    n = recv(c, msg, 99, 0);

                    if (n <= 0)
                    {
                        kill(getppid(), SIGTERM);
                        _exit(0);
                    }

                    msg[n] = '\0';

                    if (strcmp(msg, "QUIT") == 0)
                    {
                        kill(getppid(), SIGTERM);
                        _exit(0);
                    }

                    printf("\nClient: %s\n", msg);
                    fflush(stdout);
                }
            }

            while (1)
            {
                printf("You: ");

                if (!fgets(msg, sizeof(msg), stdin))
                    break;

                send(c, msg, strlen(msg), 0);l

                if (strcmp(msg, "QUIT") == 0)
                    break;
            }

            kill(r, SIGTERM);
            close(c);
            _exit(0);
        }

        close(c);
    }

    close(s);
    return 0;
}
