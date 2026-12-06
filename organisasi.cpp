#include "organisasi.h"
#include "relasi.h"

void createListOrganisasi(ListOrganisasi &L) {
    L.head = nullptr;
}

Organisasi* findParent(ListOrganisasi L, string id) {
    Organisasi* p = L.head;

    while (p != nullptr) {
        if (p->idOrganisasi == id) {
            return p;
        }
        p = p->next;
    }

    return nullptr;
}

void insertParent(ListOrganisasi &L) {
    Organisasi* baru = new Organisasi;

    cout << "\n=== MASUKAN ORGANISASI ===\n";

    cout << "ID Organisasi: ";
    getline(cin, baru->idOrganisasi);

    if (baru->idOrganisasi.empty() ||
        findParent(L, baru->idOrganisasi) != nullptr) {
        cout << "ID kosong atau sudah digunakan!\n";
        delete baru;
        return;
    }

    cout << "Nama Organisasi: ";
    getline(cin, baru->namaOrganisasi);


    baru->next = nullptr;

    if (L.head == nullptr) {
        L.head = baru;
    } else {
        Organisasi* p = L.head;

        while (p->next != nullptr) {
            p = p->next;
        }

        p->next = baru;
    }

    cout << "Organisasi berhasil ditambahkan!\n";
}

void deleteParent(ListOrganisasi &L, ListRelasi &LR) {
    string id;

    cout << "\nID Organisasi yang dihapus: ";
    getline(cin, id);

    Organisasi* target = findParent(L, id);

    if (target == nullptr) {
        cout << "Organisasi tidak ditemukan!\n";
        return;
    }

    Relasi* r = LR.head;
    Relasi* prevR = nullptr;

    while (r != nullptr) {
        if (r->parent == target) {
            Relasi* hapus = r;

            if (prevR == nullptr) {
                LR.head = r->next;
            } else {
                prevR->next = r->next;
            }

            r = r->next;
            delete hapus;
        } else {
            prevR = r;
            r = r->next;
        }
    }

    Organisasi* p = L.head;
    Organisasi* prev = nullptr;

    while (p != target) {
        prev = p;
        p = p->next;
    }

    if (prev == nullptr) {
        L.head = p->next;
    } else {
        prev->next = p->next;
    }

    delete p;

    cout << "Organisasi dan relasinya berhasil dihapus!\n";
}

void menuFindParent(ListOrganisasi L) {
    string id;

    cout << "\nMasukkan ID Organisasi: ";
    getline(cin, id);

    Organisasi* p = findParent(L, id);

    if (p == nullptr) {
        cout << "Organisasi tidak ditemukan!\n";
        return;
    }

    cout << "\n=== ORGANISASI DITEMUKAN ===\n";
    cout << "ID     : " << p->idOrganisasi << endl;
    cout << "Nama   : " << p->namaOrganisasi << endl;
}

void showAllParent(ListOrganisasi L) {
    Organisasi* p = L.head;

    cout << "\n=== SELURUH ORGANISASI ===\n";

    if (p == nullptr) {
        cout << "Data organisasi kosong!\n";
        return;
    }

    while (p != nullptr) {
        cout << "\nID     : " << p->idOrganisasi;
        cout << "\nNama   : " << p->namaOrganisasi;
        cout << "\n-------------------------\n";

        p = p->next;
    }
}
