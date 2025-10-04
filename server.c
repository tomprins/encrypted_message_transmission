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

int start_server() {
    int server_file_descriptor;
    struct sockaddr_in server_address;

    // create socket
    server_file_descriptor = socket(AF_INET, SOCK_STREAM, 0);
    if (server_file_descriptor == -1) {
        error("socket failed");
    }

    // bind to an IP + port
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    if (bind(server_file_descriptor, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        error("bind failed");
    }

    // listen for connections
    if (listen(server_file_descriptor, 3) < 0) {
        error("listen failed");
    }

    printf("listening on port %d...\n", PORT);
    return server_file_descriptor;
}

int wait_for_client(int server_file_descriptor) {
    int server_socket;
    struct sockaddr_in client_address;
    socklen_t client_length = sizeof(client_address);

    server_socket = accept(server_file_descriptor, (struct sockaddr *)&client_address, &client_length);
    if (server_socket < 0) {
        error("could not accept client");
    }

    printf("client connected\n");
    return server_socket;
}

int main() {
    int server_file_descriptor = start_server();
    int server_socket = wait_for_client(server_file_descriptor);

    char buffer[1024] = {0};
    int bytes_read = recv(server_socket, buffer, sizeof(buffer), 0);
    buffer[bytes_read] = '\0'; // make it a string
    printf("server received: %s\n", buffer);

    char *reply = "drizzy";
    send(server_socket, reply, sizeof(reply), 0);
    printf("server sent: %s\n", reply);

    close(server_socket);
    close(server_file_descriptor);
    return 0;
}