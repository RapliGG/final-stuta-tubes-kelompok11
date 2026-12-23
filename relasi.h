#ifndef RELASI_H
#define RELASI_H

#include <string>
#include "tim.h"
#include "turnamen.h"
using namespace std;

struct InfoRelasi {
    string tanggalDaftar;
    string status;
    int peringkat;
};

typedef struct elmRelasi *adrRelasi;

struct elmRelasi {
    InfoRelasi info;
    adrTim parent;
    adrTurnamen child;
    adrRelasi next;
};

struct ListRelasi {
    adrRelasi first;
};

void createListRelasi(ListRelasi &L);

adrRelasi alokasiRelasi(InfoRelasi info, adrTim parent, adrTurnamen child);

void insertLastRelasi(ListRelasi &L, adrRelasi P);

adrRelasi findRelasi(ListRelasi L, string idTim, string idTurnamen);

int hitungTimDiTurnamen(ListRelasi L, string idTurnamen);

bool insertRelasi(ListRelasi &L, ListTim listTim, ListTurnamen listTurnamen,
                  string idTim, string idTurnamen, InfoRelasi info);

bool deleteRelasi(ListRelasi &L, string idTim, string idTurnamen);

int hapusSemuaRelasiTim(ListRelasi &L, adrTim parent);

int hapusSemuaRelasiTurnamen(ListRelasi &L, adrTurnamen child);

int hapusTimBesertaRelasi(ListTim &listTim, ListRelasi &listRelasi, string idTim);

int hapusTurnamenBesertaRelasi(ListTurnamen &listTurnamen, ListRelasi &listRelasi,
                               string idTurnamen);

void showTurnamenDariTim(ListRelasi L, ListTim listTim, string idTim);

void showTimDariTurnamen(ListRelasi L, ListTurnamen listTurnamen, string idTurnamen);

int hitungTurnamenDariTim(ListRelasi L, ListTim listTim, string idTim);

void showTurnamenTanpaTim(ListRelasi L, ListTurnamen listTurnamen);

void showSemuaTimDanTurnamen(ListRelasi L, ListTim listTim);

void showSemuaTurnamenDanTim(ListRelasi L, ListTurnamen listTurnamen);

void showTimTanpaTurnamen(ListRelasi L, ListTim listTim);

bool editRelasiGantiTurnamen(ListRelasi &L, ListTim listTim, ListTurnamen listTurnamen,
                             string idTim, string idTurnamenLama, string idTurnamenBaru);

bool editRelasiGantiTim(ListRelasi &L, ListTim listTim, ListTurnamen listTurnamen,
                        string idTurnamen, string idTimLama, string idTimBaru);

bool ubahInfoRelasi(ListRelasi &L, string idTim, string idTurnamen, InfoRelasi infoBaru);

#endif
