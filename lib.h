#ifndef LIB_H
#define LIB_H
#include <stdint.h>
#include <stdbool.h>

#define PORT 8080

typedef struct {
    uint64_t public_exponent;
    uint64_t private_exponent;
    uint64_t modulus;
} RsaValues;

void error(char error_message[]);

bool modular_inverse_uint64(uint64_t a, uint64_t mod, uint64_t *out);

RsaValues get_rsa_values();

uint64_t string_to_integer(unsigned char *string);

void integer_to_bytes(uint64_t value, unsigned char *string, size_t length);

uint64_t bytes_to_uint64(const unsigned char *bytes, size_t len);

uint64_t modular_exponent(uint64_t base, uint64_t exponent, uint64_t modulus);

void uint64_to_bytes(uint64_t value, unsigned char bytes[]);


#endif
