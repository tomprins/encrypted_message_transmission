#include <unistd.h>
#include <arpa/inet.h>
#include <stdio.h>
#include "lib.h"

int start_server() {
    int server_file_descriptor;
    struct sockaddr_in server_address;

    // create socket
    server_file_descriptor = socket(AF_INET, SOCK_STREAM, 0);
    if (server_file_descriptor == -1) {
        error("socket failed");
    }

    int option = 1;
    if (setsockopt(server_file_descriptor, SOL_SOCKET, SO_REUSEADDR, &option, sizeof(option)) < 0) {
        error("could not allow reuse of address");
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

RsaValues receive_public_key(int socket) {
    RsaValues rsa_values;
    unsigned char public_key_buffer[16] = {0};
    recv(socket, public_key_buffer, sizeof(public_key_buffer), 0);

    unsigned char public_key_bytes[8];
    unsigned char modulus_bytes[8];

    for (size_t index = 0; index < 8; index++){
        public_key_bytes[index] = public_key_buffer[index];
        modulus_bytes[index] = public_key_buffer[index+8];
    }

    rsa_values.public_exponent = bytes_to_uint64(public_key_bytes, sizeof(public_key_bytes));
    rsa_values.modulus = bytes_to_uint64(modulus_bytes, sizeof(modulus_bytes));

    return rsa_values;
}

int main() {
    int server_file_descriptor = start_server();
    int server_socket = wait_for_client(server_file_descriptor);
    
    RsaValues rsa_values = receive_public_key(server_socket);

    unsigned char *unencrypted_message = "abc";
    uint64_t unencrypted_message_integer = string_to_integer(unencrypted_message);
    

    unsigned char encrypted_message[8] = {0};
    uint64_t encrypted_message_integer = modular_exponent(unencrypted_message_integer, rsa_values.public_exponent, rsa_values.modulus);
    integer_to_bytes(encrypted_message_integer, encrypted_message, sizeof(encrypted_message));

    send(server_socket, encrypted_message, sizeof(encrypted_message), 0);
    printf("sent encrypted message\n");

    close(server_socket);
    close(server_file_descriptor);
    return 0;
}
