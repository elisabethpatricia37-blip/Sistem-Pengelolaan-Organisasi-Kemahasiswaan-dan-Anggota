#ifndef RELASI_H
#define RELASI_H

#include <iostream>
#include <string>
#include "organisasi.h"
#include "anggota.h"

using namespace std;

struct Relasi {
    string idRelasi;
    string jabatan;
    int tahunKepengurusan;

    Organisasi* parent;
    Anggota* child;

    Relasi* next;
};

struct ListRelasi {
    Relasi* head;
};

void createListRelasi(ListRelasi &L);

Relasi* findRelasiID(ListRelasi L, string id);

Relasi* cariRelasi(
    ListRelasi L,
    Organisasi* parent,
    Anggota* child
);

void insertRelation(
    ListRelasi &LR,
    ListOrganisasi LO,
    ListAnggota LA
);

void deleteRelation(ListRelasi &LR);

void findRelation(
    ListRelasi LR,
    ListOrganisasi LO,
    ListAnggota LA
);

void showChildDariParent(
    ListRelasi LR,
    ListOrganisasi LO
);

void showParentDariChild(
    ListRelasi LR,
    ListAnggota LA
);

void showParentDenganChild(
    ListRelasi LR,
    ListOrganisasi LO
);

void showChildDenganParent(
    ListRelasi LR,
    ListAnggota LA
);

void countChildDariParent(
    ListRelasi LR,
    ListOrganisasi LO
);

void countParentDariChild(
    ListRelasi LR,
    ListAnggota LA
);

void countChildTanpaParent(
    ListRelasi LR,
    ListAnggota LA
);

void countParentTanpaChild(
    ListRelasi LR,
    ListOrganisasi LO
);

void editRelasi(
    ListRelasi LR,
    ListOrganisasi LO,
    ListAnggota LA
);

#endif
