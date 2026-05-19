# Calculator Matrix Web Alin

Aplikasi web kalkulator matriks dengan backend Express yang menampilkan hasil sekaligus langkah penyelesaian secara rapi.

## Highlight
1. Operasi dasar: penjumlahan, pengurangan, perkalian
2. Operasi lanjutan: determinan, adjoin, invers (OBE)
3. Gauss-Jordan (SPL) lengkap dengan langkah-langkah

## Teknologi
- Frontend: HTML, CSS, JavaScript (vanilla)
- Backend: Node.js + Express + CORS

## Struktur Proyek
| File | Peran |
| --- | --- |
| `index.html` | UI utama |
| `styles.css` | Styling tampilan |
| `script.js` | Interaksi UI & request ke API |
| `server.js` | API kalkulasi matriks |
| `tubesalin.cpp` | Versi perhitungan C++ (Sebagai rekomendasi) |

## Cara Menjalankan
1. Install dependencies:
   ```bash
   npm install
   ```
2. Jalankan server:
   ```bash
   node server.js
   ```
3. Buka `index.html` di browser (disarankan memakai Live Server).

## Cara Pakai Singkat
Atur ordo matriks, isi nilai matriks A/B (kolom konstanta tersedia di Matriks A untuk SPL), lalu pilih operasi yang diinginkan.

## API Ringkas
`POST http://localhost:3000/calculate`

Contoh payload:
```json
{
  "operation": "PERKALIAN",
  "matrixA": [[1,2],[3,4]],
  "matrixB": [[5,6],[7,8]],
  "rowsA": 2,
  "colsA": 2,
  "rowsB": 2,
  "colsB": 2
}
```

## Rekomendasi Perhitungan C++
Untuk perhitungan yang lebih berat, batch besar, atau kebutuhan performa tinggi, file `tubesalin.cpp` bisa dijadikan referensi/engine perhitungan karena C++ lebih cepat dan memberi kontrol numerik yang lebih ketat. Pendekatan ini cocok jika:
1. Matriks berukuran besar atau jumlah operasi sangat banyak.
2. Butuh proses komputasi offline/CLI yang cepat.

Jika ingin diintegrasikan ke web, C++ dapat dijalankan sebagai proses terpisah (via `child_process`) atau dikemas menjadi native addon, sementara UI tetap menggunakan web ini.
