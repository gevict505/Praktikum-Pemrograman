#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAKS 256

void hapus_enter(char s[])
{
    size_t n = strlen(s);
    if (n > 0 && s[n - 1] == '\n')
        s[n - 1] = '\0';
}

void balik(char s[])
{
    int i = 0, j = (int)strlen(s) - 1;
    char tmp;

    while (i < j) {
        tmp = s[i];
        s[i] = s[j];
        s[j] = tmp;
        i++;
        j--;
    }
}

void bersihkan(const char asal[], char bersih[])
{
    int i, n = 0;

    for (i = 0; asal[i] != '\0'; i++)
        if (isalnum((unsigned char)asal[i]))
            bersih[n++] = (char)tolower((unsigned char)asal[i]);
    bersih[n] = '\0';
}

int main()
{
    char kalimat[MAKS], bersih[MAKS], terbalik[MAKS], lagi[10];

    do {
        printf("Kalimat : ");
        if (fgets(kalimat, sizeof kalimat, stdin) == NULL)
            break;
        hapus_enter(kalimat);

        bersihkan(kalimat, bersih);
        if (bersih[0] == '\0') {
            printf("Tidak ada huruf atau angka yang bisa diperiksa.\n");
        } else {
            strcpy(terbalik, bersih);
            balik(terbalik);
            if (strcmp(bersih, terbalik) == 0)
                printf("Termasuk PALINDROM\n");
            else
                printf("Bukan PALINDROM\n");
        }

        printf("\nCek kalimat lain? (y/n) : ");
        if (fgets(lagi, sizeof lagi, stdin) == NULL)
            break;
        printf("\n");
    } while (lagi[0] == 'y' || lagi[0] == 'Y');

    return 0;
}
