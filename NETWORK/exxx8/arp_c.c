#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main()
{
    int client_fd, n;
    char ip[100], msg[100];
    struct sockaddr_in server;
    socklen_t len = sizeof(server);

    client_fd = socket(AF_INET, SOCK_DGRAM, 0);

    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(8084);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    while (1)
    {
        printf("Enter IP address (-1 to exit): ");
        scanf("%99s", ip);

        if (strcmp(ip, "-1") == 0)
            break;

        sendto(client_fd, ip, strlen(ip), 0,
               (struct sockaddr *)&server, len);

        n = recvfrom(client_fd, msg, 99, 0, NULL, NULL);

        if (n < 0) {
            perror("recvfrom");
            break;
        }

        msg[n] = '\0';
        printf("MAC Address: %s\n", msg);
    }

    close(client_fd);
    return 0;
}