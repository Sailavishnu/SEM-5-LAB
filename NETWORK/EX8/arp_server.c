#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

struct ARP {
    char ip[20], mac[20];
};

/* the server's ARP table: IP address -> MAC address */
struct ARP arp[] = {
    {"192.168.1.1",  "AA:BB:CC:DD:EE:01"},
    {"192.168.1.2",  "AA:BB:CC:DD:EE:02"},
    {"192.168.1.10", "AA:BB:CC:DD:EE:0A"},
    {"10.0.0.5",     "11:22:33:44:55:05"},
    {"172.16.0.7",   "66:77:88:99:AA:07"}
};

int main()
{
    int s, n, i;
    char msg[100], mac[100];
    struct sockaddr_in server = {0}, client;
    socklen_t len;

    s = socket(AF_INET, SOCK_DGRAM, 0);
    if (s < 0) {
        perror("socket");
        return 1;
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(8084);
    server.sin_addr.s_addr = INADDR_ANY;

    if (bind(s, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind");
        close(s);
        return 1;
    }

    printf("ARP Server waiting on port 8084...\n");

    while (1) {
        len = sizeof(client);
        n = recvfrom(s, msg, 99, 0, (struct sockaddr *)&client, &len);   /* ARP request: IP */
        if (n <= 0) continue;
        msg[n] = '\0';

        strcpy(mac, "MAC not found");

        for (i = 0; i < sizeof(arp) / sizeof(arp[0]); i++) {
            if (strcmp(msg, arp[i].ip) == 0) {
                strcpy(mac, arp[i].mac);
                break;
            }
        }

        sendto(s, mac, strlen(mac), 0, (struct sockaddr *)&client, len); /* ARP reply: MAC */
        printf("%s -> %s\n", msg, mac);
    }

    close(s);
    return 0;
}