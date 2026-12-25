#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

struct ARP {
    char ip[20], mac[20];
};

struct ARP arp[] = {
    {"192.168.1.1",  "AA:BB:CC:DD:EE:01"},
    {"192.168.1.2",  "AA:BB:CC:DD:EE:02"},
    {"192.168.1.10", "AA:BB:CC:DD:EE:0A"},
    {"10.0.0.5",     "11:22:33:44:55:05"},
    {"172.16.0.7",   "66:77:88:99:AA:07"}
};

int main()
{
    int server_fd, n, i;
    char msg[100], mac[100];
    struct sockaddr_in server, client;
    socklen_t len = sizeof(client);

    server_fd = socket(AF_INET, SOCK_DGRAM, 0);

    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(8084);
    server.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_fd, (struct sockaddr *)&server,
             sizeof(server)) < 0) {
        perror("Bind error");
        close(server_fd);
        return 1;
    }

    printf("ARP Server waiting...\n");

    while (1)
    {
        len = sizeof(client);

        n = recvfrom(server_fd, msg, 99, 0,
                     (struct sockaddr *)&client, &len);

        if (n <= 0) continue;

        msg[n] = '\0';

        strcpy(mac, "MAC not found");

        for (i = 0; i < sizeof(arp) / sizeof(arp[0]); i++)
        {
            if (strcmp(msg, arp[i].ip) == 0)
            {
                strcpy(mac, arp[i].mac);
                break;
            }
        }

        sendto(server_fd, mac, strlen(mac), 0,
               (struct sockaddr *)&client, len);

        printf("%s -> %s\n", msg, mac);
    }

    close(server_fd);
    return 0;
}