#ifndef TIM_H
#define TIM_H

#include <string>
using namespace std;

// Struct data tim
struct Tim {
    string idTim;
    string namaTim;
    string region;
    int jumlahPemain;
};

// Pointer ke elemen tim
typedef struct elmTim *adrTim;

// Elemen list tim (single linked list)
struct elmTim {
    Tim info;
    adrTim next;
};

// List tim, hanya punya satu field first
struct ListTim {
    adrTim first;
};

// Membuat list tim kosong
void createListTim(ListTim &L);

// Mengalokasikan elemen tim baru
adrTim alokasiTim(Tim info);

// Menambahkan elemen tim di akhir list
void insertLastTim(ListTim &L, adrTim P);

// Mencari tim berdasarkan idTim, mengembalikan alamat atau NULL
adrTim findTim(ListTim L, string idTim);

// Menampilkan semua tim
void showTim(ListTim L);

// Melepas elemen tim dari list lalu menghapusnya.
// Menangani posisi pertama, tengah, dan terakhir.
bool deleteTim(ListTim &L, string idTim);

#endif
