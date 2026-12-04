#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

static bool kontrola_syntaxe(const char *s, size_t *out_len) {
    if (s == NULL) {
        return false;
    }

    size_t len = strlen(s);
    if (len < 2 || len > 32) {
        return false;
    }

    for (size_t i = 0; i < len; i++) {
        if (s[i] < '0' || s[i] > '9') {
            return false;
        }
    }

    *out_len = len;
    return true;
}

static bool luhnova_kontrola(const char *digits, size_t len) {
    int sum = 0;
    size_t parity = len % 2;

    for (size_t i = len; i > 0; i--) {
        size_t idx = i - 1;
        int digit = digits[idx] - '0';

        if (idx % 2 == parity) {
            digit *= 2;
            if (digit > 9) {
                digit -= 9;
            }
        }

        sum += digit;
    }

    return (sum % 10) == 0;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Zadajte jeden argument\n");
        return 1;
    }

    const char *input = argv[1];

    size_t len = 0;
    if (!kontrola_syntaxe(input, &len)) {
        fprintf(stderr, "Zadajte 2 az 32 ASCII cislic.\n");
        return 1;
    }

    printf("%s\n", luhnova_kontrola(input, len) ? "OK" : "FAIL");
    return 0;
}