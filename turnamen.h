#ifndef TURNAMEN_H
#define TURNAMEN_H

#include <string>
using namespace std;

// Struct data turnamen
struct Turnamen {
    string idTurnamen;
    string namaTurnamen;
    string format;
    string prizePool;   // teks bebas, contoh: 2 Miliar
    string mataUang;    // contoh: Rupiah
    int kuotaTim;
};

// Pointer ke elemen turnamen
typedef struct elmTurnamen *adrTurnamen;

// Elemen list turnamen (single linked list)
struct elmTurnamen {
    Turnamen info;
    adrTurnamen next;
};

// List turnamen, hanya punya satu field first
struct ListTurnamen {
    adrTurnamen first;
};

// Membuat list turnamen kosong
void createListTurnamen(ListTurnamen &L);

// Mengalokasikan elemen turnamen baru
adrTurnamen alokasiTurnamen(Turnamen info);

// Menambahkan elemen turnamen di akhir list
void insertLastTurnamen(ListTurnamen &L, adrTurnamen P);

// Mencari turnamen berdasarkan idTurnamen, mengembalikan alamat atau NULL
adrTurnamen findTurnamen(ListTurnamen L, string idTurnamen);

// Menampilkan semua turnamen
void showTurnamen(ListTurnamen L);

// Melepas elemen turnamen dari list lalu menghapusnya.
// Menangani posisi pertama, tengah, dan terakhir.
bool deleteTurnamen(ListTurnamen &L, string idTurnamen);

#endif
