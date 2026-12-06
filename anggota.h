#ifndef ANGGOTA_H
#define ANGGOTA_H

#include <iostream>
#include <string>
using namespace std;

struct ListRelasi;

struct Anggota {
    string nim;
    string nama;
    string programStudi;
    int semester;

    Anggota* next;
};

struct ListAnggota {
    Anggota* head;
};

void createListAnggota(ListAnggota &L);

Anggota* findChild(ListAnggota L, string nim);

void insertChild(ListAnggota &L);

void deleteChild(ListAnggota &L, ListRelasi &LR);

void menuFindChild(ListAnggota L);

void showAllChild(ListAnggota L);

#endif
