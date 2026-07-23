# 📘 Bab Khusus: Fungsi (Si Kotak Ajaib)

Selamat datang di bab yang akan mengubah cara kalian menulis kode! Di sini kita akan belajar bagaimana cara membuat program yang rapi, efisien, dan tidak membuat pusing.

---

## 1. Kenapa Harus Pakai Fungsi? (Analogi Remote TV) 📺

Bayangkan jika kalian ingin menonton TV. Apakah kalian harus membuka casing TV, menyambungkan kabel secara manual, dan mencari sinyal frekuensi setiap kali ingin mengganti channel? **Tentu tidak!**

Kalian cukup menekan **satu tombol** di remote. Di balik tombol "Volume Up", ada rangkaian proses rumit yang terjadi, tapi kalian tidak perlu tahu itu. Kalian cukup tahu: 
> **Tekan tombol -> Volume naik.**

Itulah **Fungsi**. Fungsi adalah sekumpulan perintah yang kita bungkus menjadi satu nama. Tujuannya:
*   **Malas itu Produktif:** Kita tidak perlu menulis kode yang sama berulang-ulang.
*   **Kode Rapi:** Program jadi lebih enak dibaca (tidak berantakan seperti spageti).
*   **Mudah Diperbaiki:** Jika ada yang salah, kita cukup memperbaiki satu fungsi saja.

---

## 2. Anatomi Fungsi (Analogi Mesin Pembuat Jus) 🍹

Bayangkan sebuah mesin pembuat jus. Untuk membangun mesin ini di dalam kode C++, kita butuh 4 komponen utama:

1.  **Tipe Hasil (Return Type):** Apa yang keluar dari mesin? (Contoh: Segelas Jus).
2.  **Nama Fungsi:** Apa nama tombolnya? (Contoh: `buatJus`).
3.  **Bahan Baku (Parameter):** Apa yang perlu dimasukkan ke dalam mesin? (Contoh: Buah Mangga).
4.  **Isi Fungsi (Body):** Apa yang dilakukan mesin di dalam? (Contoh: Memutar pisau blender).

### Sintaks Dasar C++:
```cpp
tipe_hasil nama_fungsi(bahan_baku) {
    // 1. Proses dilakukan di sini
    // 2. Berikan hasil akhirnya
    return hasil;
}


3. Dua Jenis "Asisten" (Fungsi) 🤝

Dalam pemrograman, kita bisa menganggap fungsi sebagai asisten pribadi. Ada dua tipe asisten:
A. Si "Tukang Lapor" (Fungsi dengan Return)

Dia melakukan tugas, lalu memberikan hasilnya kembali kepada kalian.

    Contoh: Kalian menyuruh asisten menghitung total belanjaan, dia kembali dan berkata, "Totalnya Rp50.000, Kak."

    Ciri: Menggunakan tipe data (int, double, string) dan diakhiri dengan kata kunci return.

B. Si "Tukang Kerja" (Fungsi Void)

Dia melakukan tugas, tapi tidak memberikan barang apa pun kembali ke tangan kalian. Dia hanya melakukan aksi sampai selesai.

    Contoh: Kalian menyuruh asisten menyapu lantai. Dia menyapu, lalu diam saja setelah bersih. Dia tidak membawakan "hasil sapuan" ke kalian.

    Ciri: Diawali dengan kata kunci void.

4. Parameter: "Si Pemberi Info" 📝

Fungsi bisa jadi sangat pintar jika kita beri Parameter. Parameter adalah informasi tambahan yang kita berikan ke fungsi agar dia tahu apa yang harus dikerjakan secara spesifik.

Analogi:
Jika kalian punya fungsi masak(), dia akan bingung mau masak apa. Tapi jika kalian buat masak(bahan), kalian bisa memanggilnya dengan fleksibel:

    masak("Mie Instan")

    masak("Telor Ceplok")

5. Studi Kasus: Kalkulator Luas & Robot Penjaga 🤖

Mari kita lihat bagaimana fungsi bekerja dalam kode nyata. Kita akan membuat satu asisten untuk menghitung luas dan satu asisten untuk menyapa.

#include <iostream>
using namespace std;

// --- 1. Fungsi Tipe "Tukang Lapor" ---
// Fungsi ini menerima 'sisi' dan mengembalikan hasil perkaliannya
int hitungLuasPersegi(int sisi) {
    int luas = sisi * sisi;
    return luas; 
}

// --- 2. Fungsi Tipe "Tukang Kerja" ---
// Fungsi ini hanya bertugas mencetak teks di layar
void sapaPeserta(string nama) {
    cout << "Halo " << nama << "! Selamat belajar OSN Informatika." << endl;
}

int main() {
    // Memanggil fungsi void
    sapaPeserta("Calon Juara");

    int s;
    cout << "Masukkan panjang sisi: ";
    cin >> s;

    // Memanggil fungsi return dan menyimpan hasilnya di variabel
    int hasilAkhir = hitungLuasPersegi(s);

    cout << "Luas persegi kamu adalah: " << hasilAkhir << endl;

    return 0;
}
