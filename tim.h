#ifndef TIM_H
#define TIM_H

#include <string>
using namespace std;

struct Tim {
    string idTim;
    string namaTim;
    string region;
    int jumlahPemain;
};

typedef struct elmTim *adrTim;

struct elmTim {
    Tim info;
    adrTim next;
};

struct ListTim {
    adrTim first;
};

void createListTim(ListTim &L);

adrTim alokasiTim(Tim info);

void insertLastTim(ListTim &L, adrTim P);

adrTim findTim(ListTim L, string idTim);

void showTim(ListTim L);

bool deleteTim(ListTim &L, string idTim);

#endif
