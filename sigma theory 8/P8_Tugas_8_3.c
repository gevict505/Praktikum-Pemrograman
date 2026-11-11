#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAKS 256

int main()
{
    char teks[MAKS];
    int i, kecil = 0, besar = 0, angka = 0, tanda = 0;

    printf("Masukkan string :\n");
    fgets(teks, sizeof teks, stdin);

    for (i = 0; teks[i] != '\0'; i++) {
        unsigned char c = (unsigned char)teks[i];

        if (islower(c))
            kecil++;
        else if (isupper(c))
            besar++;
        else if (isdigit(c))
            angka++;
        else if (ispunct(c))
            tanda++;
    }

    printf("\nJumlah Huruf kecil    = %d\n", kecil);
    printf("Jumlah Huruf besar    = %d\n", besar);
    printf("Jumlah Angka Numerik  = %d\n", angka);
    printf("Jumlah Tanda Baca     = %d\n", tanda);
    printf("Total Karakter        = %d\n", kecil + besar + angka + tanda);
    return 0;
}
