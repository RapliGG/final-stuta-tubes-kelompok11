#ifndef RELASI_H
#define RELASI_H

#include <string>
#include "tim.h"
#include "turnamen.h"
using namespace std;

// Struct info relasi (data tambahan pada relasi tim-turnamen)
struct InfoRelasi {
    string tanggalDaftar;
    string status;      // Terdaftar / Lolos / Gugur
    int peringkat;
};

// Pointer ke elemen relasi
typedef struct elmRelasi *adrRelasi;

// Elemen list relasi: menunjuk ke satu tim dan satu turnamen,
// tidak menyalin data tim/turnamen.
struct elmRelasi {
    InfoRelasi info;
    adrTim parent;       // menunjuk ke elemen tim
    adrTurnamen child;   // menunjuk ke elemen turnamen
    adrRelasi next;
};

// List relasi, hanya punya satu field first
struct ListRelasi {
    adrRelasi first;
};

// Membuat list relasi kosong
void createListRelasi(ListRelasi &L);

// Mengalokasikan elemen relasi baru
adrRelasi alokasiRelasi(InfoRelasi info, adrTim parent, adrTurnamen child);

// Menambahkan elemen relasi di akhir list
void insertLastRelasi(ListRelasi &L, adrRelasi P);

// Mencari relasi tim dan turnamen tertentu, mengembalikan alamat atau NULL
adrRelasi findRelasi(ListRelasi L, string idTim, string idTurnamen);

// Menghitung jumlah tim yang sudah terdaftar di satu turnamen
int hitungTimDiTurnamen(ListRelasi L, string idTurnamen);

// Mendaftarkan tim ke turnamen beserta validasinya
bool insertRelasi(ListRelasi &L, ListTim listTim, ListTurnamen listTurnamen,
                  string idTim, string idTurnamen, InfoRelasi info);

// Menghapus satu relasi berdasarkan id tim dan id turnamen.
// Data tim dan turnamen tidak ikut dihapus.
bool deleteRelasi(ListRelasi &L, string idTim, string idTurnamen);

// Menghapus semua relasi yang parent-nya elemen tim tertentu.
// Mengembalikan jumlah relasi yang dihapus.
int hapusSemuaRelasiTim(ListRelasi &L, adrTim parent);

// Menghapus semua relasi yang child-nya elemen turnamen tertentu.
// Mengembalikan jumlah relasi yang dihapus.
int hapusSemuaRelasiTurnamen(ListRelasi &L, adrTurnamen child);

// Menghapus tim beserta seluruh relasinya (relasi dihapus lebih dulu).
// Mengembalikan jumlah relasi yang ikut terhapus, atau -1 jika tim tidak ada.
int hapusTimBesertaRelasi(ListTim &listTim, ListRelasi &listRelasi, string idTim);

// Menghapus turnamen beserta seluruh relasinya (relasi dihapus lebih dulu).
// Mengembalikan jumlah relasi yang ikut terhapus, atau -1 jika turnamen tidak ada.
int hapusTurnamenBesertaRelasi(ListTurnamen &listTurnamen, ListRelasi &listRelasi,
                               string idTurnamen);

// Menampilkan turnamen yang berelasi dengan tim tertentu beserta info relasinya.
void showTurnamenDariTim(ListRelasi L, ListTim listTim, string idTim);

// Menampilkan tim peserta turnamen tertentu beserta info relasinya.
void showTimDariTurnamen(ListRelasi L, ListTurnamen listTurnamen, string idTurnamen);

// Menghitung relasi yang parent-nya tim tertentu.
// Mengembalikan -1 jika tim tidak ditemukan.
int hitungTurnamenDariTim(ListRelasi L, ListTim listTim, string idTim);

// Menampilkan dan menghitung turnamen yang belum punya relasi tim.
void showTurnamenTanpaTim(ListRelasi L, ListTurnamen listTurnamen);

// Menampilkan setiap tim beserta semua turnamen dan info relasinya.
void showSemuaTimDanTurnamen(ListRelasi L, ListTim listTim);

// Menampilkan setiap turnamen beserta semua tim dan info relasinya.
void showSemuaTurnamenDanTim(ListRelasi L, ListTurnamen listTurnamen);

// Menampilkan dan menghitung tim yang belum punya relasi turnamen.
void showTimTanpaTurnamen(ListRelasi L, ListTim listTim);

// Mengganti turnamen pada relasi tim tanpa membuat/menghapus relasi.
// Validasi berurutan: tim ada, turnamen lama ada, relasi ada,
// turnamen baru ada, baru != lama, belum terdaftar di baru, kuota baru cukup.
bool editRelasiGantiTurnamen(ListRelasi &L, ListTim listTim, ListTurnamen listTurnamen,
                             string idTim, string idTurnamenLama, string idTurnamenBaru);

// Mengganti tim pada relasi turnamen tanpa membuat/menghapus relasi.
// Validasi berurutan: turnamen ada, tim lama ada, relasi ada, tim baru ada,
// baru != lama, pemain tim baru minimal 5, belum terdaftar di turnamen itu.
bool editRelasiGantiTim(ListRelasi &L, ListTim listTim, ListTurnamen listTurnamen,
                        string idTurnamen, string idTimLama, string idTimBaru);

#endif
