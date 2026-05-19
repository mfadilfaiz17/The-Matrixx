#include <iostream>
#include <string>
#include <cctype>
#include <iomanip>
#include <cmath>

using namespace std;

const int MAXN = 10;
const int MAXCOL = 20;

// ==========================================
//           FUNGSI TAMPIL & UTILITY
// ==========================================

void tampil(double A[10][10], int baris, int kolom) {
    for (int i = 0; i < baris; i++) {
        cout << "| ";
        for (int j = 0; j < kolom; j++) {
            double val = (abs(A[i][j]) < 1e-9) ? 0 : A[i][j];
            cout << setw(8) << val << " ";
        }
        cout << "|\n";
    }
}

void tampil3x4(double A[3][4]) {
    for (int i = 0; i < 3; i++) {
        cout << "[ ";
        for (int j = 0; j < 4; j++) {
            double val = (abs(A[i][j]) < 1e-9) ? 0 : A[i][j];
            cout << setw(8) << val << " ";
            if (j == 2) cout << "| ";
        }
        cout << "]\n";
    }
}

void tampilAug(double A[MAXN][MAXCOL], int baris, int kolom, int split) {
    for (int i = 0; i < baris; i++) {
        cout << "[ ";
        for (int j = 0; j < kolom; j++) {
            double val = (abs(A[i][j]) < 1e-9) ? 0 : A[i][j];
            cout << setw(8) << val << " ";
            if (j == split - 1) cout << "| ";
        }
        cout << "]\n";
    }
}

// PERBAIKAN: Hanya satu definisi parseEquation (yang asli/lengkap)
void parseEquation(string s, double &a, double &b, double &c, double &d) {
    a = b = c = d = 0;
    int i = 0, n = s.length(), sign = 1;
    while (i < n) {
        if (isspace(s[i])) { i++; continue; }
        if (s[i] == '+') { sign = 1; i++; continue; }
        if (s[i] == '-') { sign = -1; i++; continue; }
        if (s[i] == '=') { i++; sign = 1; break; }
        double num = 0;
        bool adaDigit = false;
        if (isdigit(s[i]) || s[i] == '.') {
            string temp;
            while (i < n && (isdigit(s[i]) || s[i] == '.')) temp += s[i++];
            num = stod(temp);
            adaDigit = true;
        }
        if (!adaDigit) num = 1;
        num *= sign;
        if (i < n && s[i] == 'x') { a += num; i++; }
        else if (i < n && s[i] == 'y') { b += num; i++; }
        else if (i < n && s[i] == 'z') { c += num; i++; }
    }
    string sisa = s.substr(i);
    if (!sisa.empty()) {
        try { d = stod(sisa); } catch (...) { d = 0; }
    }
}

// ==========================================
//            OPERASI DASAR
// ==========================================

void penjumlahan() {
    int n, m; double A[10][10], B[10][10], H[10][10];
    cout << "\n[ PENJUMLAHAN ]\nMasukkan Baris & Kolom: "; cin >> n >> m;
    cout << "Input Matriks A:\n"; for(int i=0;i<n;i++) for(int j=0;j<m;j++) cin >> A[i][j];
    cout << "Input Matriks B:\n"; for(int i=0;i<n;i++) for(int j=0;j<m;j++) cin >> B[i][j];
    for(int i=0;i<n;i++) for(int j=0;j<m;j++) H[i][j] = A[i][j] + B[i][j];
    cout << "\nHasil:\n"; tampil(H, n, m);
}

void pengurangan() {
    int n, m; double A[10][10], B[10][10], H[10][10];
    cout << "\n[ PENGURANGAN ]\nMasukkan Baris & Kolom: "; cin >> n >> m;
    cout << "Input Matriks A:\n"; for(int i=0;i<n;i++) for(int j=0;j<m;j++) cin >> A[i][j];
    cout << "Input Matriks B:\n"; for(int i=0;i<n;i++) for(int j=0;j<m;j++) cin >> B[i][j];
    for(int i=0;i<n;i++) for(int j=0;j<m;j++) H[i][j] = A[i][j] - B[i][j];
    cout << "\nHasil:\n"; tampil(H, n, m);
}

void perkalian() {
    int r1, c1, r2, c2; double A[10][10], B[10][10], H[10][10];
    cout << "\n[ PERKALIAN ]\nOrdo A (baris kolom): "; cin >> r1 >> c1;
    cout << "Ordo B (baris kolom): "; cin >> r2 >> c2;
    if (c1 != r2) { cout << "Error: Kolom A harus sama dengan Baris B!\n"; return; }
    cout << "Input A:\n"; for(int i=0;i<r1;i++) for(int j=0;j<c1;j++) cin >> A[i][j];
    cout << "Input B:\n"; for(int i=0;i<r2;i++) for(int j=0;j<c2;j++) cin >> B[i][j];
    for(int i=0;i<r1;i++) {
        for(int j=0;j<c2;j++) {
            H[i][j] = 0;
            for(int k=0;k<c1;k++) H[i][j] += A[i][k] * B[k][j];
        }
    }
    cout << "\nHasil:\n"; tampil(H, r1, c2);
}

// ==========================================
//            OPERASI LANJUT
// ==========================================

double hitungDet(double A[10][10], int n) {
    if (n == 1) return A[0][0];
    if (n == 2) return (A[0][0]*A[1][1]) - (A[0][1]*A[1][0]);
    double det = 0, sub[10][10];
    for (int x = 0; x < n; x++) {
        int si = 0;
        for (int i = 1; i < n; i++) {
            int sj = 0;
            for (int j = 0; j < n; j++) {
                if (j == x) continue;
                sub[si][sj] = A[i][j]; sj++;
            }
            si++;
        }
        det += (x % 2 == 0 ? 1 : -1) * A[0][x] * hitungDet(sub, n - 1);
    }
    return det;
}

void inversAdjoin() {
    int n; double A[10][10], kof[10][10], adj[10][10], inv[10][10];
    cout << "\n[ INVERS ADJOIN ]\nOrdo (n x n): "; cin >> n;

    for (int i = 0; i < n; i++) {
        cout << "Baris " << i + 1 << " : ";
        for (int j = 0; j < n; j++) cin >> A[i][j];
    }

    cout << "\n1. DETERMINAN:\n";
    double det = 0;
    if (n == 1) {
        det = A[0][0];
        cout << "   det = " << det << "\n";
    } else if (n == 2) {
        det = A[0][0]*A[1][1] - A[0][1]*A[1][0];
        cout << "   det = (a11 x a22) - (a12 x a21)\n";
        cout << "       = (" << A[0][0] << " x " << A[1][1] << ") - ("
             << A[0][1] << " x " << A[1][0] << ")\n";
        cout << "       = " << (A[0][0]*A[1][1]) << " - " << (A[0][1]*A[1][0])
             << " = " << det << "\n";
    } else {
        cout << "   Ekspansi kofaktor baris-1:\n   det = ";
        double total = 0;
        for (int x = 0; x < n; x++) {
            double sub[10][10]; int si = 0;
            for (int i = 1; i < n; i++) {
                int sj = 0;
                for (int j = 0; j < n; j++) {
                    if (j == x) continue;
                    sub[si][sj] = A[i][j]; sj++;
                }
                si++;
            }
            double minor    = hitungDet(sub, n - 1);
            double cofactor = (x % 2 == 0 ? 1.0 : -1.0) * minor;
            double term     = A[0][x] * cofactor;
            total += term;
            if (x > 0) cout << (term >= 0 ? " + " : " - ");
            else if (term < 0) cout << "-";
            cout << "(" << A[0][x] << " x " << abs(cofactor) << ")";
        }
        cout << "\n       = " << total << "\n";
        det = total;
    }

    if (abs(det) < 1e-9) { cout << "Matriks Singular! Invers tidak ada.\n"; return; }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            double sub[10][10]; int si = 0;
            for (int r = 0; r < n; r++) {
                if (r == i) continue;
                int sj = 0;
                for (int c = 0; c < n; c++) { if (c == j) continue; sub[si][sj] = A[r][c]; sj++; }
                si++;
            }
            kof[i][j] = pow(-1, i + j) * hitungDet(sub, n - 1);
        }
    }
    cout << "2. MATRIKS KOFAKTOR:\n"; tampil(kof, n, n);
    for(int i=0;i<n;i++) for(int j=0;j<n;j++) adj[j][i] = kof[i][j];
    cout << "3. ADJOIN (Transpose Kofaktor):\n"; tampil(adj, n, n);
    for(int i=0;i<n;i++) for(int j=0;j<n;j++) inv[i][j] = adj[i][j] / det;
    cout << "4. HASIL INVERS (Adjoin / " << det << "):\n"; tampil(inv, n, n);
}

void inversOBE() {
    double A[MAXN][MAXCOL];
    int n;

    cout << "INVERS OBE (Operasi Baris Elementer)\n";
    cout << "Masukkan ordo (n x n): "; cin >> n;
    if (n <= 0 || n > MAXN) { cout << "Error: Ordo harus 1-" << MAXN << "!\n"; return; }

    for (int i = 0; i < n; i++) {
        cout << "Baris " << i + 1 << " : ";
        for (int j = 0; j < n; j++) cin >> A[i][j];
        for (int j = n; j < 2 * n; j++) {
            A[i][j] = (i == j - n) ? 1.0 : 0.0;
        }
    }

    cout << "\n--- MATRIKS AWAL ---\n";
    tampilAug(A, n, 2 * n, n);

    for (int i = 0; i < n; i++) {
        if (abs(A[i][i]) < 1e-9) {
            bool swapped = false;
            for (int k = i + 1; k < n; k++) {
                if (abs(A[k][i]) > 1e-9) {
                    for (int j = 0; j < 2 * n; j++) swap(A[i][j], A[k][j]);
                    cout << "\n[STEP] Tukar B" << i+1 << " & B" << k+1 << "\n";
                    swapped = true;
                    break;
                }
            }
            if (!swapped && abs(A[i][i]) < 1e-9) {
                cout << "Matriks Singular! Invers tidak ada.\n";
                return;
            }
        }

        for (int k = 0; k < n; k++) {
            if (k != i && abs(A[k][i]) > 1e-9) {
                double fUtama = A[i][i];
                double fTarget = A[k][i];

                cout << "\n[STEP] B" << k+1 << " = (" << fUtama << "*B" << k+1 << ") - (" << fTarget << "*B" << i+1 << ")\n";
                for (int j = 0; j < 2 * n; j++) {
                    A[k][j] = (fUtama * A[k][j]) - (fTarget * A[i][j]);
                }

                tampilAug(A, n, 2 * n, n);
            }
        }
    }

    cout << "\n[STEP] Normalisasi: Membuat diagonal utama menjadi 1\n";
    for (int i = 0; i < n; i++) {
        double d = A[i][i];
        if (abs(d) > 1e-9 && abs(d - 1.0) > 1e-9) {
            cout << "       B" << i+1 << " / " << d << "\n";
            for (int j = 0; j < 2 * n; j++) A[i][j] /= d;
        }
    }

    cout << "\n--- MATRIKS AKHIR [A^-1] ---\n";
    tampilAug(A, n, 2 * n, n);

    cout << "\n=== HASIL INVERS (SISI KANAN) ===\n";
    for (int i = 0; i < n; i++) {
        cout << "| ";
        for (int j = n; j < 2 * n; j++) {
            double v = (abs(A[i][j]) < 1e-9) ? 0 : A[i][j];
            cout << setw(10) << v << " ";
        }
        cout << "|\n";
    }
}

void gaussJordan() {
    double A[MAXN][MAXCOL];
    int n;

    cout << "\n[ GAUSS-JORDAN (SPL) ]\n";
    cout << "Masukkan jumlah variabel (n): "; cin >> n;
    if (n <= 0 || n > MAXN) { cout << "Error: n harus 1-" << MAXN << "!\n"; return; }

    cout << "Masukkan koefisien tiap baris (a1 a2 ... an b):\n";
    for (int i = 0; i < n; i++) {
        cout << "Baris " << i + 1 << " : ";
        for (int j = 0; j < n + 1; j++) cin >> A[i][j];
    }

    cout << "\n--- MATRIKS AWAL ---\n";
    tampilAug(A, n, n + 1, n);

    for (int i = 0; i < n; i++) {
        if (abs(A[i][i]) < 1e-9) {
            bool found = false;
            for (int k = i + 1; k < n; k++) {
                if (abs(A[k][i]) > 1e-9) {
                    for (int j = 0; j < n + 1; j++) swap(A[i][j], A[k][j]);
                    cout << "\n[STEP] Tukar B" << i+1 << " & B" << k+1 << " karena pivot nol.\n";
                    tampilAug(A, n, n + 1, n);
                    found = true;
                    break;
                }
            }
            if (!found) continue;
        }

        for (int k = 0; k < n; k++) {
            if (k != i && abs(A[k][i]) > 1e-9) {
                double fUtama = A[i][i];
                double fTarget = A[k][i];

                cout << "\n[STEP] Nolkan kolom " << i+1 << " pada Baris " << k+1 << ":\n";
                cout << "       Operasi: B" << k+1 << " = (" << fUtama << " * B" << k+1 << ") - (" << fTarget << " * B" << i+1 << ")\n";

                for (int j = 0; j < n + 1; j++) {
                    A[k][j] = (fUtama * A[k][j]) - (fTarget * A[i][j]);
                }
                tampilAug(A, n, n + 1, n);
            }
        }
    }

    cout << "\n--- NORMALISASI AKHIR (MENCARI NILAI 1 UTAMA) ---\n";
    for (int i = 0; i < n; i++) {
        double d = A[i][i];
        if (abs(d) > 1e-9) {
            if (abs(d - 1.0) > 1e-9) {
                cout << "[STEP] B" << i+1 << " dibagi " << d << "\n";
                for (int j = 0; j < n + 1; j++) A[i][j] /= d;
            } else {
                cout << "[STEP] B" << i+1 << " sudah bernilai 1.\n";
            }
        }
    }
    tampilAug(A, n, n + 1, n);

    cout << "\n=== HASIL AKHIR ===\n";
    for (int i = 0; i < n; i++) {
        double v = (abs(A[i][n]) < 1e-9) ? 0 : A[i][n];
        string var = (i == 0 ? "x" : i == 1 ? "y" : i == 2 ? "z" : "x" + to_string(i + 1));
        cout << var << " = " << v << "\n";
    }
}

// ==========================================
//                MAIN MENU
// ==========================================

int main() {
    system("cls");
    int m1, m2;
    do {
        cout << "\n========================================";
        cout << "\n       PROGRAM KALKULATOR MATRIKS       ";
        cout << "\n========================================";
        cout << "\n1. Operasi Dasar (Penjumlahan, Pengurangan, Perkalian)";
        cout << "\n2. Operasi Lanjut (Gauss Jordan, Invers Adjoin, Invers OBE)";
        cout << "\n0. Keluar";
        cout << "\nPilih Menu Utama: "; cin >> m1;

        if (m1 == 1) {
            do {
                cout << "\n--- MENU OPERASI DASAR ---";
                cout << "\n1. Penjumlahan";
                cout << "\n2. Pengurangan";
                cout << "\n3. Perkalian";
                cout << "\n0. Kembali";
                cout << "\nPilih: "; cin >> m2;
                if(m2==1) penjumlahan(); else if(m2==2) pengurangan(); else if(m2==3) perkalian();
            } while (m2 != 0);
        } else if (m1 == 2) {
            do {
                cout << "\n--- MENU OPERASI LANJUT ---";
                cout << "\n1. Gauss-Jordan (SPL)";
                cout << "\n2. Invers Adjoin";
                cout << "\n3. Invers OBE";
                cout << "\n0. Kembali";
                cout << "\nPilih: "; cin >> m2;
                if(m2==1) gaussJordan(); else if(m2==2) inversAdjoin(); else if(m2==3) inversOBE();
            } while (m2 != 0);
        }
    } while (m1 != 0);
    return 0;
}