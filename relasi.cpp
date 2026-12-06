#include "relasi.h"

void createListRelasi(ListRelasi &L) {
    L.head = nullptr;
}

Relasi* findRelasiID(ListRelasi L, string id) {
    Relasi* p = L.head;

    while (p != nullptr) {
        if (p->idRelasi == id) {
            return p;
        }
        p = p->next;
    }

    return nullptr;
}

Relasi* cariRelasi(
    ListRelasi L,
    Organisasi* parent,
    Anggota* child
) {
    Relasi* p = L.head;

    while (p != nullptr) {
        if (p->parent == parent &&
            p->child == child) {
            return p;
        }

        p = p->next;
    }

    return nullptr;
}

void insertRelation(
    ListRelasi &LR,
    ListOrganisasi LO,
    ListAnggota LA
) {
    string id, nim;

    cout << "\n=== MASUKAN RELASI ===\n";

    cout << "ID Organisasi: ";
    getline(cin, id);

    Organisasi* parent = findParent(LO, id);

    if (parent == nullptr) {
        cout << "Organisasi tidak ditemukan!\n";
        return;
    }

    cout << "NIM Anggota: ";
    getline(cin, nim);

    Anggota* child = findChild(LA, nim);

    if (child == nullptr) {
        cout << "Anggota tidak ditemukan!\n";
        return;
    }

    if (cariRelasi(LR, parent, child) != nullptr) {
        cout << "Relasi sudah tersedia!\n";
        return;
    }

    Relasi* baru = new Relasi;

    cout << "ID Relasi: ";
    getline(cin, baru->idRelasi);

    if (baru->idRelasi.empty() ||
        findRelasiID(LR, baru->idRelasi) != nullptr) {
        cout << "ID relasi kosong atau sudah digunakan!\n";
        delete baru;
        return;
    }

    cout << "Jabatan: ";
    getline(cin, baru->jabatan);

    cout << "Tahun Kepengurusan: ";
    cin >> baru->tahunKepengurusan;
    cin.ignore();

    baru->parent = parent;
    baru->child = child;
    baru->next = nullptr;

    if (LR.head == nullptr) {
        LR.head = baru;
    } else {
        Relasi* p = LR.head;

        while (p->next != nullptr) {
            p = p->next;
        }

        p->next = baru;
    }

    cout << "Relasi berhasil ditambahkan!\n";
}

void deleteRelation(ListRelasi &LR) {
    string id;

    cout << "\nID Relasi yang dihapus: ";
    getline(cin, id);

    Relasi* p = LR.head;
    Relasi* prev = nullptr;

    while (p != nullptr && p->idRelasi != id) {
        prev = p;
        p = p->next;
    }

    if (p == nullptr) {
        cout << "Relasi tidak ditemukan!\n";
        return;
    }

    if (prev == nullptr) {
        LR.head = p->next;
    } else {
        prev->next = p->next;
    }

    delete p;

    cout << "Relasi berhasil dihapus!\n";
}

void findRelation(
    ListRelasi LR,
    ListOrganisasi LO,
    ListAnggota LA
) {
    string id, nim;

    cout << "\nID Organisasi: ";
    getline(cin, id);

    cout << "NIM Anggota: ";
    getline(cin, nim);

    Organisasi* parent = findParent(LO, id);
    Anggota* child = findChild(LA, nim);

    if (parent == nullptr || child == nullptr) {
        cout << "Organisasi atau anggota tidak ditemukan!\n";
        return;
    }

    Relasi* r = cariRelasi(LR, parent, child);

    if (r == nullptr) {
        cout << "Organisasi dan anggota tidak memiliki relasi!\n";
        return;
    }

    cout << "\n=== RELASI DITEMUKAN ===\n";
    cout << "ID Relasi: " << r->idRelasi << endl;
    cout << "Organisasi: " << parent->namaOrganisasi << endl;
    cout << "Anggota: " << child->nama << endl;
    cout << "Jabatan: " << r->jabatan << endl;
    cout << "Tahun Kepengurusan: "
         << r->tahunKepengurusan << endl;
}
