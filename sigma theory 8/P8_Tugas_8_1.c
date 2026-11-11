#include <stdio.h>
#include <string.h>

#define MAKS 100

void hapus_enter(char s[])
{
    size_t n = strlen(s);
    if (n > 0 && s[n - 1] == '\n')
        s[n - 1] = '\0';
}

void strsisip(char sumber[], const char sisipan[], int posisi)
{
    int p_sumber = (int)strlen(sumber);
    int p_sisip = (int)strlen(sisipan);
    int i;

    for (i = p_sumber; i >= posisi; i--)
        sumber[i + p_sisip] = sumber[i];

    for (i = 0; i < p_sisip; i++)
        sumber[posisi + i] = sisipan[i];
}

int main()
{
    char teks[MAKS], sisip[MAKS], pilih[10];
    int posisi, ok;

    printf("Pakai data soal? (y/n) : ");
    fgets(pilih, sizeof pilih, stdin);

    if (pilih[0] == 'y' || pilih[0] == 'Y') {
        strcpy(teks, "salah orang");
        strcpy(sisip, "se");
        posisi = 6;
    } else {
        printf("String sumber   : ");
        fgets(teks, sizeof teks, stdin);
        hapus_enter(teks);

        printf("String sisipan  : ");
        fgets(sisip, sizeof sisip, stdin);
        hapus_enter(sisip);

        do {
            ok = 1;
            printf("Posisi (0-%d)    : ", (int)strlen(teks));
            if (scanf("%d", &posisi) != 1) {
                while (getchar() != '\n')
                    ;
                posisi = -1;
            }
            if (posisi < 0 || posisi > (int)strlen(teks)) {
                printf("Posisi harus 0 sampai %d.\n", (int)strlen(teks));
                ok = 0;
            }
        } while (!ok);

        if (strlen(teks) + strlen(sisip) >= MAKS) {
            printf("Hasil melebihi %d karakter, penyisipan dibatalkan.\n", MAKS - 1);
            return 0;
        }
    }

    printf("\nSebelum : \"%s\"\n", teks);
    printf("Sisipan : \"%s\" pada indeks %d\n", sisip, posisi);
    strsisip(teks, sisip, posisi);
    printf("Sesudah : \"%s\"\n", teks);
    return 0;
}
