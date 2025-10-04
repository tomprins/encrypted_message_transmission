#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <stdio.h>

#define PORT 8080

void error(char error_message[]) {
    perror(error_message);
    exit(EXIT_FAILURE);
}

int connect_to_server() {
    int client_socket;
    struct sockaddr_in server_address;

    // create socket.
    client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket < 0) {
        error("could not create socket");
    }

    // set server address
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);

    if (inet_pton(AF_INET, "127.0.0.1", &server_address.sin_addr) <= 0) {
        error("invalid address");
    }

    // connect to server
    if (connect(client_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0 ) {
        error("connection failed");
    }

    printf("Connected to server!\n");
    return client_socket;
}

int main() {
    int client_socket = connect_to_server();

    char message[] = "drake";
    send(client_socket, message, sizeof(message), 0);
    printf("client sent: %s\n", message);


    char buffer[1024] = {0};
    int bytes_read = recv(client_socket, buffer, sizeof(buffer), 0);
    buffer[bytes_read] = '\0';
    printf("client received: %s\n", buffer);

    close(client_socket);
    return 0;
}