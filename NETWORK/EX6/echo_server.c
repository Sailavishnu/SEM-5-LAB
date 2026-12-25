#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main() {
    int server, client, n;
    char msg[1024];
    struct sockaddr_in server, client;
    socklen_t len = sizeof(client);

    server = socket(AF_INET, SOCK_STREAM, 0);
    if (server < 0z) {
        perror("Socket error");
        return 1;
    }

    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    if (bind(server, (struct sockaddr *)&server,
             sizeof(server)) < 0) {
        perror("Bind error");
        close(server);
        return 1;
    }

    if (listen(server, 5) < 0) {
        perror("Listen error");
        close(server);
        return 1;
    }

    printf("Server waiting for client...\n");

    client = accept(server, (struct sockaddr *)&client, &len);
    if (client < 0) {
        perror("Accept error");
        close(server);
        return 1;
    }

    printf("Client connected.\n");

    n = recv(client, msg, sizeof(msg) - 1, 0);
    if (n <= 0) {
        printf("Client disconnected.\n");
    }
    else {
        msg[n] = '\0';
        printf("Message from client: %s", msg);

        if (send(client, msg, n, 0) < 0)
            perror("Send error");
        else
            printf("Echo sent successfully.\n");
    }

    close(client);
    close(server);
    return 0;
}
