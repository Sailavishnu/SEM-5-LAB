#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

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

    while (1)
    {
        printf("Enter domain (-1 to exit): ");
        scanf("%99s", msg);

        sendto(client_fd, msg, strlen(msg), 0,
               (struct sockaddr *)&server, len);

        if (strcmp(msg, "-1") == 0)
            break;

        n = recvfrom(client_fd, msg, 99, 0, NULL, NULL);

        if (n < 0)
        {
            perror("recvfrom");
            break;
        }

        msg[n] = '\0';
        printf("IP Address: %s\n", msg);
    }

    close(client_fd);
    return 0;
}