#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_UZUNLUK 2000
#define ALFABE_UZUNLUGU 26

int normalize_shift(int kaydirma) {
    int normalized = kaydirma % ALFABE_UZUNLUGU;
    if (normalized < 0) {
        normalized += ALFABE_UZUNLUGU;
    }
    return normalized;
}

void satir_oku(char dizi[], size_t boyut) {
    if (fgets(dizi, (int)boyut, stdin) == NULL) {
        dizi[0] = '\0';
        return;
    }

    size_t len = strlen(dizi);
    if (len > 0 && dizi[len - 1] == '\n') {
        dizi[len - 1] = '\0';
    }
}

char kaydir_char(char c, int shift) {
    if (c >= 'a' && c <= 'z') {
        return (char)('a' + (c - 'a' + shift) % ALFABE_UZUNLUGU);
    }
    if (c >= 'A' && c <= 'Z') {
        return (char)('A' + (c - 'A' + shift) % ALFABE_UZUNLUGU);
    }
    return c;
}

void sifrele_metin(const char metin[], int kaydirma, char cikti[]) {
    int shift = normalize_shift(kaydirma);

    for (int i = 0; metin[i] != '\0'; i++) {
        cikti[i] = kaydir_char(metin[i], shift);
    }

    cikti[strlen(metin)] = '\0';
}

void tum_cozumleri_yazdir(const char metin[]) {
    char gecici[MAX_UZUNLUK];

    for (int kaydirma = 0; kaydirma < ALFABE_UZUNLUGU; kaydirma++) {
        for (int i = 0; metin[i] != '\0'; i++) {
            gecici[i] = kaydir_char(metin[i], ALFABE_UZUNLUGU - kaydirma);
        }
        gecici[strlen(metin)] = '\0';

        printf("[%2d] %s\n", kaydirma, gecici);
    }
}

int sayi_oku(const char* prompt, int* sonuc) {
    char satir[64];

    printf("%s", prompt);
    satir_oku(satir, sizeof(satir));

    char* endptr = NULL;
    long deger = strtol(satir, &endptr, 10);

    if (satir[0] == '\0' || (endptr != NULL && *endptr != '\0')) {
        return 0;
    }

    *sonuc = (int)deger;
    return 1;
}

void menu_yazdir(void) {
    printf("\n=== Caesar Cipher (Linux CLI) ===\n");
    printf("1) Encode\n");
    printf("2) Decode (all 26 variants)\n");
    printf("0) Exit\n");
    printf("Secim: ");
}

int main(void) {
    char metin[MAX_UZUNLUK];
    char cikti[MAX_UZUNLUK];

    while (1) {
        int secim = -1;
        menu_yazdir();

        if (!sayi_oku("", &secim)) {
            printf("Gecersiz secim.\n");
            continue;
        }

        if (secim == 0) {
            printf("Cikis yapildi.\n");
            break;
        }

        if (secim == 1) {
            int kaydirma;

            printf("Metni girin: ");
            satir_oku(metin, sizeof(metin));

            if (!sayi_oku("Kaydirma miktari: ", &kaydirma)) {
                printf("Gecersiz kaydirma degeri.\n");
                continue;
            }

            sifrele_metin(metin, kaydirma, cikti);
            printf("Sifreli metin: %s\n", cikti);
        }
        else if (secim == 2) {
            printf("Sifreli metni girin: ");
            satir_oku(metin, sizeof(metin));
            tum_cozumleri_yazdir(metin);
        }
        else {
            printf("Bilinmeyen secim.\n");
        }
    }

    return 0;
}
