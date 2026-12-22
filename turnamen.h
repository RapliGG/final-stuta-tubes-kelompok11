#ifndef TURNAMEN_H
#define TURNAMEN_H

#include <string>
using namespace std;

struct Turnamen {
    string idTurnamen;
    string namaTurnamen;
    string format;
    string prizePool;
    string mataUang;
    int kuotaTim;
};

typedef struct elmTurnamen *adrTurnamen;

struct elmTurnamen {
    Turnamen info;
    adrTurnamen next;
};

struct ListTurnamen {
    adrTurnamen first;
};

void createListTurnamen(ListTurnamen &L);

adrTurnamen alokasiTurnamen(Turnamen info);

void insertLastTurnamen(ListTurnamen &L, adrTurnamen P);

adrTurnamen findTurnamen(ListTurnamen L, string idTurnamen);

void showTurnamen(ListTurnamen L);

bool deleteTurnamen(ListTurnamen &L, string idTurnamen);

#endif
