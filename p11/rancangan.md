# Rancangan Top-Down: Sistem Manajemen Laundry

## 1. Masalah dan Pengguna

Petugas laundry melayani pelanggan secara berurutan melalui antarmuka terminal berbasis teks untuk mencatat cucian masuk, menandai cucian yang sudah selesai diproses, mencatat pengambilan cucian oleh pelanggan, serta melihat rekapitulasi harian. Pengguna sistem adalah satu orang petugas laundry yang mengoperasikan program secara interaktif di terminal. Proses dianggap berhasil apabila setiap pesanan tercatat dengan valid, status pesanan berubah sesuai alur, dan rekap harian menampilkan jumlah pesanan, berat, status, serta total biaya yang akurat.

## 2. Data

Program menggunakan kapasitas tetap `MAKS = 20` di dalam `main` dan variabel `jumlah` untuk mencatat jumlah data aktif saat ini. Larik sejajar yang digunakan:

- `nama[MAKS]` (`string`): nama pelanggan (tidak berubah setelah pesanan dicatat).
- `berat[MAKS]` (`double`): berat cucian dalam kilogram (tidak berubah setelah pesanan dicatat).
- `biaya[MAKS]` (`int`): estimasi biaya cucian berdasarkan berat (tidak berubah setelah pesanan dicatat).
- `status[MAKS]` (`int`): status cucian, yaitu `1` = Proses, `2` = Selesai, `3` = Diambil (berubah seiring alur pelayanan).

Larik `status` berubah selama program berjalan, sedangkan `nama`, `berat`, dan `biaya` tetap setelah pesanan masuk. Tidak menggunakan variabel global.

## 3. Bagan Hierarki

- Tingkat 0: `main`
- Tingkat 1:
  - `bacaAngka`
  - `tambahCucian`
  - `ubahStatus`
  - `tampilkanData`
  - `lihatRekap`
- Tingkat 2:
  - `bacaBerat` (dipanggil dari `tambahCucian`)
  - `hitungBiaya` (dipanggil dari `tambahCucian`)
  - `bacaAngka` (dipanggil dari `ubahStatus`)
  - `tampilkanData` (dipanggil dari `ubahStatus`)

## 4. Tabel Fungsi

| Fungsi          | Tugas (satu kalimat)                                             | Parameter & Larik (`const` bila tidak diubah)                                                          | Kembalian | Tahap |
| :-------------- | :--------------------------------------------------------------- | :----------------------------------------------------------------------------------------------------- | :-------- | :---- |
| `bacaAngka`     | Membaca input bilangan bulat dalam rentang tertentu hingga valid | `const string& pesan`, `int minVal`, `int maxVal`                                                      | `int`     | 2     |
| `bacaBerat`     | Membaca input berat cucian dalam kilogram hingga valid           | -                                                                                                      | `double`  | 2     |
| `hitungBiaya`   | Menghitung estimasi biaya cucian berdasarkan berat kilogram      | `double berat`                                                                                         | `int`     | 2     |
| `tampilkanData` | Menampilkan seluruh data cucian yang tersimpan                   | `const string nama[]`, `const double berat[]`, `const int biaya[]`, `const int status[]`, `int jumlah` | `void`    | 2     |
| `tambahCucian`  | Mendaftarkan satu pesanan cucian baru ke dalam larik             | `string nama[]`, `double berat[]`, `int biaya[]`, `int status[]`, `int& jumlah`, `int maks`            | `void`    | 3     |
| `ubahStatus`    | Memperbarui status pesanan cucian yang dipilih                   | `const string nama[]`, `const double berat[]`, `const int biaya[]`, `int status[]`, `int jumlah`       | `void`    | 3     |
| `lihatRekap`    | Menampilkan ringkasan pesanan cucian harian                      | `const double berat[]`, `const int biaya[]`, `const int status[]`, `int jumlah`                        | `void`    | 3     |

## 5. Rencana Tahap

- **Tahap 1 (Kerangka):** Menulis `main` lengkap dengan menu `do-while`, kapasitas `MAKS`, prototipe fungsi, dan _stub_ untuk seluruh fungsi agar program bisa dikompilasi dan dicoba navigasi menunya.
- **Tahap 2 (Fungsi dasar & tampilan):** Merinci `bacaAngka`, `bacaBerat`, `hitungBiaya`, dan `tampilkanData`, lalu menguji kompilasi dan hasilnya.
- **Tahap 3 (Alur utama & rekap):** Merinci `tambahCucian`, `ubahStatus`, dan `lihatRekap`, menguji seluruh skenario, dan memastikan kompilasi bebas _error_ serta _warning_.

## 6. Uji

1. **Tambah pesanan normal:** Pilih menu `1` (`Terima cucian`), masukkan nama `"Budi"` dan berat `3.5` kg; data tersimpan dengan biaya terhitung dan status awal `Proses`.
2. **Ubah status cucian:** Pilih menu `2` (`Ubah status cucian`) untuk pesanan nomor `1` menjadi `2` (`Selesai`), lalu ubah lagi menjadi `3` (`Diambil`); status berubah sesuai pilihan tanpa mengubah nama, berat, maupun biaya.
3. **Input salah tipe & di luar batas:** Masukkan huruf (misalnya `"abc"`) atau angka di luar rentang pada pilihan menu atau nomor cucian; program menolak dan meminta input ulang hingga valid.
4. **Rekap harian:** Setelah beberapa pesanan masuk dan sebagian berstatus `Selesai` atau `Diambil`, pilih menu `4` (`Rekap harian`); jumlah pesanan, total berat, jumlah tiap status, dan total biaya tampil sesuai data.
