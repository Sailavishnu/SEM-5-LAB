
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <signal.h>

int main()
{
    int s, n, r;
    char msg[100];

    struct sockaddr_in server = {0};

    s = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(8082);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(s, (struct sockaddr *)&server, sizeof(server));

    printf("Connected! Type QUIT to exit.\n");

    r = fork();

    if (r == 0)
    {
        while (1)
        {
            n = recv(s, msg, 99, 0);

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

            printf("\nServer: %s\n", msg);
        }
    }

    while (1)
    {
        printf("You: ");

        if (!fgets(msg, sizeof(msg), stdin))
            break;

        
        send(s, msg, strlen(msg), 0);

        if (strcmp(msg, "QUIT") == 0)
            break;
    }

    kill(r, SIGTERM);
    close(s);
    wait(NULL);

    return 0;
}
