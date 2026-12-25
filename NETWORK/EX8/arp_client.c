#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>

/* returns 1 if s is a valid IPv4 address a.b.c.d (4 numbers, each 0 to 255), else 0 */
int validIP(const char *s)
{
    int a, b, c, d;
    char extra;

    /* sscanf splits the text at the dots: it must find exactly 4 numbers and nothing after them */
    if (sscanf(s, "%d.%d.%d.%d%c", &a, &b, &c, &d, &extra) != 4)
        return 0;

    return a >= 0 && a <= 255 && b >= 0 && b <= 255 &&
           c >= 0 && c <=  && d >= 0 && d <= 255;
}

int main()
{
    int s, n;
    char ip[100], msg[100];
    struct sockaddr_in server = {0};
    struct timeval tv = {2, 0};
    socklen_t len = sizeof(server);

    s = socket(AF_INET, SOCK_DGRAM, 0);
    if (s < 0) {
        perror("socket");
        return 1;
    }

    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));   /* do not wait forever for a reply */

    server.sin_family = AF_INET;
    server.sin_port = htons(8084);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    while (1) {
        printf("Enter IP address (-1 to exit): ");

        if (scanf("%99s", ip) != 1 || strcmp(ip, "-1") == 0)
            break;

        if (!validIP(ip)) {
            printf("Invalid IP address\n");
            continue;
        }

        sendto(s, ip, strlen(ip), 0, (struct sockaddr *)&server, len);   /* ARP request */

        n = recvfrom(s, msg, 99, 0, NULL, NULL);                          /* ARP reply */
        if (n < 0) {
            printf("No reply from server\n");
            continue;
        }

        msg[n] = '\0';
        printf("MAC Address: %s\n", msg);
    }

    close(s);
    return 0;
}