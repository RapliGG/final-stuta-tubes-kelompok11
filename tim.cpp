#include "tim.h"
#include <iostream>
using namespace std;

// Membuat list tim kosong: first diisi NULL.
void createListTim(ListTim &L) {
    L.first = NULL;
}

// Mengalokasikan satu elemen tim baru, isi info dan next = NULL.
adrTim alokasiTim(Tim info) {
    adrTim P = new elmTim;
    P->info = info;
    P->next = NULL;
    return P;
}

// Menambahkan P di akhir list. Kalau list kosong, P jadi first.
// Kalau tidak, telusuri sampai elemen terakhir lalu sambungkan P.
void insertLastTim(ListTim &L, adrTim P) {
    if (L.first == NULL) {
        L.first = P;
    } else {
        adrTim Q = L.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
    P->next = NULL;
}

// Menelusuri list dari first. Kalau idTim cocok, kembalikan alamatnya.
// Kalau sampai akhir tidak ketemu, kembalikan NULL.
adrTim findTim(ListTim L, string idTim) {
    adrTim P = L.first;
    while (P != NULL) {
        if (P->info.idTim == idTim) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

// Menampilkan semua tim satu per satu. Kalau list kosong, beri keterangan.
void showTim(ListTim L) {
    if (L.first == NULL) {
        cout << "List tim masih kosong." << endl;
        return;
    }
    cout << "== DAFTAR TIM ==" << endl;
    adrTim P = L.first;
    while (P != NULL) {
        cout << "ID: " << P->info.idTim
             << " | Nama: " << P->info.namaTim
             << " | Region: " << P->info.region
             << " | Jumlah Pemain: " << P->info.jumlahPemain << endl;
        P = P->next;
    }
}

// Mencari elemen tim sambil menyimpan elemen sebelumnya. Setelah ketemu,
// sambungkan next elemen sebelumnya ke next elemen yang dihapus.
// Kasus pertama: first dipindah. Kasus tengah/terakhir: prev->next diubah.
bool deleteTim(ListTim &L, string idTim) {
    adrTim P = L.first;
    adrTim prev = NULL;

    while (P != NULL && P->info.idTim != idTim) {
        prev = P;
        P = P->next;
    }

    if (P == NULL) {
        return false;
    }

    if (prev == NULL) {
        L.first = P->next;
    } else {
        prev->next = P->next;
    }
    delete P;
    return true;
}
