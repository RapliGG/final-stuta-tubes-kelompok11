#include "tim.h"
#include <iostream>
using namespace std;

void createListTim(ListTim &L) {
    L.first = NULL;
}

adrTim alokasiTim(Tim info) {
    adrTim P = new elmTim;
    P->info = info;
    P->next = NULL;
    return P;
}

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
