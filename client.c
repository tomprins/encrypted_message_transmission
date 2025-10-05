#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <stdio.h>
#include "lib.h"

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

    printf("Connected to server\n");
    return client_socket;
}

// send public key to server.
void send_public_key(int socket, uint64_t public_exponent, uint64_t modulus) {
    unsigned char public_key_message[16];
    
    unsigned char public_exponent_bytes[8];
    uint64_to_bytes(public_exponent, public_exponent_bytes);
    
    unsigned char modulus_bytes[8];
    uint64_to_bytes(modulus, modulus_bytes);

    for (size_t index = 0; index < 8; index++){
        public_key_message[index] = public_exponent_bytes[index];
        public_key_message[index+8] = modulus_bytes[index];
    }

    send(socket, public_key_message, sizeof(public_key_message), 0);
}

int main() {
    int client_socket = connect_to_server();
    RsaValues rsa_values = get_rsa_values();

    send_public_key(client_socket, rsa_values.public_exponent, rsa_values.modulus);

    unsigned char encrypted_message[8] = {0};
    recv(client_socket, encrypted_message, sizeof(encrypted_message), 0);

    uint64_t encrypted_message_integer = bytes_to_uint64(encrypted_message, sizeof(encrypted_message));
    uint64_t decrypted_message_integer = modular_exponent(encrypted_message_integer, rsa_values.private_exponent, rsa_values.modulus);

    unsigned char decrypted_message[8] = {0};
    integer_to_bytes(decrypted_message_integer, decrypted_message, sizeof(decrypted_message));
    printf("decrypted message: %s\n", decrypted_message);

    close(client_socket);
    return 0;
}
