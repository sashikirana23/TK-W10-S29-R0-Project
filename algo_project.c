// GROUP 4
// HANS PRANATA KARO SEKALI (2802673402)
// DEVI ANGGITA AMBARWATI (2802677003)
// MUHAMMAD AGI SAPUTRA (2802680710)
// SASHI KIRANA SEKAR IRAWAN (2802685516)
// RIFQY ZACKY ARIADHY (2802686424)

// Tugas algo_project.c

#include <stdio.h>  // Library untuk fungsi input/output standar (printf, scanf, fopen, dll)
#include <stdlib.h> // Library untuk fungsi umum seperti malloc, free, dll (tidak dipakai tapi umum disertakan)
#include <string.h> // Library untuk fungsi manipulasi string seperti strcpy, strcmp, dll

#define MAX 100 // Mendefinisikan nilai maksimum data (jumlah buku dan history) sebanyak 100

// Struktur untuk menyimpan data buku
typedef struct
{
    char kode[10];  // Kode buku (otomatis, contoh: BK001)
    char nama[50];  // Nama buku
    char jenis[30]; // Jenis buku (misal: Fiksi, Pelajaran, dll)
    int harga;      // Harga buku
} Buku;

Buku daftarBuku[MAX]; // Array untuk menyimpan daftar buku
int jumlahBuku = 0;   // Variabel penghitung jumlah data buku saat ini

// Struktur untuk menyimpan history penjualan
char history[MAX][100]; // Array 2 dimensi untuk menyimpan history transaksi sebagai string
int jumlahHistory = 0;  // Variabel penghitung jumlah history saat ini

// Fungsi untuk membaca data dari file databuku.txt saat program pertama kali dijalankan
void bacaDataBuku()
{
    FILE *file = fopen("databuku.txt", "r"); // Membuka file dalam mode baca
    if (file != NULL)
    { // Jika file berhasil dibuka
        while (fscanf(file, "%[^#]#%[^#]#%[^#]#%d\n",
                      daftarBuku[jumlahBuku].kode,
                      daftarBuku[jumlahBuku].nama,
                      daftarBuku[jumlahBuku].jenis,
                      &daftarBuku[jumlahBuku].harga) != EOF)
        {                 // Membaca data hingga akhir file
            jumlahBuku++; // Tambahkan jumlah buku setiap kali data berhasil dibaca
        }
        fclose(file); // Tutup file setelah dibaca
    }
}

// Fungsi untuk menyimpan data buku kembali ke file saat program keluar
void simpanDataBuku()
{
    FILE *file = fopen("databuku.txt", "w"); // Membuka file dalam mode tulis (overwrite)
    for (int i = 0; i < jumlahBuku; i++)
    {
        fprintf(file, "%s#%s#%s#%d\n", daftarBuku[i].kode,
                daftarBuku[i].nama,
                daftarBuku[i].jenis,
                daftarBuku[i].harga); // Menulis data buku ke file
    }
    fclose(file); // Tutup file setelah ditulis
}

// Fungsi untuk membuat kode buku otomatis, contoh: BK001, BK002, dst.
void buatKode(char *kode)
{
    sprintf(kode, "BK%03d", jumlahBuku + 1); // Format kode dengan 3 digit angka
}

// Fungsi untuk menambahkan data buku baru
void inputBuku()
{
    Buku b;
    getchar();        // Menghapus karakter newline sisa input sebelumnya
    buatKode(b.kode); // Generate kode otomatis
    printf("Nama Buku     : ");
    fgets(b.nama, sizeof(b.nama), stdin); // Input nama buku
    b.nama[strcspn(b.nama, "\n")] = '\0'; // Hapus newline di akhir input

    printf("Jenis Buku    : ");
    fgets(b.jenis, sizeof(b.jenis), stdin); // Input jenis buku
    b.jenis[strcspn(b.jenis, "\n")] = '\0'; // Hapus newline

    printf("Harga Buku    : ");
    scanf("%d", &b.harga); // Input harga buku

    daftarBuku[jumlahBuku++] = b; // Simpan data buku ke array dan tambah jumlah buku

    // Tambahkan aktivitas ke history
    sprintf(history[jumlahHistory++], "Input Buku: %s (%s)", b.nama, b.kode);
    printf(">> Buku berhasil ditambahkan.\n");
}

// Fungsi untuk menampilkan semua history transaksi
void viewHistory()
{
    if (jumlahHistory == 0)
    { // Jika belum ada history
        printf(">> Belum ada history.\n");
        return;
    }
    for (int i = 0; i < jumlahHistory; i++)
    {
        printf("%d. %s\n", i + 1, history[i]); // Tampilkan semua history
    }
}

// Fungsi untuk menampilkan seluruh data buku
void viewBuku()
{
    if (jumlahBuku == 0)
    { // Jika belum ada data buku
        printf(">> Belum ada data buku.\n");
        return;
    }
    for (int i = 0; i < jumlahBuku; i++)
    {
        printf("%d. [%s] %s - %s - Rp %d\n",
               i + 1, daftarBuku[i].kode, daftarBuku[i].nama,
               daftarBuku[i].jenis, daftarBuku[i].harga); // Tampilkan data buku satu per satu
    }
}

// Fungsi untuk menghapus history berdasarkan index yang dipilih user
void deleteHistory()
{
    viewHistory(); // Tampilkan semua history
    if (jumlahHistory == 0)
        return;

    int index;
    printf("Pilih index yang ingin dihapus: ");
    scanf("%d", &index); // Input index yang ingin dihapus

    if (index < 1 || index > jumlahHistory)
    { // Validasi index
        printf(">> Index tidak valid.\n");
        return;
    }

    // Geser semua data setelah index ke atas
    for (int i = index - 1; i < jumlahHistory - 1; i++)
    {
        strcpy(history[i], history[i + 1]);
    }
    jumlahHistory--; // Kurangi jumlah history
    printf(">> Data Successfully delete..\n");
}

// Fungsi untuk menghapus buku berdasarkan index
void deleteBuku()
{
    viewBuku(); // Tampilkan daftar buku
    if (jumlahBuku == 0)
        return;

    int index;
    printf("Pilih index buku yang ingin dihapus: ");
    scanf("%d", &index); // Input index yang ingin dihapus

    if (index < 1 || index > jumlahBuku)
    { // Validasi index
        printf(">> Index tidak valid.\n");
        return;
    }

    // Tambahkan ke history penghapusan
    sprintf(history[jumlahHistory++], "Hapus Buku: %s (%s)",
            daftarBuku[index - 1].nama,
            daftarBuku[index - 1].kode);

    // Geser semua data buku setelah index ke atas
    for (int i = index - 1; i < jumlahBuku - 1; i++)
    {
        daftarBuku[i] = daftarBuku[i + 1];
    }
    jumlahBuku--; // Kurangi jumlah buku
    printf(">> Data Successfully delete..\n");
}

// Fungsi utama (entry point) program
int main()
{
    int pilihan;

    bacaDataBuku(); // Membaca file databuku.txt saat pertama dijalankan

    // Perulangan menu hingga user memilih keluar (pilihan 6)
    do
    {
        // Tampilkan menu
        printf("\n==== MENU TOKO BUKU ====\n");
        printf("1. Input Buku\n");
        printf("2. View History\n");
        printf("3. View Buku\n");
        printf("4. Delete History\n");
        printf("5. Delete Buku\n");
        printf("6. Exit\n");
        printf("========================\n");
        printf("Pilih menu (1-6): ");
        scanf("%d", &pilihan); // Input pilihan user

        // Eksekusi pilihan user menggunakan switch-case
        switch (pilihan)
        {
        case 1:
            inputBuku();
            break;
        case 2:
            viewHistory();
            break;
        case 3:
            viewBuku();
            break;
        case 4:
            deleteHistory();
            break;
        case 5:
            deleteBuku();
            break;
        case 6:
            simpanDataBuku(); // Simpan data buku ke file saat keluar
            printf(">> Data disimpan ke databuku.txt\n");
            printf(">> Program selesai.\n");
            break;
        default:
            printf(">> Pilihan tidak valid.\n");
        }

    } while (pilihan != 6); // Ulangi selama pilihan bukan 6 (Exit)

    return 0; // Program selesai
}
