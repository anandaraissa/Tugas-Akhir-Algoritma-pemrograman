// ==========================================
// 1. LIBRARY DAN NAMESPACE
// Library (<iostream>, <iomanip>, <string>, <limits>) digunakan untuk fungsi I/O, manipulasi format, string, dan limit tipe data.
// Namespace (using namespace std;) digunakan agar kita bisa menggunakan objek seperti cout, cin, dan string tanpa prefiks std::
// ==========================================
#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
#include <cstdlib>
using namespace std;

// ==========================================
// 11. STRUCT
// Struct (Struktur Data) digunakan untuk mengelompokkan beberapa variabel dengan tipe data berbeda (string) ke dalam satu kesatuan (Riwayat).
// ==========================================
struct Riwayat {
    // 12. STRING: Tipe data teks untuk menyimpan kata atau kalimat.
    string jenis;
    string detail;
    string hasil;
};

// ==========================================
// 10. ARRAY
// Array (dataRiwayat) digunakan untuk menyimpan sekumpulan data dengan tipe data yang sama (Struct Riwayat) hingga maksimal 100 elemen.
// ==========================================
Riwayat dataRiwayat[100];
int jumlahRiwayat = 0; // 2. Variabel dan tipe data (int)

// Penanda jika pengguna memasukkan huruf pada kolom yang harus berisi angka.
bool inputSalah = false;

// ==========================================
// NAVIGASI HALAMAN (PAGE) PADA TERMINAL
// ==========================================

// Membersihkan layar agar setiap menu tampil seperti halaman baru.
void bersihkanLayar() {
#ifdef _WIN32
    system("cls");    // Windows
#else
    system("clear");  // Linux / macOS
#endif
}

// Menahan halaman sampai pengguna menekan Enter.
void tungguEnter() {
    cout << "\nTekan Enter untuk kembali ke halaman utama...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void selesaiHalaman() {
    tungguEnter();
    bersihkanLayar();
}

// ==========================================
// 8. FUNCTION ATAU FUNGSI
// Fungsi adalah blok kode yang dapat digunakan kembali.
// 9. PARAMETER DAN NILAI KEMBALIAN FUNGSI:
// - Parameter: string pesan (data yang diterima fungsi saat dipanggil).
// - Nilai Kembalian: double (mengembalikan nilai angka desimal ke pemanggil fungsi).
// ==========================================
double inputAngka(string pesan) {
    double nilai;

    cout << pesan;

    if (cin >> nilai && nilai >= 0) {
        return nilai;
    }

    // Jika input berupa huruf atau format angka tidak valid,
    // bersihkan buffer dan beri tanda agar halaman aktif dibatalkan.
    cout << "\nInput harus berupa angka. Kembali ke halaman utama...\n";
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    inputSalah = true;
    return 0;
}

int inputPilihan(string pesan, int min, int max) {
    int pilihan;

    cout << pesan;

    if (cin >> pilihan && pilihan >= min && pilihan <= max) {
        return pilihan;
    }

    cout << "\nInput pilihan tidak valid. Kembali ke halaman utama...\n";
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    inputSalah = true;
    return 0;
}

// ==========================================
// 8. Function (Fungsi tanpa nilai kembalian / void)
// 9. Parameter fungsi: menerima 3 parameter bertipe string.
// ==========================================
void simpanRiwayat(string jenis, string detail, string hasil) {

    // 5. Percabangan if-else: Mengecek apakah kapasitas array riwayat masih tersedia (< 100).
    if (jumlahRiwayat < 100) {
        // Mengisi data ke dalam array of struct
        dataRiwayat[jumlahRiwayat].jenis = jenis;
        dataRiwayat[jumlahRiwayat].detail = detail;
        dataRiwayat[jumlahRiwayat].hasil = hasil;

        // 4. Operator aritmatika (++) untuk menambah jumlah riwayat
        jumlahRiwayat++;
    }
    else {
        cout << "\nRiwayat sudah penuh!\n";
    }
}

// ==========================================
// 1. PEMERIKSAAN RESISTOR
// ==========================================
void periksaResistor() {
    inputSalah = false;

    // 2. Variabel dan tipe data double
    double nominal, pengukuran, toleransi;
    double batasMin, batasMax;

    // 12. String untuk menyimpan status hasil
    string hasil;

    cout << "\n==========================================\n";
    cout << "          PEMERIKSAAN RESISTOR\n";
    cout << "==========================================\n";

    nominal = inputAngka("Masukkan nilai nominal (Ohm) : ");
    if (inputSalah) return;
    toleransi = inputAngka("Masukkan toleransi (%)     : ");
    if (inputSalah) return;
    
    // 5. Percabangan if dengan operator logika (||) dan perbandingan (<=, >)
    if (nominal <= 0 || toleransi > 100) {
        cout << "\nNilai nominal atau toleransi tidak valid!\n";
        selesaiHalaman();
        return;
    }

    pengukuran = inputAngka("Masukkan hasil pengukuran  : ");
    if (inputSalah) return;

    // 4. Operator aritmatika (*, -) untuk menghitung batas toleransi minimum dan maksimum
    batasMin = nominal - (nominal * toleransi / 100);
    batasMax = nominal + (nominal * toleransi / 100);

    // Manipulasi output (mengatur angka desimal di belakang koma)
    cout << fixed << setprecision(2);

    cout << "\n========== HASIL PEMERIKSAAN ==========\n";
    cout << "Nilai nominal       : " << nominal << " Ohm\n";
    cout << "Nilai pengukuran    : " << pengukuran << " Ohm\n";
    cout << "Toleransi           : " << toleransi << " %\n";
    cout << "Batas minimum       : " << batasMin << " Ohm\n";
    cout << "Batas maksimum      : " << batasMax << " Ohm\n";

    // 5. Percabangan if-else majemuk untuk menentukan status komponen
    if (pengukuran >= batasMin && pengukuran <= batasMax) {
        hasil = "NORMAL";
    }
    else if (pengukuran == 0) { // Operator perbandingan (==)
        hasil = "TERINDIKASI SHORT";
    }
    else {
        hasil = "DI LUAR TOLERANSI";
    }

    cout << "\nSTATUS KOMPONEN : " << hasil << endl;

    // Memanggil fungsi simpanRiwayat dengan konversi string (12. String & Fungsi)
    simpanRiwayat(
        "Resistor",
        "Nominal: " + to_string(nominal) +
        " Ohm, Ukur: " + to_string(pengukuran) + " Ohm",
        hasil
    );

    // Tampilkan halaman hasil sampai pengguna menekan Enter.
    selesaiHalaman();
}

// ==========================================
// 2. PEMERIKSAAN KAPASITOR
// ==========================================
void periksaKapasitor() {
    inputSalah = false;

    double nominal, pengukuran, toleransi;
    double batasMin, batasMax;
    string hasil;

    cout << "\n==========================================\n";
    cout << "         PEMERIKSAAN KAPASITOR\n";
    cout << "==========================================\n";

    cout << "Satuan nilai menggunakan mikrofarad (uF).\n";

    nominal = inputAngka("Masukkan nilai nominal (uF) : ");
    if (inputSalah) return;
    toleransi = inputAngka("Masukkan toleransi (%)      : ");
    if (inputSalah) return;

    if (nominal <= 0 || toleransi > 100) {
        cout << "\nNilai nominal atau toleransi tidak valid!\n";
        selesaiHalaman();
        return;
    }

    pengukuran = inputAngka("Masukkan hasil pengukuran   : ");
    if (inputSalah) return;

    // 4. Operator aritmatika
    batasMin = nominal - (nominal * toleransi / 100);
    batasMax = nominal + (nominal * toleransi / 100);

    cout << fixed << setprecision(2);

    cout << "\n========== HASIL PEMERIKSAAN ==========\n";
    cout << "Nilai nominal       : " << nominal << " uF\n";
    cout << "Nilai pengukuran    : " << pengukuran << " uF\n";
    cout << "Toleransi           : " << toleransi << " %\n";
    cout << "Batas minimum       : " << batasMin << " uF\n";
    cout << "Batas maksimum      : " << batasMax << " uF\n";

    // 5. Percabangan if-else
    if (pengukuran >= batasMin && pengukuran <= batasMax) {
        hasil = "NORMAL";
    }
    else if (pengukuran == 0) {
        hasil = "TIDAK TERDETEKSI KAPASITANSINYA";
    }
    else {
        hasil = "DI LUAR TOLERANSI";
    }

    cout << "\nSTATUS KOMPONEN : " << hasil << endl;

    simpanRiwayat(
        "Kapasitor",
        "Nominal: " + to_string(nominal) +
        " uF, Ukur: " + to_string(pengukuran) + " uF",
        hasil
    );

    // Tampilkan halaman hasil sampai pengguna menekan Enter.
    selesaiHalaman();
}

// ==========================================
// 3. PEMERIKSAAN DIODA
// ==========================================
void periksaDioda() {
    inputSalah = false;

    double teganganMaju;
    int kondisiBalik;
    string hasil;

    cout << "\n==========================================\n";
    cout << "           PEMERIKSAAN DIODA\n";
    cout << "==========================================\n";

    cout << "Pengujian untuk dioda silikon.\n";
    cout << "Gunakan mode diode pada multimeter.\n\n";

    teganganMaju = inputAngka(
        "Masukkan tegangan maju (Volt) : "
    );
    if (inputSalah) return;

    kondisiBalik = inputPilihan(
        "Apakah dioda menghantar saat dibalik?\n"
        "1. Ya\n"
        "2. Tidak\n"
        "Pilihan : ", 1, 2
    );
    if (inputSalah) return;

    cout << "\n========== HASIL PEMERIKSAAN ==========\n";
    cout << "Tegangan maju : " << teganganMaju << " V\n";

    // 5. Percabangan if-else dengan operator logika (||)
    if (kondisiBalik == 1 || teganganMaju < 0.1) {
        hasil = "TERINDIKASI SHORT";
    }
    else if (teganganMaju >= 1.5) {
        hasil = "TERINDIKASI PUTUS";
    }
    else if (teganganMaju >= 0.5 && teganganMaju <= 0.8) {
        hasil = "NORMAL";
    }
    else {
        hasil = "KONDISI TIDAK NORMAL / PERLU PEMERIKSAAN LANJUT";
    }

    cout << "Status komponen : " << hasil << endl;

    simpanRiwayat(
        "Dioda",
        "Tegangan maju: " + to_string(teganganMaju) + " V",
        hasil
    );

    // Tampilkan halaman hasil sampai pengguna menekan Enter.
    selesaiHalaman();
}

// ==========================================
// 4. PEMERIKSAAN TRANSISTOR
// ==========================================
void periksaTransistor() {
    inputSalah = false;

    double teganganBE, teganganBC;
    int balikBE, balikBC;
    string hasil;

    cout << "\n==========================================\n";
    cout << "        PEMERIKSAAN TRANSISTOR\n";
    cout << "==========================================\n";

    cout << "Pengujian untuk transistor silikon.\n";
    cout << "Gunakan mode diode pada multimeter.\n";
    cout << "Ukur sambungan sesuai jenis dan polaritas transistor.\n\n";

    teganganBE = inputAngka(
        "Tegangan maju Base-Emitter (V) : "
    );
    if (inputSalah) return;

    teganganBC = inputAngka(
        "Tegangan maju Base-Collector (V) : "
    );
    if (inputSalah) return;

    balikBE = inputPilihan(
        "\nApakah sambungan Base-Emitter menghantar saat dibalik?\n"
        "1. Ya\n"
        "2. Tidak\n"
        "Pilihan : ", 1, 2
    );
    if (inputSalah) return;

    balikBC = inputPilihan(
        "\nApakah sambungan Base-Collector menghantar saat dibalik?\n"
        "1. Ya\n"
        "2. Tidak\n"
        "Pilihan : ", 1, 2
    );
    if (inputSalah) return;

    cout << "\n========== HASIL PEMERIKSAAN ==========\n";
    cout << "Tegangan Base-Emitter    : " << teganganBE << " V\n";
    cout << "Tegangan Base-Collector  : " << teganganBC << " V\n";

    // 5. Percabangan if-else kompleks dengan operator logika (||, &&)
    if (balikBE == 1 || balikBC == 1 ||
        teganganBE < 0.1 || teganganBC < 0.1) {

        hasil = "TERINDIKASI SHORT";
    }
    else if (teganganBE >= 1.5 || teganganBC >= 1.5) {

        hasil = "TERINDIKASI PUTUS";
    }
    else if (
        teganganBE >= 0.5 && teganganBE <= 0.8 &&
        teganganBC >= 0.5 && teganganBC <= 0.8
    ) {

        hasil = "NORMAL";
    }
    else {
        hasil = "KONDISI TIDAK NORMAL / PERLU PEMERIKSAAN LANJUT";
    }

    cout << "\nSTATUS KOMPONEN : " << hasil << endl;

    simpanRiwayat(
        "Transistor",
        "VBE: " + to_string(teganganBE) +
        " V, VBC: " + to_string(teganganBC) + " V",
        hasil
    );

    // Tampilkan halaman hasil sampai pengguna menekan Enter.
    selesaiHalaman();
}

// ==========================================
// 5. RIWAYAT PEMERIKSAAN
// ==========================================
void tampilkanRiwayat() {

    cout << "\n==========================================\n";
    cout << "          RIWAYAT PEMERIKSAAN\n";
    cout << "==========================================\n";

    if (jumlahRiwayat == 0) {
        cout << "Belum ada data pemeriksaan.\n";
        selesaiHalaman();
        return;
    }

    // ==========================================
    // 7. PERULANGAN FOR
    // Digunakan untuk menampilkan seluruh elemen data di dalam Array (dataRiwayat) secara berurutan.
    // ==========================================
    for (int i = 0; i < jumlahRiwayat; i++) {

        cout << "\nPemeriksaan ke-" << i + 1 << endl;

        // Mengakses atribut di dalam Struct melalui Array
        cout << "Jenis komponen : " << dataRiwayat[i].jenis << endl;
        cout << "Detail         : " << dataRiwayat[i].detail << endl;
        cout << "Hasil          : " << dataRiwayat[i].hasil << endl;

        cout << "------------------------------------------\n";
    }

    cout << "\nTotal pemeriksaan : " << jumlahRiwayat << endl;

    // Kembali ke halaman utama setelah riwayat selesai dilihat.
    selesaiHalaman();
}

// ==========================================
// PROGRAM UTAMA (Fungsi utama main)
// ==========================================
int main() {

    int pilihan;

    // ==========================================
    // 7. PERULANGAN DO-WHILE
    // Perulangan ini memastikan menu utama minimal dijalankan sekali, dan akan terus berulang selama pengguna tidak memilih menu Keluar (pilihan != 6).
    // ==========================================
    do {
        // Tampilkan halaman utama dari layar yang bersih.
        bersihkanLayar();

        cout << "\n";
        cout << "==========================================\n";
        cout << "    IDENTIFIKASI KOMPONEN ELEKTRONIKA     \n";
        cout << "==========================================\n";

        cout << "\n";
        cout << "  1. Pemeriksaan Resistor\n";
        cout << "  2. Pemeriksaan Kapasitor\n";
        cout << "  3. Pemeriksaan Dioda\n";
        cout << "  4. Pemeriksaan Transistor\n";
        cout << "  5. Riwayat Pemeriksaan\n";
        cout << "  6. Keluar\n";

        cout << "\n";
        cout << "==========================================\n";

        pilihan = inputPilihan(
            "Masukkan pilihan Anda : ", 1, 6
        );

        if (inputSalah) {
            inputSalah = false;
            continue;
        }

        // ==========================================
        // 6. PERCABANGAN SWITCH-CASE
        // Digunakan untuk mengarahkan alur program berdasarkan pilihan menu yang dimasukkan oleh pengguna.
        // ==========================================
        switch (pilihan) {

            case 1:
                bersihkanLayar();
                periksaResistor(); // Memanggil fungsi
                break;

            case 2:
                bersihkanLayar();
                periksaKapasitor();
                break;

            case 3:
                bersihkanLayar();
                periksaDioda();
                break;

            case 4:
                bersihkanLayar();
                periksaTransistor();
                break;

            case 5:
                bersihkanLayar();
                tampilkanRiwayat();
                break;

            case 6:
                bersihkanLayar();
                cout << "\n==========================================\n";
                cout << "Terima kasih telah menggunakan program!\n";
                cout << "==========================================\n";
                break;

            default: // Menangani pilihan di luar case yang tersedia
                cout << "\nPilihan tidak tersedia!\n";
                break;
        }

    } while (pilihan != 6); // Kondisi perulangan do-while

    return 0; // Mengakhiri program utama
}