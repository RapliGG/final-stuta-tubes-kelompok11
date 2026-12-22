#include "turnamen.h"
#include <iostream>
using namespace std;

// Membuat list turnamen kosong: first diisi NULL.
void createListTurnamen(ListTurnamen &L) {
    L.first = NULL;
}

// Mengalokasikan satu elemen turnamen baru, isi info dan next = NULL.
adrTurnamen alokasiTurnamen(Turnamen info) {
    adrTurnamen P = new elmTurnamen;
    P->info = info;
    P->next = NULL;
    return P;
}

// Menambahkan P di akhir list. Kalau list kosong, P jadi first.
// Kalau tidak, telusuri sampai elemen terakhir lalu sambungkan P.
void insertLastTurnamen(ListTurnamen &L, adrTurnamen P) {
    if (L.first == NULL) {
        L.first = P;
    } else {
        adrTurnamen Q = L.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
    P->next = NULL;
}

// Menelusuri list dari first. Kalau idTurnamen cocok, kembalikan alamatnya.
// Kalau sampai akhir tidak ketemu, kembalikan NULL.
adrTurnamen findTurnamen(ListTurnamen L, string idTurnamen) {
    adrTurnamen P = L.first;
    while (P != NULL) {
        if (P->info.idTurnamen == idTurnamen) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

// Menampilkan semua turnamen satu per satu. Kalau kosong, beri keterangan.
void showTurnamen(ListTurnamen L) {
    if (L.first == NULL) {
        cout << "List turnamen masih kosong." << endl;
        return;
    }
    cout << "== DAFTAR TURNAMEN ==" << endl;
    adrTurnamen P = L.first;
    while (P != NULL) {
        cout << "ID: " << P->info.idTurnamen
             << " | Nama: " << P->info.namaTurnamen
             << " | Format: " << P->info.format
             << " | Prize Pool: " << P->info.prizePool
             << " " << P->info.mataUang
             << " | Kuota Tim: " << P->info.kuotaTim << endl;
        P = P->next;
    }
}

// Mencari elemen turnamen sambil menyimpan elemen sebelumnya. Setelah
// ketemu, sambungkan next elemen sebelumnya ke next elemen yang dihapus.
// Kasus pertama: first dipindah. Kasus tengah/terakhir: prev->next diubah.
bool deleteTurnamen(ListTurnamen &L, string idTurnamen) {
    adrTurnamen P = L.first;
    adrTurnamen prev = NULL;

    while (P != NULL && P->info.idTurnamen != idTurnamen) {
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
