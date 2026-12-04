#include <stdint.h>
#include <stdio.h>
#include <string.h>

static int zisti_zaklad(const char *text) {
    if (strcmp(text, "2") == 0) return 2;
    if (strcmp(text, "10") == 0) return 10;
    if (strcmp(text, "16") == 0) return 16;
    return 0;
}

static int hodnota_cislice(char znak) {
    if (znak >= '0' && znak <= '9') return znak - '0';
    if (znak >= 'a' && znak <= 'f') return znak - 'a' + 10;
    if (znak >= 'A' && znak <= 'F') return znak - 'A' + 10;
    return -1;
}

static int nacitaj_cislo(const char *text, uint32_t zaklad, uint32_t *vysledok) {
    if (text[0] == '\0') {
        return -1;
    }

    uint32_t hodnota = 0;
    for (size_t i = 0; text[i] != '\0'; i++) {
        int cislica = hodnota_cislice(text[i]);
        if (cislica < 0 || (uint32_t)cislica >= zaklad) {
            return -1;
        }

        if (hodnota > (UINT32_MAX - (uint32_t)cislica) / zaklad) {
            return -2;
        }

        hodnota = hodnota * zaklad + (uint32_t)cislica;
    }

    *vysledok = hodnota;
    return 0;
}

static void vypis_v_sustave(uint32_t hodnota, uint32_t zaklad) {
    if (hodnota == 0) {
        printf("0\n");
        return;
    }

    char znaky[33];
    int dlzka = 0;

    while (hodnota > 0) {
        uint32_t zvysok = hodnota % zaklad;
        if (zvysok < 10) {
            znaky[dlzka] = (char)('0' + zvysok);
        } else {
            znaky[dlzka] = (char)('A' + (zvysok - 10));
        }
        dlzka++;
        hodnota /= zaklad;
    }

    for (int i = dlzka - 1; i >= 0; i--) {
        putchar(znaky[i]);
    }
    putchar('\n');
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Pouzitie: %s ZO DO CISLO\n", argc > 0 ? argv[0] : "prevod");
        return 1;
    }

    int zaklad_zo = zisti_zaklad(argv[1]);
    int zaklad_do = zisti_zaklad(argv[2]);
    if (zaklad_zo == 0 || zaklad_do == 0) {
        fprintf(stderr, "Chyba: povolene sustavy su iba 2, 10 a 16.\n");
        return 1;
    }

    uint32_t hodnota = 0;
    int stav = nacitaj_cislo(argv[3], (uint32_t)zaklad_zo, &hodnota);
    if (stav == -1) {
        fprintf(stderr, "Chyba: neplatne cislo pre sustavu %d.\n", zaklad_zo);
        return 1;
    }
    if (stav == -2) {
        fprintf(stderr, "Chyba: cislo prekracuje rozsah 0 az 4294967295.\n");
        return 1;
    }

    vypis_v_sustave(hodnota, (uint32_t)zaklad_do);
    return 0;
}