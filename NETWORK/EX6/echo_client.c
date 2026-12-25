#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main() {
    int server_fd, n;
    char msg[1024];
    struct sockaddr_in server, client;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("Socket error");
        return 1;
    }

    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(server_fd, (struct sockaddr *)&server,
                sizeof(server)) < 0) {
        perror("Connection error");
        close(server_fd);
        return 1;
    }

    printf("Connected to server.\n");
    printf("Enter message: ");

    if (fgets(msg, sizeof(msg), stdin) == NULL) {
        printf("Input error.\n");
        close(server_fd);
        return 1;
    }

    if (send(server_fd, msg, strlen(msg), 0) < 0) {
        perror("Send error");
        close(server_fd);
        return 1;
    }

    n = recv(server_fd, msg, sizeof(msg) - 1, 0);
    if (n <= 0) {
        printf("Server disconnected.\n");
        close(server_fd);
        return 1;
    }

    msg[n] = '\0';
    printf("Echo from server: %s", msg);

    close(server_fd);
    return 0;
}