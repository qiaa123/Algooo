#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_AKUN "akun_titik.txt"

// ===============================
// FUNGSI INPUT
// ===============================

void inputLine(char text[], int size) {
    fgets(text, size, stdin);
    text[strcspn(text, "\n")] = '\0';
}

// ===============================
// CEK USERNAME
// ===============================

int cekUsername(char username[]) {
    FILE *fp;
    char user[50], pass[50];

    fp = fopen(FILE_AKUN, "r");

    if (fp == NULL) {
        return 0;
    }

    while (fscanf(fp, "%49[^|]|%49[^\n]\n",
                  user, pass) == 2) {

        if (strcmp(user, username) == 0) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

// ===============================
// REGISTER
// ===============================

void registerUser() {
    FILE *fp;

    char username[50];
    char password[50];

    printf("\n=================================\n");
    printf("          REGISTER TITIK\n");
    printf("=================================\n");

    printf("Masukkan Username : ");
    inputLine(username, sizeof(username));

    printf("Masukkan Password : ");
    inputLine(password, sizeof(password));

    if (strlen(username) == 0 ||
        strlen(password) == 0) {

        printf("\nUsername dan password tidak boleh kosong!\n");
        return;
    }

    if (strchr(username, '|') != NULL ||
        strchr(password, '|') != NULL) {

        printf("\nKarakter | tidak boleh digunakan!\n");
        return;
    }

    if (cekUsername(username)) {
        printf("\nUsername sudah digunakan!\n");
        return;
    }

    fp = fopen(FILE_AKUN, "a");

    if (fp == NULL) {
        printf("\nGagal membuka file!\n");
        return;
    }

    fprintf(fp, "%s|%s\n", username, password);

    fclose(fp);

    printf("\nRegister berhasil!\n");
    printf("Silakan login menggunakan akun Anda.\n");
}

// ===============================
// LOGIN
// ===============================

int loginUser() {
    FILE *fp;

    char username[50];
    char password[50];

    char user[50];
    char pass[50];

    int ditemukan = 0;

    printf("\n=================================\n");
    printf("            LOGIN TITIK\n");
    printf("=================================\n");

    printf("Username : ");
    inputLine(username, sizeof(username));

    printf("Password : ");
    inputLine(password, sizeof(password));

    fp = fopen(FILE_AKUN, "r");

    if (fp == NULL) {
        printf("\nBelum ada akun. Silakan register!\n");
        return 0;
    }

    while (fscanf(fp, "%49[^|]|%49[^\n]\n",
                  user, pass) == 2) {

        if (strcmp(user, username) == 0 &&
            strcmp(pass, password) == 0) {

            ditemukan = 1;
            break;
        }
    }

    fclose(fp);

    if (ditemukan) {
        printf("\nLogin berhasil!\n");
        printf("Selamat datang, %s!\n", username);
        return 1;
    }

    printf("\nUsername atau password salah!\n");

    return 0;
}

// ===============================
// DATA MINIMAL PENGGUNA
// ===============================

void dataPengguna() {
    char status[50];
    char inputUsia[10];
    int usia;

    printf("\n=================================\n");
    printf("         DATA PENGGUNA\n");
    printf("=================================\n");

    printf("Masukkan usia : ");
    inputLine(inputUsia, sizeof(inputUsia));

    usia = atoi(inputUsia);

    if (usia < 1 || usia > 120) {
        printf("\nUsia tidak valid!\n");
        return;
    }

    printf("Status pengguna : ");
    inputLine(status, sizeof(status));

    printf("\nData berhasil dimasukkan!\n");
    printf("Usia  : %d tahun\n", usia);
    printf("Status: %s\n", status);

    printf("\nSelanjutnya pengguna dapat mengisi TITIK Scale.\n");
    printf("Modul kuesioner akan dibuat pada tahap berikutnya.\n");
}

// ===============================
// HALAMAN UTAMA
// ===============================

void halamanUtama(char username[]) {
    int pilihan;

    do {
        printf("\n=================================\n");
        printf("          TITIK APPLICATION\n");
        printf("=================================\n");

        printf("Halo, %s!\n", username);

        printf("\n1. Mulai Pengukuran TITIK\n");
        printf("2. Logout\n");

        printf("\nPilih menu: ");
        scanf("%d", &pilihan);
        getchar();

        switch (pilihan) {

            case 1:
                printf("\n=================================\n");
                printf("       SELAMAT DATANG DI TITIK\n");
                printf("=================================\n");

                printf("TITIK merupakan alat refleksi diri.\n");
                printf("Hasilnya bukan diagnosis psikologis.\n");

                dataPengguna();
                break;

            case 2:
                printf("\nAnda berhasil logout.\n");
                break;

            default:
                printf("\nPilihan tidak tersedia!\n");
        }

    } while (pilihan != 2);
}

// ===============================
// MAIN PROGRAM
// ===============================

int main() {
    int pilihan;
    int berhasilLogin;

    char username[50];

    do {
        printf("\n=================================\n");
        printf("          TITIK SYSTEM\n");
        printf("=================================\n");

        printf("1. Register\n");
        printf("2. Login\n");
        printf("3. Keluar\n");

        printf("\nMasukkan pilihan: ");
        scanf("%d", &pilihan);
        getchar();

        switch (pilihan) {

            case 1:
                registerUser();
                break;

            case 2:
                berhasilLogin = loginUser();

                if (berhasilLogin) {
                    printf("\nMasukkan kembali username: ");
                    inputLine(username, sizeof(username));

                    halamanUtama(username);
                }
                break;

            case 3:
                printf("\nTerima kasih telah menggunakan TITIK!\n");
                break;

            default:
                printf("\nPilihan tidak valid!\n");
        }

    } while (pilihan != 3);

    return 0;
}
