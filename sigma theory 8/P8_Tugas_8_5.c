#include <stdio.h>
#include <string.h>

#define MAKS 256

int main()
{
    char cek[52] =
        {'a','b','c','d','e','f','g','h','i','j','k','l','m',
         'n','o','p','q','r','s','t','u','v','w','x','y','z',
         'A','B','C','D','E','F','G','H','I','J','K','L','M',
         'N','O','P','Q','R','S','T','U','V','W','X','Y','Z'};
    int jmlh[52] = {0};
    char kalimat[MAKS];
    int i, k, panjang, jumlah_huruf = 0;

    printf("Masukkan kalimat:\n");
    fgets(kalimat, sizeof kalimat, stdin);

    panjang = (int)strlen(kalimat);
    if (panjang > 0 && kalimat[panjang - 1] == '\n') {
        kalimat[panjang - 1] = '\0';
        panjang--;
    }

    for (i = 0; kalimat[i] != '\0'; i++)
        for (k = 0; k < 52; k++)
            if (kalimat[i] == cek[k]) {
                jmlh[k]++;
                jumlah_huruf++;
                break;
            }

    printf("\nJumlah karakter = %d\n", panjang);
    printf("Jumlah huruf    = %d\n", jumlah_huruf);

    for (k = 0; k < 26; k++) {
        printf("%c = %d", cek[k], jmlh[k] + jmlh[k + 26]);
        if (k == 25)
            printf("\n");
        else if (k % 9 == 8)
            printf(",\n");
        else
            printf(", ");
    }
    return 0;
}
