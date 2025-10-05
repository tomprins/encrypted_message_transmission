#include <stdio.h>
#include "lib.h"
#include <gmp.h>
#include <stdlib.h>

void error(char error_message[]) {
    perror(error_message);
    exit(EXIT_FAILURE);
}

uint64_t bytes_to_uint64(const unsigned char *bytes, size_t len) {
    uint64_t result = 0;
    for (size_t index = 0; index < len; index++) {
        result = (result << 8) | bytes[index];  // shift previous and add new byte
    }
    return result;
}

void uint64_to_bytes(uint64_t value, unsigned char bytes[]) {
    for (size_t index = 0; index < 8; index++){
        bytes[index] = (value >> (56-(8 * index))) & 0XFF;
    }
}

void add_int_to_char_array(unsigned char array[], int value, int start_index){
    array[start_index]      = (value>> 24) & 0XFF;
    array[start_index + 1]  = (value>> 16) & 0XFF;
    array[start_index + 2]  = (value>> 8) & 0XFF;
    array[start_index + 3]  = value& 0XFF;
}

bool modular_inverse_uint64(uint64_t a, uint64_t mod, uint64_t *out) {
    if (out == NULL) return false;

    mpz_t mp_a, mp_m, mp_inv;
    mpz_init_set_ui(mp_a, a);
    mpz_init_set_ui(mp_m, mod);
    mpz_init(mp_inv);

    /* mpz_invert returns non-zero if inverse exists */
    int has_inv = mpz_invert(mp_inv, mp_a, mp_m);
    if (!has_inv) {
        mpz_clears(mp_a, mp_m, mp_inv, NULL);
        return false; // inverse doesn't exist
    }

    /* Export to uint64_t: only valid if mp_inv < 2^64 */
    uint64_t tmp = 0;
    mpz_export(&tmp, NULL, 1, sizeof(tmp), 0, 0, mp_inv);

    mpz_clears(mp_a, mp_m, mp_inv, NULL);

    *out = tmp;
    return true;
}

uint64_t modpow(uint64_t base, uint64_t exp, uint64_t mod) {
    uint64_t result = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) result = (result * base) % mod;
        base = (base * base) % mod;
        exp >>= 1;
    }
    return result;
}

// Miller-Rabin primality test for 32-bit numbers
bool is_prime(uint32_t n) {
    if (n < 2) return false;
    if (n % 2 == 0) return n == 2;

    // write n-1 = d * 2^s
    uint32_t d = n - 1;
    uint32_t s = 0;
    while ((d & 1) == 0) {
        d >>= 1;
        s++;
    }

    // For 32-bit numbers, these bases are enough for deterministic test
    uint32_t bases[] = {2, 3, 5, 7, 11};
    for (int i = 0; i < 5; i++) {
        uint32_t a = bases[i];
        if (a >= n) break;

        uint64_t x = modpow(a, d, n);
        if (x == 1 || x == n - 1) continue;

        bool cont = false;
        for (uint32_t r = 1; r < s; r++) {
            x = (x * x) % n;
            if (x == n - 1) {
                cont = true;
                break;
            }
        }
        if (!cont) return false;
    }
    return true;
}


// Generate random 32-bit number
uint32_t rand_uint32() {
    return ((uint32_t)rand() << 16) ^ (uint32_t)rand();
}

// Generate a random prime number in uint32_t range
uint32_t generate_random_prime() {
    while (1) {
        uint32_t candidate = rand_uint32();
        if (candidate < 3) continue;
        if ((candidate & 1) == 0) candidate++; // make odd

        if (is_prime(candidate)) return candidate;
    }
}

RsaValues get_rsa_values(){
    uint32_t p = generate_random_prime();
    uint32_t q = generate_random_prime();

    uint64_t modulus = (uint64_t)p * (uint64_t)q;
    uint64_t eulers_totient = (uint64_t)(p - 1) * (uint64_t)(q - 1);
    int public_exponent = 65537;

    uint64_t private_exponent;
    bool ok = modular_inverse_uint64(public_exponent, eulers_totient, &private_exponent);
    if (ok == false) {
        error("could not find modular inverse");
        exit(EXIT_FAILURE);
    }

    RsaValues rsa_values = {public_exponent: public_exponent, private_exponent: private_exponent, modulus: modulus};
    return rsa_values;
}

uint64_t string_to_integer(unsigned char *string) {
    uint64_t result = 0;
    for (int index = 0; index < 8; index++){
        result = (result << 8) | string[index];
    }
    return result;
}

void integer_to_bytes(uint64_t value, unsigned char *string, size_t length) {
    int index;
    for (index = length - 1; index >= 0; index--) {
        string[index] = (unsigned char)(value & 0xFF);
        value >>= 8;
    }
}

uint64_t modular_exponent(uint64_t base, uint64_t exponent, uint64_t modulus) {
    mpz_t mpz_base, mpz_exponent, mpz_modulus, mpz_result;

    mpz_init_set_ui(mpz_base, base);
    mpz_init_set_ui(mpz_exponent, exponent);
    mpz_init_set_ui(mpz_modulus, modulus);
    mpz_init(mpz_result);

    mpz_powm(mpz_result, mpz_base, mpz_exponent, mpz_modulus);

    uint64_t test = 0;
    mpz_export(&test, NULL, 1, sizeof(uint64_t), 0, 0, mpz_result);

    mpz_clears(mpz_base, mpz_exponent, mpz_modulus, mpz_result, NULL);
    return test;
}