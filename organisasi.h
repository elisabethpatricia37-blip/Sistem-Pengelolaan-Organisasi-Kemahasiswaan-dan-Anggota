#ifndef ORGANISASI_H
#define ORGANISASI_H

#include <iostream>
#include <string>
using namespace std;

struct ListRelasi;

struct Organisasi {
    string idOrganisasi;
    string namaOrganisasi;
    string bidang;
    int tahunBerdiri;

    Organisasi* next;
};

struct ListOrganisasi {
    Organisasi* head;
};

void createListOrganisasi(ListOrganisasi &L);

Organisasi* findParent(ListOrganisasi L, string id);

void insertParent(ListOrganisasi &L);

void deleteParent(ListOrganisasi &L, ListRelasi &LR);

void menuFindParent(ListOrganisasi L);

void showAllParent(ListOrganisasi L);

#endif
