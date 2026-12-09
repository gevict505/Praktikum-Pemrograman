/*
MINI PROJECT 2 (UAS) - SISTEM SELEKSI BEASISWA (BAHASA C)
Kelompok 5 - Pemrograman, PENS 2026
Materi: Array, String, Pointer, Struct, dan Operasi File (FILE*)
 
Pembagian Modul:
MODUL 1 - Data mahasiswa & pengelolaan pendaftaran (input, validasi, string)
MODUL 2 - Proses & perhitungan seleksi (cek kriteria, pencarian, mengubah via pointer)
MODUL 3 - Penyimpanan & laporan seleksi (operasi file, laporan, rekap)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

/* KONSTANTA */
#define MAKS 100
#define SEMESTER_MAKS 14
#define TANGGUNGAN_MAKS 15
#define PENGHASILAN_MAKS 999999999L

#define FILE_DATA "data_mahasiswa.txt"
#define FILE_HASIL "hasil_seleksi.txt"
#define FILE_LAPORAN "laporan_seleksi.txt"
#define FILE_LOG "log_aktivitas.txt"

/* STRUCT  */
typedef struct {
    long penghasilan;
    int tanggungan;
} DataPendukung;

typedef struct {
    int diproses;
    int memenuhi;
    char alasan[200];
} HasilSeleksi;

typedef struct {
    char nrp[16];
    char nama[50];
    int semester;
    float ipk;
    DataPendukung pendukung;
    HasilSeleksi hasil;
} Mahasiswa;

typedef struct {
    float ipkMin;
    int semesterMin;
    long penghasilanMax;
} Kriteria;

typedef struct {
    int total;
    int memenuhi;
    int tidak;
    int belum;
} Rekap;

/* PROTOTYPE */
void trim(char *s);
void hurufKecil(char *dst, const char *src);
void formatNama(char *s);
int nrpValid(const char *nrp);
int namaValid(const char *nama);
void potong(char *dst, const char *src, size_t panjang);
void rupiah(long n, char *buf);
int parseAngka(const char *s, long *hasil);
int parseDesimal(const char *s, float *hasil);
void bacaBaris(const char *prompt, char *buf, size_t size);
long bacaAngka(const char *prompt, long min, long max, int bolehKosong, long lama);
float bacaDesimal(const char *prompt, float min, float max, int bolehKosong, float lama);
int bacaYaTidak(const char *prompt);
void bacaNrpBaru(Mahasiswa *data, int jumlah, char *outNrp);
void bacaNama(const char *prompt, int bolehKosong, char *outNama);

// Modul 1
void resetHasil(Mahasiswa *m);
int menuTambah(Mahasiswa *data, int *jumlah);
const char *teksStatus(const Mahasiswa *m);
void tampilHeaderTabel(void);
void tampilBaris(int no, const Mahasiswa *m);
void tampilDetail(const Mahasiswa *m);
void urutkanIPK(Mahasiswa *daftar[], int n);
void menuTampil(Mahasiswa *data, int jumlah);

// Modul 2
Mahasiswa *cariNRP(Mahasiswa *data, int jumlah, const char *nrp);
int cariNama(Mahasiswa *data, int jumlah, const char *nama, Mahasiswa *hasil[], int persis);
void menuCari(Mahasiswa *data, int jumlah);
void perbaruiIPK(Mahasiswa *m, float ipkBaru);
void perbaruiPendukung(Mahasiswa *m, long penghasilan, int tanggungan);
int menuUbah(Mahasiswa *data, int jumlah);
int menuHapus(Mahasiswa *data, int *jumlah);
int cekIPK(const Mahasiswa *m, const Kriteria *k);
int cekSemester(const Mahasiswa *m, const Kriteria *k);
int cekPenghasilan(const Mahasiswa *m, const Kriteria *k);
void periksaSeleksi(Mahasiswa *m, const Kriteria *k);
int menuProses(Mahasiswa *data, int jumlah, Kriteria *k);

// Modul 3
void catatLog(const char *aksi);
int simpanKeFile(const Mahasiswa *data, int jumlah, const Kriteria *k);
int bacaDariFile(Mahasiswa *data, int *jumlah, Kriteria *k, int *barisRusak, int *hasilTerbaca);
void muatDataContoh(Mahasiswa *data, int *jumlah);
Rekap hitungRekap(const Mahasiswa *data, int jumlah);
void tulisLaporan(FILE *out, Mahasiswa *data, int jumlah, const Kriteria *k);
void menuLaporan(Mahasiswa *data, int jumlah, const Kriteria *k);

/*                 FUNGSI STRING DAN INPUT               */

void trim(char *s) {
    char *awal = s;
    while (*awal && isspace((unsigned char)*awal)) awal++;
    size_t len = strlen(awal);
    while (len > 0 && isspace((unsigned char)awal[len - 1])) len--;
    memmove(s, awal, len);
    s[len] = '\0';
}

void hurufKecil(char *dst, const char *src) {
    while (*src) *dst++ = (char)tolower((unsigned char)*src++);
    *dst = '\0';
}

void formatNama(char *s) {
    trim(s);
    int j = 0, awalKata = 1;
    for (int i = 0; s[i]; i++) {
        unsigned char c = (unsigned char)s[i];
        if (isspace(c)) {
            if (j > 0 && s[j - 1] != ' ') s[j++] = ' ';
            awalKata = 1;
        } else {
            s[j++] = (char)(awalKata ? toupper(c) : tolower(c));
            awalKata = 0;
        }
    }
    s[j] = '\0';
}

int nrpValid(const char *nrp) {
    if (strlen(nrp) != 10) return 0;
    for (int i = 0; i < 10; i++)
        if (!isdigit((unsigned char)nrp[i])) return 0;
    return 1;
}

int namaValid(const char *nama) {
    size_t len = strlen(nama);
    if (len < 3 || len > 40) return 0;
    for (size_t i = 0; i < len; i++) {
        unsigned char c = (unsigned char)nama[i];
        if (!isalpha(c) && c != ' ' && c != '.' && c != '\'' && c != '-') return 0;
    }
    return 1;
}

void potong(char *dst, const char *src, size_t panjang) {
    if (strlen(src) <= panjang) {
        strcpy(dst, src);
    } else {
        strncpy(dst, src, panjang - 2);
        dst[panjang - 2] = '\0';
        strcat(dst, "..");
    }
}

void rupiah(long n, char *buf) {
    char raw[32], tmp[32];
    sprintf(raw, "%ld", n);
    int len = (int)strlen(raw), j = 0, hitung = 0;
    for (int i = len - 1; i >= 0; i--) {
        tmp[j++] = raw[i];
        if (++hitung % 3 == 0 && i > 0) tmp[j++] = '.';
    }
    strcpy(buf, "Rp ");
    int k = 3;
    while (j > 0) buf[k++] = tmp[--j];
    buf[k] = '\0';
}

int parseAngka(const char *s, long *hasil) {
    size_t len = strlen(s);
    if (len == 0 || len > 10) return 0;
    for (size_t i = 0; i < len; i++)
        if (!isdigit((unsigned char)s[i])) return 0;
    *hasil = strtol(s, NULL, 10);
    return 1;
}

int parseDesimal(const char *s, float *hasil) {
    char t[16];
    size_t len = strlen(s);
    if (len == 0 || len > 8) return 0;
    int titik = 0, digit = 0;
    for (size_t i = 0; i < len; i++) {
        t[i] = (s[i] == ',') ? '.' : s[i];
        if (t[i] == '.') titik++;
        else if (isdigit((unsigned char)t[i])) digit++;
        else return 0;
    }
    t[len] = '\0';
    if (titik > 1 || digit == 0) return 0;
    *hasil = (float)strtod(t, NULL);
    return 1;
}

void bacaBaris(const char *prompt, char *buf, size_t size) {
    printf("%s", prompt);
    if (!fgets(buf, (int)size, stdin)) {
        printf("\n[Input berakhir, program ditutup]\n");
        exit(0);
    }
    if (!strchr(buf, '\n')) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);
    }
    trim(buf);
}

long bacaAngka(const char *prompt, long min, long max, int bolehKosong, long lama) {
    char s[64];
    long nilai;
    while (1) {
        bacaBaris(prompt, s, sizeof(s));
        if (s[0] == '\0' && bolehKosong) return lama;
        if (parseAngka(s, &nilai) && nilai >= min && nilai <= max) return nilai;
        printf("  [!] Masukkan angka bulat antara %ld dan %ld.\n", min, max);
    }
}

float bacaDesimal(const char *prompt, float min, float max, int bolehKosong, float lama) {
    char s[64];
    float nilai;
    while (1) {
        bacaBaris(prompt, s, sizeof(s));
        if (s[0] == '\0' && bolehKosong) return lama;
        if (parseDesimal(s, &nilai) && nilai >= min && nilai <= max) return nilai;
        printf("  [!] Masukkan angka antara %.2f dan %.2f.\n", min, max);
    }
}

int bacaYaTidak(const char *prompt) {
    char s[32], kecil[32];
    while (1) {
        printf("%s (y/n): ", prompt);
        bacaBaris("", s, sizeof(s));
        hurufKecil(kecil, s);
        if (strcmp(kecil, "y") == 0 || strcmp(kecil, "ya") == 0) return 1;
        if (strcmp(kecil, "n") == 0 || strcmp(kecil, "t") == 0 || strcmp(kecil, "tidak") == 0) return 0;
        printf("  [!] Jawab dengan y atau n.\n");
    }
}

void bacaNrpBaru(Mahasiswa *data, int jumlah, char *outNrp) {
    char buf[64];
    while (1) {
        bacaBaris("NRP (10 digit)        : ", buf, sizeof(buf));
        if (!nrpValid(buf)) {
            printf("  [!] NRP harus terdiri dari 10 digit angka.\n");
        } else if (cariNRP(data, jumlah, buf) != NULL) {
            printf("  [!] NRP %s sudah terdaftar.\n", buf);
        } else {
            strcpy(outNrp, buf);
            return;
        }
    }
}

void bacaNama(const char *prompt, int bolehKosong, char *outNama) {
    char buf[128];
    while (1) {
        bacaBaris(prompt, buf, sizeof(buf));
        if (buf[0] == '\0' && bolehKosong) {
            outNama[0] = '\0';
            return;
        }
        formatNama(buf);
        if (namaValid(buf)) {
            strcpy(outNama, buf);
            return;
        }
        printf("  [!] Nama 3-40 karakter, hanya huruf dan spasi.\n");
    }
}

/*   MODUL 1 - DATA MAHASISWA DAN PENGELOLAAN PENDAFTARAN */

void resetHasil(Mahasiswa *m) {
    m->hasil.diproses = 0;
    m->hasil.memenuhi = 0;
    m->hasil.alasan[0] = '\0';
}

int menuTambah(Mahasiswa *data, int *jumlah) {
    printf("\n--- TAMBAH DATA MAHASISWA ---\n");
    if (*jumlah >= MAKS) {
        printf("Data penuh, kapasitas maksimal %d mahasiswa.\n", MAKS);
        return 0;
    }
    Mahasiswa *baru = data + *jumlah;

    bacaNrpBaru(data, *jumlah, baru->nrp);
    bacaNama("Nama lengkap          : ", 0, baru->nama);
    baru->semester = (int)bacaAngka("Semester (1-14)       : ", 1, SEMESTER_MAKS, 0, 0);
    baru->ipk = bacaDesimal("IPK (0.00 - 4.00)     : ", 0.0f, 4.0f, 0, 0.0f);
    baru->pendukung.penghasilan = bacaAngka("Penghasilan ortu (Rp) : ", 0, PENGHASILAN_MAKS, 0, 0);
    baru->pendukung.tanggungan = (int)bacaAngka("Jumlah tanggungan     : ", 0, TANGGUNGAN_MAKS, 0, 0);
    resetHasil(baru);
    (*jumlah)++;

    printf("\nData %s berhasil ditambahkan (total %d mahasiswa).\n", baru->nama, *jumlah);
    printf("Status seleksi belum dihitung, jalankan menu 6.\n");

    char logMsg[64];
    sprintf(logMsg, "Tambah data NRP %s", baru->nrp);
    catatLog(logMsg);
    return 1;
}

const char *teksStatus(const Mahasiswa *m) {
    if (!m->hasil.diproses) return "Belum diproses";
    return m->hasil.memenuhi ? "MEMENUHI" : "TIDAK MEMENUHI";
}

void tampilHeaderTabel(void) {
    printf("%-4s%-11s%-22s%-4s%-6s%-15s%-4sStatus\n",
           "No", "NRP", "Nama", "Smt", "IPK", "Penghasilan", "Tg");
    for (int i = 0; i < 80; i++) putchar('-');
    putchar('\n');
}

void tampilBaris(int no, const Mahasiswa *m) {
    char namaPendek[25], gajiStr[24];
    potong(namaPendek, m->nama, 21);
    rupiah(m->pendukung.penghasilan, gajiStr);
    printf("%-4d%-11s%-22s%-4d%-6.2f%-15s%-4d%s\n",
           no, m->nrp, namaPendek, m->semester, m->ipk, gajiStr,
           m->pendukung.tanggungan, teksStatus(m));
}

void tampilDetail(const Mahasiswa *m) {
    char gajiStr[24];
    rupiah(m->pendukung.penghasilan, gajiStr);
    printf("  NRP                : %s\n", m->nrp);
    printf("  Nama               : %s\n", m->nama);
    printf("  Semester           : %d\n", m->semester);
    printf("  IPK                : %.2f\n", m->ipk);
    printf("  Penghasilan ortu   : %s\n", gajiStr);
    printf("  Jumlah tanggungan  : %d\n", m->pendukung.tanggungan);
    printf("  Status seleksi     : %s\n", teksStatus(m));
    if (m->hasil.diproses) printf("  Keterangan         : %s\n", m->hasil.alasan);
}

void urutkanIPK(Mahasiswa *daftar[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            Mahasiswa *a = daftar[j];
            Mahasiswa *b = daftar[j + 1];
            if (a->ipk < b->ipk ||
                (a->ipk == b->ipk && a->pendukung.penghasilan > b->pendukung.penghasilan)) {
                daftar[j] = b;
                daftar[j + 1] = a;
            }
        }
    }
}

void menuTampil(Mahasiswa *data, int jumlah) {
    printf("\n--- TAMPILKAN DATA MAHASISWA ---\n");
    if (jumlah == 0) {
        printf("Belum ada data mahasiswa.\n");
        return;
    }
    printf("1. Urut sesuai input\n2. Urut IPK tertinggi\n");
    long pilih = bacaAngka("Pilih urutan: ", 1, 2, 0, 0);

    Mahasiswa *urut[MAKS];
    for (int i = 0; i < jumlah; i++) urut[i] = data + i;
    if (pilih == 2) urutkanIPK(urut, jumlah);

    printf("\n");
    tampilHeaderTabel();
    for (int i = 0; i < jumlah; i++) tampilBaris(i + 1, urut[i]);
    for (int i = 0; i < 80; i++) putchar('-');
    printf("\nTotal: %d mahasiswa\n", jumlah);
}

/*      MODUL 2 - PROSES DAN PERHITUNGAN SELEKSI         */

Mahasiswa *cariNRP(Mahasiswa *data, int jumlah, const char *nrp) {
    for (Mahasiswa *p = data; p < data + jumlah; p++) {
        if (strcmp(p->nrp, nrp) == 0) return p;
    }
    return NULL;
}

int cariNama(Mahasiswa *data, int jumlah, const char *nama, Mahasiswa *hasil[], int persis) {
    int ditemukan = 0;
    char kunci[64], target[64];
    hurufKecil(kunci, nama);
    for (Mahasiswa *p = data; p < data + jumlah; p++) {
        hurufKecil(target, p->nama);
        int cocok = persis ? (strcmp(target, kunci) == 0) : (strstr(target, kunci) != NULL);
        if (cocok) hasil[ditemukan++] = p;
    }
    return ditemukan;
}

void menuCari(Mahasiswa *data, int jumlah) {
    printf("\n--- CARI DATA MAHASISWA ---\n");
    if (jumlah == 0) {
        printf("Belum ada data mahasiswa.\n");
        return;
    }
    printf("1. Cari berdasarkan NRP\n2. Cari berdasarkan nama (sama persis)\n"
           "3. Cari berdasarkan nama (mengandung kata)\n");
    long pilih = bacaAngka("Pilih jenis pencarian: ", 1, 3, 0, 0);

    if (pilih == 1) {
        char nrp[32];
        bacaBaris("Masukkan NRP: ", nrp, sizeof(nrp));
        Mahasiswa *ketemu = cariNRP(data, jumlah, nrp);
        if (!ketemu) {
            printf("\nNRP %s tidak ditemukan.\n", nrp);
        } else {
            printf("\nData ditemukan:\n");
            tampilDetail(ketemu);
        }
        return;
    }

    char kata[64];
    bacaBaris(pilih == 2 ? "Masukkan nama lengkap: " : "Masukkan kata kunci: ", kata, sizeof(kata));
    if (kata[0] == '\0') {
        printf("\nKata kunci tidak boleh kosong.\n");
        return;
    }
    Mahasiswa *hasil[MAKS];
    int n = cariNama(data, jumlah, kata, hasil, pilih == 2);
    if (n == 0) {
        printf("\nTidak ada nama yang cocok dengan \"%s\".\n", kata);
    } else if (n == 1) {
        printf("\nData ditemukan:\n");
        tampilDetail(hasil[0]);
    } else {
        printf("\nDitemukan %d data:\n", n);
        tampilHeaderTabel();
        for (int i = 0; i < n; i++) tampilBaris(i + 1, hasil[i]);
    }
}

void perbaruiIPK(Mahasiswa *m, float ipkBaru) {
    m->ipk = ipkBaru;
}

void perbaruiPendukung(Mahasiswa *m, long penghasilan, int tanggungan) {
    m->pendukung.penghasilan = penghasilan;
    m->pendukung.tanggungan = tanggungan;
}

int menuUbah(Mahasiswa *data, int jumlah) {
    printf("\n--- UBAH DATA MAHASISWA ---\n");
    if (jumlah == 0) {
        printf("Belum ada data mahasiswa.\n");
        return 0;
    }
    char nrp[32];
    bacaBaris("NRP mahasiswa yang diubah: ", nrp, sizeof(nrp));
    Mahasiswa *m = cariNRP(data, jumlah, nrp);
    if (!m) {
        printf("\nNRP %s tidak ditemukan.\n", nrp);
        return 0;
    }
    printf("\nData saat ini:\n");
    tampilDetail(m);
    printf("\nKosongkan isian (Enter) bila tidak ingin mengubah.\n");

    char namaBaru[50];
    bacaNama("Nama baru            : ", 1, namaBaru);
    long smtBaru = bacaAngka("Semester baru        : ", 1, SEMESTER_MAKS, 1, m->semester);
    float ipkBaru = bacaDesimal("IPK baru             : ", 0.0f, 4.0f, 1, m->ipk);
    long gajiBaru = bacaAngka("Penghasilan ortu baru: ", 0, PENGHASILAN_MAKS, 1, m->pendukung.penghasilan);
    long tggBaru = bacaAngka("Tanggungan baru      : ", 0, TANGGUNGAN_MAKS, 1, m->pendukung.tanggungan);

    int berubah = (namaBaru[0] != '\0' && strcmp(namaBaru, m->nama) != 0) ||
                  smtBaru != m->semester || ipkBaru != m->ipk ||
                  gajiBaru != m->pendukung.penghasilan || tggBaru != m->pendukung.tanggungan;
    if (!berubah) {
        printf("\nTidak ada data yang berubah.\n");
        return 0;
    }
    if (namaBaru[0] != '\0') strcpy(m->nama, namaBaru);
    m->semester = (int)smtBaru;
    perbaruiIPK(m, ipkBaru);
    perbaruiPendukung(m, gajiBaru, (int)tggBaru);
    resetHasil(m);

    printf("\nData berhasil diperbarui. Jalankan menu 6 untuk menghitung ulang status.\n");
    char logMsg[64];
    sprintf(logMsg, "Ubah data NRP %s", m->nrp);
    catatLog(logMsg);
    return 1;
}

int menuHapus(Mahasiswa *data, int *jumlah) {
    printf("\n--- HAPUS DATA MAHASISWA ---\n");
    if (*jumlah == 0) {
        printf("Belum ada data mahasiswa.\n");
        return 0;
    }
    char nrp[32];
    bacaBaris("NRP mahasiswa yang dihapus: ", nrp, sizeof(nrp));
    Mahasiswa *target = cariNRP(data, *jumlah, nrp);
    if (!target) {
        printf("\nNRP %s tidak ditemukan.\n", nrp);
        return 0;
    }
    printf("\nData yang akan dihapus:\n");
    tampilDetail(target);
    if (!bacaYaTidak("\nYakin hapus data ini?")) {
        printf("Penghapusan dibatalkan.\n");
        return 0;
    }
    char nrpHapus[16];
    strcpy(nrpHapus, target->nrp);
    for (Mahasiswa *p = target; p < data + *jumlah - 1; p++) *p = *(p + 1);
    (*jumlah)--;

    printf("Data berhasil dihapus (sisa %d mahasiswa).\n", *jumlah);
    char logMsg[64];
    sprintf(logMsg, "Hapus data NRP %s", nrpHapus);
    catatLog(logMsg);
    return 1;
}

int cekIPK(const Mahasiswa *m, const Kriteria *k) { return m->ipk >= k->ipkMin; }
int cekSemester(const Mahasiswa *m, const Kriteria *k) { return m->semester >= k->semesterMin; }
int cekPenghasilan(const Mahasiswa *m, const Kriteria *k) { return m->pendukung.penghasilan <= k->penghasilanMax; }

void periksaSeleksi(Mahasiswa *m, const Kriteria *k) {
    char buf[128], gajiMhs[24], gajiMax[24];
    m->hasil.alasan[0] = '\0';

    if (!cekIPK(m, k)) {
        sprintf(buf, "IPK %.2f di bawah minimum %.2f", m->ipk, k->ipkMin);
        strcat(m->hasil.alasan, buf);
    }
    if (!cekSemester(m, k)) {
        if (m->hasil.alasan[0] != '\0') strcat(m->hasil.alasan, "; ");
        sprintf(buf, "Semester %d belum mencapai %d", m->semester, k->semesterMin);
        strcat(m->hasil.alasan, buf);
    }
    if (!cekPenghasilan(m, k)) {
        if (m->hasil.alasan[0] != '\0') strcat(m->hasil.alasan, "; ");
        rupiah(m->pendukung.penghasilan, gajiMhs);
        rupiah(k->penghasilanMax, gajiMax);
        sprintf(buf, "Penghasilan %s melebihi batas %s", gajiMhs, gajiMax);
        strcat(m->hasil.alasan, buf);
    }

    m->hasil.diproses = 1;
    if (m->hasil.alasan[0] == '\0') {
        m->hasil.memenuhi = 1;
        strcpy(m->hasil.alasan, "Memenuhi semua kriteria.");
    } else {
        m->hasil.memenuhi = 0;
    }
}

int menuProses(Mahasiswa *data, int jumlah, Kriteria *k) {
    char gajiMax[24];
    rupiah(k->penghasilanMax, gajiMax);
    printf("\n--- PROSES TRANSAKSI SELEKSI ---\n");
    printf("Kriteria saat ini: IPK >= %.2f, semester >= %d, penghasilan <= %s\n\n",
           k->ipkMin, k->semesterMin, gajiMax);
    printf("1. Proses seleksi seluruh mahasiswa\n2. Ubah kriteria seleksi\n0. Kembali\n");
    long pilih = bacaAngka("Pilih: ", 0, 2, 0, 0);
    if (pilih == 0) return 0;

    if (pilih == 2) {
        k->ipkMin = bacaDesimal("IPK minimum            : ", 0.0f, 4.0f, 1, k->ipkMin);
        k->semesterMin = (int)bacaAngka("Semester minimum       : ", 1, SEMESTER_MAKS, 1, k->semesterMin);
        k->penghasilanMax = bacaAngka("Penghasilan maksimum Rp: ", 0, PENGHASILAN_MAKS, 1, k->penghasilanMax);
        for (Mahasiswa *p = data; p < data + jumlah; p++) resetHasil(p);
        printf("\nKriteria diperbarui. Hasil lama dikosongkan, jalankan proses seleksi ulang.\n");
        catatLog("Ubah kriteria seleksi");
        return 1;
    }

    if (jumlah == 0) {
        printf("\nBelum ada data mahasiswa untuk diproses.\n");
        return 0;
    }
    int lulus = 0, gagal = 0;
    for (Mahasiswa *p = data; p < data + jumlah; p++) {
        periksaSeleksi(p, k);
        if (p->hasil.memenuhi) lulus++;
        else gagal++;
    }
    printf("\nSeleksi selesai untuk %d mahasiswa.\n\n", jumlah);
    tampilHeaderTabel();
    for (int i = 0; i < jumlah; i++) tampilBaris(i + 1, data + i);
    for (int i = 0; i < 80; i++) putchar('-');
    printf("\nMemenuhi: %d   Tidak memenuhi: %d\n", lulus, gagal);

    char logMsg[64];
    sprintf(logMsg, "Proses seleksi %d mahasiswa", jumlah);
    catatLog(logMsg);
    return 1;
}

/*       MODUL 3 - PENYIMPANAN DAN LAPORAN SELEKSI       */

void catatLog(const char *aksi) {
    FILE *log = fopen(FILE_LOG, "a");
    if (!log) return;
    time_t sekarang = time(NULL);
    char waktu[32];
    strftime(waktu, sizeof(waktu), "%Y-%m-%d %H:%M:%S", localtime(&sekarang));
    fprintf(log, "%s | %s\n", waktu, aksi);
    fclose(log);
}

int simpanKeFile(const Mahasiswa *data, int jumlah, const Kriteria *k) {
    FILE *fileData = fopen(FILE_DATA, "w");
    FILE *fileHasil = fopen(FILE_HASIL, "w");
    if (!fileData || !fileHasil) {
        if (fileData) fclose(fileData);
        if (fileHasil) fclose(fileHasil);
        return 0;
    }

    fprintf(fileData, "# NRP|NAMA|SEMESTER|IPK|PENGHASILAN|TANGGUNGAN\n");
    fprintf(fileHasil, "KRITERIA|%.2f|%d|%ld\n", k->ipkMin, k->semesterMin, k->penghasilanMax);
    for (const Mahasiswa *p = data; p < data + jumlah; p++) {
        fprintf(fileData, "%s|%s|%d|%.2f|%ld|%d\n",
                p->nrp, p->nama, p->semester, p->ipk,
                p->pendukung.penghasilan, p->pendukung.tanggungan);
        fprintf(fileHasil, "%s|%d|%d|%s\n",
                p->nrp, p->hasil.diproses, p->hasil.memenuhi, p->hasil.alasan);
    }
    fclose(fileData);
    fclose(fileHasil);
    return 1;
}

static int pecah(char *baris, char pemisah, char *bagian[], int maks) {
    int n = 0;
    char *p = baris;
    while (n < maks) {
        bagian[n++] = p;
        char *sep = strchr(p, pemisah);
        if (!sep) break;
        *sep = '\0';
        p = sep + 1;
    }
    for (int i = 0; i < n; i++) trim(bagian[i]);
    return n;
}

int bacaDariFile(Mahasiswa *data, int *jumlah, Kriteria *k, int *barisRusak, int *hasilTerbaca) {
    FILE *fileData = fopen(FILE_DATA, "r");
    if (!fileData) return -1;

    *jumlah = 0;
    *barisRusak = 0;
    *hasilTerbaca = 0;
    char baris[320];

    while (fgets(baris, sizeof(baris), fileData)) {
        trim(baris);
        if (baris[0] == '\0' || baris[0] == '#') continue;

        char *f[7];
        long smt, gaji, tgg;
        float ipk;
        int ok = (pecah(baris, '|', f, 7) == 6) && nrpValid(f[0]) && namaValid(f[1]) &&
                 parseAngka(f[2], &smt) && smt >= 1 && smt <= SEMESTER_MAKS &&
                 parseDesimal(f[3], &ipk) && ipk >= 0.0f && ipk <= 4.0f &&
                 parseAngka(f[4], &gaji) && gaji <= PENGHASILAN_MAKS &&
                 parseAngka(f[5], &tgg) && tgg <= TANGGUNGAN_MAKS &&
                 cariNRP(data, *jumlah, f[0]) == NULL && *jumlah < MAKS;
        if (!ok) {
            (*barisRusak)++;
            continue;
        }
        Mahasiswa *m = data + *jumlah;
        strcpy(m->nrp, f[0]);
        strcpy(m->nama, f[1]);
        m->semester = (int)smt;
        m->ipk = ipk;
        m->pendukung.penghasilan = gaji;
        m->pendukung.tanggungan = (int)tgg;
        resetHasil(m);
        (*jumlah)++;
    }
    fclose(fileData);

    FILE *fileHasil = fopen(FILE_HASIL, "r");
    if (fileHasil) {
        while (fgets(baris, sizeof(baris), fileHasil)) {
            trim(baris);
            if (baris[0] == '\0') continue;
            char *f[5];
            if (pecah(baris, '|', f, 5) != 4) continue;

            if (strcmp(f[0], "KRITERIA") == 0) {
                long smt, gaji;
                float ipk;
                if (parseDesimal(f[1], &ipk) && parseAngka(f[2], &smt) && parseAngka(f[3], &gaji)) {
                    k->ipkMin = ipk;
                    k->semesterMin = (int)smt;
                    k->penghasilanMax = gaji;
                }
                continue;
            }
            Mahasiswa *m = cariNRP(data, *jumlah, f[0]);
            if (m) {
                m->hasil.diproses = (strcmp(f[1], "1") == 0);
                m->hasil.memenuhi = (strcmp(f[2], "1") == 0);
                strncpy(m->hasil.alasan, f[3], sizeof(m->hasil.alasan) - 1);
                m->hasil.alasan[sizeof(m->hasil.alasan) - 1] = '\0';
                (*hasilTerbaca)++;
            }
        }
        fclose(fileHasil);
    }
    return *jumlah;
}

void muatDataContoh(Mahasiswa *data, int *jumlah) {
    static const Mahasiswa contoh[10] = {
        {"3226600011", "Andi Pratama",      4, 3.75f, {3200000L, 2}, {0, 0, ""}},
        {"3226600012", "Siti Rahmawati",    5, 3.20f, {4500000L, 3}, {0, 0, ""}},
        {"3226600013", "Budi Santoso",      3, 3.00f, {5000000L, 1}, {0, 0, ""}},
        {"3226600014", "Citra Lestari",     2, 3.85f, {2500000L, 2}, {0, 0, ""}},
        {"3226600015", "Dimas Wicaksono",   6, 2.85f, {3000000L, 4}, {0, 0, ""}},
        {"3226600016", "Eka Putri Ayu",     4, 3.40f, {7500000L, 1}, {0, 0, ""}},
        {"3226600017", "Fajar Nugroho",     7, 3.60f, {4800000L, 5}, {0, 0, ""}},
        {"3226600018", "Gita Maharani",     1, 2.50f, {6000000L, 2}, {0, 0, ""}},
        {"3226600019", "Hendra Kurniawan",  3, 2.99f, {5000000L, 3}, {0, 0, ""}},
        {"3226600020", "Indah Permatasari", 5, 3.10f, {5000001L, 2}, {0, 0, ""}}
    };
    for (int i = 0; i < 10; i++) data[i] = contoh[i];
    *jumlah = 10;
}

Rekap hitungRekap(const Mahasiswa *data, int jumlah) {
    Rekap r = {jumlah, 0, 0, 0};
    for (const Mahasiswa *p = data; p < data + jumlah; p++) {
        if (!p->hasil.diproses) r.belum++;
        else if (p->hasil.memenuhi) r.memenuhi++;
        else r.tidak++;
    }
    return r;
}

void tulisLaporan(FILE *out, Mahasiswa *data, int jumlah, const Kriteria *k) {
    char garis[66], gajiMax[24];
    memset(garis, '=', 64);
    garis[64] = '\0';
    rupiah(k->penghasilanMax, gajiMax);

    fprintf(out, "%s\n              LAPORAN SELEKSI BEASISWA\n%s\n", garis, garis);
    fprintf(out, "Kriteria seleksi\n");
    fprintf(out, "  IPK minimum           : %.2f\n", k->ipkMin);
    fprintf(out, "  Semester minimum      : %d\n", k->semesterMin);
    fprintf(out, "  Penghasilan maksimum  : %s\n\n", gajiMax);

    if (jumlah == 0) {
        fprintf(out, "Belum ada data mahasiswa.\n");
        return;
    }

    Rekap r = hitungRekap(data, jumlah);
    fprintf(out, "Rekapitulasi\n");
    fprintf(out, "  Total mahasiswa       : %d\n", r.total);
    fprintf(out, "  Memenuhi kriteria     : %d (%.1f%%)\n", r.memenuhi, 100.0 * r.memenuhi / r.total);
    fprintf(out, "  Tidak memenuhi        : %d (%.1f%%)\n", r.tidak, 100.0 * r.tidak / r.total);
    fprintf(out, "  Belum diproses        : %d\n", r.belum);

    float jumlahIpk = 0.0f;
    const Mahasiswa *tertinggi = data, *terendah = data;
    int gagalIpk = 0, gagalSmt = 0, gagalGaji = 0;

    for (const Mahasiswa *p = data; p < data + jumlah; p++) {
        jumlahIpk += p->ipk;
        if (p->ipk > tertinggi->ipk) tertinggi = p;
        if (p->ipk < terendah->ipk) terendah = p;
        if (p->hasil.diproses && !p->hasil.memenuhi) {
            if (!cekIPK(p, k)) gagalIpk++;
            if (!cekSemester(p, k)) gagalSmt++;
            if (!cekPenghasilan(p, k)) gagalGaji++;
        }
    }
    fprintf(out, "  IPK rata-rata         : %.2f\n", jumlahIpk / jumlah);
    fprintf(out, "  IPK tertinggi         : %.2f (%s)\n", tertinggi->ipk, tertinggi->nama);
    fprintf(out, "  IPK terendah          : %.2f (%s)\n\n", terendah->ipk, terendah->nama);

    fprintf(out, "Penyebab tidak memenuhi (satu mahasiswa bisa punya lebih dari satu)\n");
    fprintf(out, "  IPK di bawah minimum  : %d\n", gagalIpk);
    fprintf(out, "  Semester belum cukup  : %d\n", gagalSmt);
    fprintf(out, "  Penghasilan melebihi  : %d\n\n", gagalGaji);

    Mahasiswa *lolos[MAKS];
    int n = 0;
    for (Mahasiswa *p = data; p < data + jumlah; p++)
        if (p->hasil.diproses && p->hasil.memenuhi) lolos[n++] = p;
    urutkanIPK(lolos, n);

    fprintf(out, "Daftar mahasiswa yang memenuhi kriteria (urut IPK)\n");
    if (n == 0) fprintf(out, "  (belum ada)\n");
    for (int i = 0; i < n; i++) {
        fprintf(out, "  %2d. %-11s%-20sIPK %.2f\n", i + 1, lolos[i]->nrp, lolos[i]->nama, lolos[i]->ipk);
    }
    if (r.belum > 0)
        fprintf(out, "\nCatatan: %d mahasiswa belum diproses, jalankan menu 6 dulu.\n", r.belum);
    fprintf(out, "%s\n", garis);
}

void menuLaporan(Mahasiswa *data, int jumlah, const Kriteria *k) {
    printf("\n");
    tulisLaporan(stdout, data, jumlah, k);
    if (jumlah == 0) return;

    char tanya[64];
    sprintf(tanya, "\nSimpan laporan ke file %s?", FILE_LAPORAN);
    if (bacaYaTidak(tanya)) {
        FILE *laporan = fopen(FILE_LAPORAN, "w");
        if (!laporan) {
            printf("Gagal membuat file laporan.\n");
            return;
        }
        tulisLaporan(laporan, data, jumlah, k);
        fclose(laporan);

        laporan = fopen(FILE_LAPORAN, "r");
        int baris = 0;
        char isi[256];
        while (fgets(isi, sizeof(isi), laporan)) baris++;
        fclose(laporan);

        printf("Laporan tersimpan di %s (%d baris).\n", FILE_LAPORAN, baris);
        catatLog("Simpan laporan ke file");
    }
}

/*                       PROGRAM UTAMA                   */

void tampilMenu(int jumlah, int belumDisimpan) {
    printf("\n==================================================\n");
    printf("     SISTEM SELEKSI BEASISWA - MINI PROJECT 2\n");
    printf("==================================================\n");
    printf(" 1. Tambah Data\n 2. Tampilkan Data\n 3. Cari Data\n 4. Ubah Data\n"
           " 5. Hapus Data\n 6. Proses Transaksi (Seleksi)\n 7. Simpan Data\n"
           " 8. Baca Data\n 9. Laporan\n 0. Keluar\n");
    printf("--------------------------------------------------\n");
    printf("Data di memori: %d mahasiswa%s\n", jumlah, belumDisimpan ? "  [belum disimpan]" : "");
}

int main(void) {
    Mahasiswa data[MAKS];
    int jumlah = 0, belumDisimpan = 0;
    Kriteria kriteria = {3.0f, 3, 5000000L};

    int rusak = 0, terbaca = 0;
    int dimuat = bacaDariFile(data, &jumlah, &kriteria, &rusak, &terbaca);
    if (dimuat < 0) {
        muatDataContoh(data, &jumlah);
        belumDisimpan = 1;
        printf("File data belum ada, 10 data contoh dimuat.\n");
    } else {
        printf("%d data dimuat dari %s.\n", dimuat, FILE_DATA);
    }
    catatLog("Program dijalankan");

    char masukan[32], logMsg[64];
    long pilih;
    while (1) {
        tampilMenu(jumlah, belumDisimpan);
        bacaBaris("Pilihan: ", masukan, sizeof(masukan));
        if (!parseAngka(masukan, &pilih) || pilih > 9) {
            printf("Pilihan tidak valid, masukkan angka 0-9.\n");
            continue;
        }

        switch (pilih) {
        case 1:
            if (menuTambah(data, &jumlah)) belumDisimpan = 1;
            break;
        case 2:
            menuTampil(data, jumlah);
            break;
        case 3:
            menuCari(data, jumlah);
            break;
        case 4:
            if (menuUbah(data, jumlah)) belumDisimpan = 1;
            break;
        case 5:
            if (menuHapus(data, &jumlah)) belumDisimpan = 1;
            break;
        case 6:
            if (menuProses(data, jumlah, &kriteria)) belumDisimpan = 1;
            break;
        case 7:
            printf("\n--- SIMPAN DATA KE FILE ---\n");
            if (simpanKeFile(data, jumlah, &kriteria)) {
                printf("%d data pendaftaran disimpan ke %s\n", jumlah, FILE_DATA);
                printf("Hasil seleksi disimpan ke %s\n", FILE_HASIL);
                belumDisimpan = 0;
                sprintf(logMsg, "Simpan %d data ke file", jumlah);
                catatLog(logMsg);
            } else {
                printf("Gagal menulis file, periksa folder program.\n");
            }
            break;
        case 8:
            printf("\n--- BACA DATA DARI FILE ---\n");
            if (belumDisimpan && !bacaYaTidak("Ada perubahan yang belum disimpan, tetap baca dari file?"))
                break;
            dimuat = bacaDariFile(data, &jumlah, &kriteria, &rusak, &terbaca);
            if (dimuat < 0) {
                printf("File %s tidak ditemukan. Simpan data dulu lewat menu 7.\n", FILE_DATA);
            } else {
                printf("%d data berhasil dibaca dari %s\n", dimuat, FILE_DATA);
                printf("%d hasil seleksi dibaca dari %s\n", terbaca, FILE_HASIL);
                if (rusak > 0) printf("%d baris dilewati karena formatnya salah.\n", rusak);
                belumDisimpan = 0;
                sprintf(logMsg, "Baca %d data dari file", dimuat);
                catatLog(logMsg);
            }
            break;
        case 9:
            menuLaporan(data, jumlah, &kriteria);
            break;
        case 0:
            if (belumDisimpan && bacaYaTidak("Ada perubahan yang belum disimpan. Simpan sekarang?")) {
                if (simpanKeFile(data, jumlah, &kriteria)) printf("Data tersimpan.\n");
                else printf("Gagal menyimpan data.\n");
            }
            catatLog("Program selesai");
            printf("\nProgram selesai. Terima kasih.\n");
            return 0;
        }
    }
}