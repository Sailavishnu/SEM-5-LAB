#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

struct DNS {
    char domain[30], ip[20];
};

struct DNS dns[] = {
    {"google.com", "142.250.0.1"},
    {"yahoo.com", "98.137.11.163"},
    {"example.com", "93.184.216.34"},
    {"github.com", "140.82.121.4"},
    {"facebook.com", "157.240.0.35"},
    {"amazon.com", "205.251.242.54"}
};

int main()
{
    int server_fd, n, i;
    char msg[100], ip[100];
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

    printf("DNS Server waiting...\n");

    while (1)
    {
        n = recvfrom(server_fd, msg, 99, 0,
                     (struct sockaddr *)&client, &len);

        if (n <= 0)
            continue;

        msg[n] = '\0';

        if (strcmp(msg, "-1") == 0)
        {
            printf("Client disconnected.\n");
            break;
        }

        strcpy(ip, "Domain not found");

        for (i = 0; i < sizeof(dns) / sizeof(dns[0]); i++)
        {
            if (strcmp(msg, dns[i].domain) == 0)
            {
                strcpy(ip, dns[i].ip);
                break;
            }
        }

        sendto(server_fd, ip, strlen(ip), 0,
               (struct sockaddr *)&client, len);

        printf("%s -> %s\n", msg, ip);
    }

    close(server_fd);
    return 0;
}