#include <stdio.h>
#include <string.h>

int main()
{
    const char teks[] = "POLITEKNIK ELEKTRONIKA NEGERI SURABAYA";
    int panjang = (int)strlen(teks);
    int baris, spasi;

    for (baris = 1; baris <= panjang; baris++) {
        for (spasi = 0; spasi < (panjang - baris) / 2; spasi++)
            printf(" ");

             printf("%.*s\n", baris, teks);
    }
    return 0;
}
