#include "relasi.h"
#include <iostream>
using namespace std;

// Membuat list relasi kosong: first diisi NULL.
void createListRelasi(ListRelasi &L) {
    L.first = NULL;
}

// Mengalokasikan elemen relasi baru. parent dan child diisi alamat
// elemen tim/turnamen yang sudah ada, bukan salinan datanya.
adrRelasi alokasiRelasi(InfoRelasi info, adrTim parent, adrTurnamen child) {
    adrRelasi P = new elmRelasi;
    P->info = info;
    P->parent = parent;
    P->child = child;
    P->next = NULL;
    return P;
}

// Menambahkan P di akhir list relasi.
void insertLastRelasi(ListRelasi &L, adrRelasi P) {
    if (L.first == NULL) {
        L.first = P;
    } else {
        adrRelasi Q = L.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
    P->next = NULL;
}

// Menelusuri list relasi. Relasi dianggap cocok kalau id tim pada parent
// dan id turnamen pada child sama dengan yang dicari.
adrRelasi findRelasi(ListRelasi L, string idTim, string idTurnamen) {
    adrRelasi P = L.first;
    while (P != NULL) {
        if (P->parent->info.idTim == idTim &&
            P->child->info.idTurnamen == idTurnamen) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

// Menghitung berapa banyak relasi yang child-nya turnamen tersebut.
// Dipakai untuk mengecek kuota tim di turnamen.
int hitungTimDiTurnamen(ListRelasi L, string idTurnamen) {
    int jumlah = 0;
    adrRelasi P = L.first;
    while (P != NULL) {
        if (P->child->info.idTurnamen == idTurnamen) {
            jumlah = jumlah + 1;
        }
        P = P->next;
    }
    return jumlah;
}

// Mendaftarkan tim ke turnamen. Validasi dilakukan berurutan:
// 1. tim harus ada, 2. turnamen harus ada, 3. pemain tim minimal 5,
// 4. belum pernah terdaftar, 5. kuota turnamen belum penuh.
// Kalau semua lolos, relasi baru disambungkan ke akhir list relasi.
bool insertRelasi(ListRelasi &L, ListTim listTim, ListTurnamen listTurnamen,
                  string idTim, string idTurnamen, InfoRelasi info) {
    adrTim pTim = findTim(listTim, idTim);
    if (pTim == NULL) {
        cout << "Gagal: tim dengan ID " << idTim << " tidak ditemukan." << endl;
        return false;
    }

    adrTurnamen pTurnamen = findTurnamen(listTurnamen, idTurnamen);
    if (pTurnamen == NULL) {
        cout << "Gagal: turnamen dengan ID " << idTurnamen << " tidak ditemukan." << endl;
        return false;
    }

    if (pTim->info.jumlahPemain < 5) {
        cout << "Gagal: tim " << pTim->info.namaTim
             << " hanya punya " << pTim->info.jumlahPemain
             << " pemain, minimal 5 pemain." << endl;
        return false;
    }

    if (findRelasi(L, idTim, idTurnamen) != NULL) {
        cout << "Gagal: tim " << pTim->info.namaTim
             << " sudah terdaftar di turnamen "
             << pTurnamen->info.namaTurnamen << "." << endl;
        return false;
    }

    int terisi = hitungTimDiTurnamen(L, idTurnamen);
    if (terisi >= pTurnamen->info.kuotaTim) {
        cout << "Gagal: kuota turnamen " << pTurnamen->info.namaTurnamen
             << " sudah penuh (" << terisi << "/"
             << pTurnamen->info.kuotaTim << ")." << endl;
        return false;
    }

    adrRelasi P = alokasiRelasi(info, pTim, pTurnamen);
    insertLastRelasi(L, P);
    return true;
}

// Menelusuri list relasi untuk menemukan pasangan tim-turnamen. Relasi
// dilepas dengan menyesuaikan next elemen sebelumnya, lalu di-delete.
bool deleteRelasi(ListRelasi &L, string idTim, string idTurnamen) {
    adrRelasi P = L.first;
    adrRelasi prev = NULL;

    while (P != NULL) {
        if (P->parent->info.idTim == idTim &&
            P->child->info.idTurnamen == idTurnamen) {
            break;
        }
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

// Menelusuri relasi sekali jalan. Setiap relasi yang parent-nya sama
// dengan elemen tim dilepas dan dihapus, lalu lanjut ke relasi berikutnya.
int hapusSemuaRelasiTim(ListRelasi &L, adrTim parent) {
    int jumlah = 0;
    adrRelasi P = L.first;
    adrRelasi prev = NULL;

    while (P != NULL) {
        if (P->parent == parent) {
            adrRelasi hapus = P;
            if (prev == NULL) {
                L.first = P->next;
                P = L.first;
            } else {
                prev->next = P->next;
                P = prev->next;
            }
            delete hapus;
            jumlah = jumlah + 1;
        } else {
            prev = P;
            P = P->next;
        }
    }
    return jumlah;
}

// Menelusuri relasi sekali jalan. Setiap relasi yang child-nya sama
// dengan elemen turnamen dilepas dan dihapus, lalu lanjut ke relasi berikutnya.
int hapusSemuaRelasiTurnamen(ListRelasi &L, adrTurnamen child) {
    int jumlah = 0;
    adrRelasi P = L.first;
    adrRelasi prev = NULL;

    while (P != NULL) {
        if (P->child == child) {
            adrRelasi hapus = P;
            if (prev == NULL) {
                L.first = P->next;
                P = L.first;
            } else {
                prev->next = P->next;
                P = prev->next;
            }
            delete hapus;
            jumlah = jumlah + 1;
        } else {
            prev = P;
            P = P->next;
        }
    }
    return jumlah;
}

// Mencari tim dulu. Kalau ada, hapus semua relasi yang menunjuk ke tim
// tersebut, baru lepaskan dan delete elemen tim dari List Tim.
int hapusTimBesertaRelasi(ListTim &listTim, ListRelasi &listRelasi, string idTim) {
    adrTim pTim = findTim(listTim, idTim);
    if (pTim == NULL) {
        return -1;
    }

    int jumlah = hapusSemuaRelasiTim(listRelasi, pTim);
    deleteTim(listTim, idTim);
    return jumlah;
}

// Mencari turnamen dulu. Kalau ada, hapus semua relasi yang menunjuk ke
// turnamen tersebut, baru lepaskan dan delete elemen turnamen dari list.
int hapusTurnamenBesertaRelasi(ListTurnamen &listTurnamen, ListRelasi &listRelasi,
                               string idTurnamen) {
    adrTurnamen pTurnamen = findTurnamen(listTurnamen, idTurnamen);
    if (pTurnamen == NULL) {
        return -1;
    }

    int jumlah = hapusSemuaRelasiTurnamen(listRelasi, pTurnamen);
    deleteTurnamen(listTurnamen, idTurnamen);
    return jumlah;
}

// Mencari tim, lalu menelusuri relasi. Setiap relasi yang parent-nya tim
// tersebut ditampilkan bersama data turnamen dan info relasinya.
void showTurnamenDariTim(ListRelasi L, ListTim listTim, string idTim) {
    adrTim pTim = findTim(listTim, idTim);
    if (pTim == NULL) {
        cout << "Tim dengan ID " << idTim << " tidak ditemukan." << endl;
        return;
    }

    int jumlah = 0;
    adrRelasi P = L.first;
    while (P != NULL) {
        if (P->parent == pTim) {
            if (jumlah == 0) {
                cout << "== TURNAMEN DARI TIM " << pTim->info.idTim
                     << " (" << pTim->info.namaTim << ") ==" << endl;
            }
            jumlah = jumlah + 1;
            cout << P->child->info.idTurnamen
                 << " | " << P->child->info.namaTurnamen
                 << " | Tanggal Daftar: " << P->info.tanggalDaftar
                 << " | Status: " << P->info.status
                 << " | Peringkat: " << P->info.peringkat << endl;
        }
        P = P->next;
    }

    if (jumlah == 0) {
        cout << "Tim " << pTim->info.namaTim
             << " belum terdaftar di turnamen mana pun." << endl;
    }
}

// Mencari turnamen, lalu menelusuri relasi. Setiap relasi yang child-nya
// turnamen tersebut ditampilkan bersama data tim dan info relasinya.
void showTimDariTurnamen(ListRelasi L, ListTurnamen listTurnamen, string idTurnamen) {
    adrTurnamen pTurnamen = findTurnamen(listTurnamen, idTurnamen);
    if (pTurnamen == NULL) {
        cout << "Turnamen dengan ID " << idTurnamen << " tidak ditemukan." << endl;
        return;
    }

    int jumlah = 0;
    adrRelasi P = L.first;
    while (P != NULL) {
        if (P->child == pTurnamen) {
            if (jumlah == 0) {
                cout << "== TIM DARI TURNAMEN " << pTurnamen->info.idTurnamen
                     << " (" << pTurnamen->info.namaTurnamen << ") ==" << endl;
            }
            jumlah = jumlah + 1;
            cout << P->parent->info.idTim
                 << " | " << P->parent->info.namaTim
                 << " | Tanggal Daftar: " << P->info.tanggalDaftar
                 << " | Status: " << P->info.status
                 << " | Peringkat: " << P->info.peringkat << endl;
        }
        P = P->next;
    }

    if (jumlah == 0) {
        cout << "Turnamen " << pTurnamen->info.namaTurnamen
             << " belum punya peserta." << endl;
    }
}

// Mencari tim dulu. Kalau ada, hitung relasi yang parent-nya tim itu.
// Kalau tim tidak ditemukan, kembalikan -1 sebagai penanda.
int hitungTurnamenDariTim(ListRelasi L, ListTim listTim, string idTim) {
    adrTim pTim = findTim(listTim, idTim);
    if (pTim == NULL) {
        return -1;
    }

    int jumlah = 0;
    adrRelasi P = L.first;
    while (P != NULL) {
        if (P->parent == pTim) {
            jumlah = jumlah + 1;
        }
        P = P->next;
    }
    return jumlah;
}

// Menelusuri setiap turnamen, lalu memeriksa apakah ada relasi yang
// child-nya turnamen itu. Turnamen tanpa relasi dihitung dan ditampilkan.
void showTurnamenTanpaTim(ListRelasi L, ListTurnamen listTurnamen) {
    int jumlah = 0;
    cout << "== TURNAMEN TANPA TIM ==" << endl;

    adrTurnamen pTurnamen = listTurnamen.first;
    while (pTurnamen != NULL) {
        bool punyaTim = false;
        adrRelasi P = L.first;
        while (P != NULL) {
            if (P->child == pTurnamen) {
                punyaTim = true;
                break;
            }
            P = P->next;
        }

        if (!punyaTim) {
            jumlah = jumlah + 1;
            cout << "- " << pTurnamen->info.idTurnamen
                 << " | " << pTurnamen->info.namaTurnamen << endl;
        }
        pTurnamen = pTurnamen->next;
    }

    if (jumlah == 0) {
        cout << "Semua turnamen sudah punya tim." << endl;
    }
    cout << "Jumlah turnamen tanpa tim: " << jumlah << endl;
}

// Menelusuri List Tim dari awal. Untuk setiap tim, telusuri list relasi
// dan tampilkan semua turnamen yang parent-nya tim tersebut. Kalau tidak
// ada relasi, beri keterangan bahwa tim belum terdaftar.
void showSemuaTimDanTurnamen(ListRelasi L, ListTim listTim) {
    if (listTim.first == NULL) {
        cout << "List tim masih kosong." << endl;
        return;
    }

    cout << "== SEMUA TIM BESERTA TURNAMEN ==" << endl;
    adrTim pTim = listTim.first;
    while (pTim != NULL) {
        cout << "Tim: " << pTim->info.idTim << " | " << pTim->info.namaTim << endl;

        int jumlah = 0;
        adrRelasi P = L.first;
        while (P != NULL) {
            if (P->parent == pTim) {
                jumlah = jumlah + 1;
                cout << "  - " << P->child->info.idTurnamen
                     << " | " << P->child->info.namaTurnamen
                     << " | Tanggal Daftar: " << P->info.tanggalDaftar
                     << " | Status: " << P->info.status
                     << " | Peringkat: " << P->info.peringkat << endl;
            }
            P = P->next;
        }

        if (jumlah == 0) {
            cout << "  Tim ini belum terdaftar di turnamen mana pun." << endl;
        }
        pTim = pTim->next;
    }
}

// Menelusuri List Turnamen dari awal. Untuk setiap turnamen, telusuri list
// relasi dan tampilkan semua tim yang child-nya turnamen tersebut. Kalau
// tidak ada relasi, beri keterangan bahwa turnamen belum punya peserta.
void showSemuaTurnamenDanTim(ListRelasi L, ListTurnamen listTurnamen) {
    if (listTurnamen.first == NULL) {
        cout << "List turnamen masih kosong." << endl;
        return;
    }

    cout << "== SEMUA TURNAMEN BESERTA TIM ==" << endl;
    adrTurnamen pTurnamen = listTurnamen.first;
    while (pTurnamen != NULL) {
        cout << "Turnamen: " << pTurnamen->info.idTurnamen
             << " | " << pTurnamen->info.namaTurnamen << endl;

        int jumlah = 0;
        adrRelasi P = L.first;
        while (P != NULL) {
            if (P->child == pTurnamen) {
                jumlah = jumlah + 1;
                cout << "  - " << P->parent->info.idTim
                     << " | " << P->parent->info.namaTim
                     << " | Tanggal Daftar: " << P->info.tanggalDaftar
                     << " | Status: " << P->info.status
                     << " | Peringkat: " << P->info.peringkat << endl;
            }
            P = P->next;
        }

        if (jumlah == 0) {
            cout << "  Turnamen ini belum punya peserta." << endl;
        }
        pTurnamen = pTurnamen->next;
    }
}

// Menelusuri List Tim. Untuk setiap tim, cek apakah ada relasi yang
// parent-nya tim itu. Tim yang tidak punya relasi dihitung dan ditampilkan.
void showTimTanpaTurnamen(ListRelasi L, ListTim listTim) {
    int jumlah = 0;
    cout << "== TIM TANPA TURNAMEN ==" << endl;

    adrTim pTim = listTim.first;
    while (pTim != NULL) {
        bool punyaTurnamen = false;
        adrRelasi P = L.first;
        while (P != NULL) {
            if (P->parent == pTim) {
                punyaTurnamen = true;
                break;
            }
            P = P->next;
        }

        if (!punyaTurnamen) {
            jumlah = jumlah + 1;
            cout << "- " << pTim->info.idTim
                 << " | " << pTim->info.namaTim << endl;
        }
        pTim = pTim->next;
    }

    if (jumlah == 0) {
        cout << "Semua tim sudah punya turnamen." << endl;
    }
    cout << "Jumlah tim tanpa turnamen: " << jumlah << endl;
}

// Mengganti turnamen pada satu relasi. Validasi dicek berurutan, lalu
// pointer child diubah ke alamat turnamen baru tanpa membuat relasi baru.
bool editRelasiGantiTurnamen(ListRelasi &L, ListTim listTim, ListTurnamen listTurnamen,
                             string idTim, string idTurnamenLama, string idTurnamenBaru) {
    // a. Tim harus ada.
    adrTim pTim = findTim(listTim, idTim);
    if (pTim == NULL) {
        cout << "Gagal: tim dengan ID " << idTim << " tidak ditemukan." << endl;
        return false;
    }

    // b. Turnamen lama harus ada.
    adrTurnamen pLama = findTurnamen(listTurnamen, idTurnamenLama);
    if (pLama == NULL) {
        cout << "Gagal: turnamen lama dengan ID " << idTurnamenLama
             << " tidak ditemukan." << endl;
        return false;
    }

    // c. Relasi tim dengan turnamen lama harus ada.
    adrRelasi pRelasi = findRelasi(L, idTim, idTurnamenLama);
    if (pRelasi == NULL) {
        cout << "Gagal: relasi tim " << idTim << " dengan turnamen lama "
             << idTurnamenLama << " tidak ditemukan." << endl;
        return false;
    }

    // d. Turnamen baru harus ada.
    adrTurnamen pBaru = findTurnamen(listTurnamen, idTurnamenBaru);
    if (pBaru == NULL) {
        cout << "Gagal: turnamen baru dengan ID " << idTurnamenBaru
             << " tidak ditemukan." << endl;
        return false;
    }

    // e. Turnamen baru tidak boleh sama dengan turnamen lama.
    if (idTurnamenBaru == idTurnamenLama) {
        cout << "Gagal: turnamen baru sama dengan turnamen lama." << endl;
        return false;
    }

    // f. Tim belum boleh terdaftar di turnamen baru.
    if (findRelasi(L, idTim, idTurnamenBaru) != NULL) {
        cout << "Gagal: tim " << pTim->info.namaTim
             << " sudah terdaftar di turnamen " << pBaru->info.namaTurnamen
             << "." << endl;
        return false;
    }

    // g. Kuota turnamen baru belum penuh.
    int terisi = hitungTimDiTurnamen(L, idTurnamenBaru);
    if (terisi >= pBaru->info.kuotaTim) {
        cout << "Gagal: kuota turnamen " << pBaru->info.namaTurnamen
             << " sudah penuh (" << terisi << "/"
             << pBaru->info.kuotaTim << ")." << endl;
        return false;
    }

    // Semua lolos: cukup ganti pointer child pada relasi yang sama.
    pRelasi->child = pBaru;
    cout << "Berhasil: tim " << pTim->info.namaTim << " (" << pTim->info.idTim
         << ") dipindahkan dari turnamen " << pLama->info.namaTurnamen
         << " (" << pLama->info.idTurnamen << ") ke turnamen "
         << pBaru->info.namaTurnamen << " (" << pBaru->info.idTurnamen
         << ")." << endl;
    return true;
}

// Mengganti tim pada satu relasi. Validasi dicek berurutan, lalu pointer
// parent diubah ke alamat tim baru tanpa membuat relasi baru.
bool editRelasiGantiTim(ListRelasi &L, ListTim listTim, ListTurnamen listTurnamen,
                        string idTurnamen, string idTimLama, string idTimBaru) {
    // a. Turnamen harus ada.
    adrTurnamen pTurnamen = findTurnamen(listTurnamen, idTurnamen);
    if (pTurnamen == NULL) {
        cout << "Gagal: turnamen dengan ID " << idTurnamen
             << " tidak ditemukan." << endl;
        return false;
    }

    // b. Tim lama harus ada.
    adrTim pLama = findTim(listTim, idTimLama);
    if (pLama == NULL) {
        cout << "Gagal: tim lama dengan ID " << idTimLama
             << " tidak ditemukan." << endl;
        return false;
    }

    // c. Relasi tim lama dengan turnamen itu harus ada.
    adrRelasi pRelasi = findRelasi(L, idTimLama, idTurnamen);
    if (pRelasi == NULL) {
        cout << "Gagal: relasi tim lama " << idTimLama << " dengan turnamen "
             << idTurnamen << " tidak ditemukan." << endl;
        return false;
    }

    // d. Tim baru harus ada.
    adrTim pBaru = findTim(listTim, idTimBaru);
    if (pBaru == NULL) {
        cout << "Gagal: tim baru dengan ID " << idTimBaru
             << " tidak ditemukan." << endl;
        return false;
    }

    // e. Tim baru tidak boleh sama dengan tim lama.
    if (idTimBaru == idTimLama) {
        cout << "Gagal: tim baru sama dengan tim lama." << endl;
        return false;
    }

    // f. Tim baru minimal punya 5 pemain.
    if (pBaru->info.jumlahPemain < 5) {
        cout << "Gagal: tim baru " << pBaru->info.namaTim
             << " hanya punya " << pBaru->info.jumlahPemain
             << " pemain, minimal 5 pemain." << endl;
        return false;
    }

    // g. Tim baru belum terdaftar di turnamen itu.
    if (findRelasi(L, idTimBaru, idTurnamen) != NULL) {
        cout << "Gagal: tim " << pBaru->info.namaTim
             << " sudah terdaftar di turnamen " << pTurnamen->info.namaTurnamen
             << "." << endl;
        return false;
    }

    // Semua lolos: cukup ganti pointer parent pada relasi yang sama.
    pRelasi->parent = pBaru;
    cout << "Berhasil: peserta turnamen " << pTurnamen->info.namaTurnamen
         << " (" << pTurnamen->info.idTurnamen << ") diganti dari tim "
         << pLama->info.namaTim << " (" << pLama->info.idTim
         << ") ke tim " << pBaru->info.namaTim << " ("
         << pBaru->info.idTim << ")." << endl;
    return true;
}
