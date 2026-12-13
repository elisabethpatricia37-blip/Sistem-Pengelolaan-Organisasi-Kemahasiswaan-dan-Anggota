#include "anggota.h"
#include "relasi.h"

void createListAnggota(ListAnggota &L) {
    L.head = nullptr;
}

Anggota* findChild(ListAnggota L, string nim) {
    Anggota* p = L.head;

    while (p != nullptr) {
        if (p->nim == nim) {
            return p;
        }
        p = p->next;
    }

    return nullptr;
}

void insertChild(ListAnggota &L) {
    Anggota* baru = new Anggota;

    cout << "\n=== MASUKAN ANGGOTA ===\n";

    cout << "NIM: ";
    getline(cin, baru->nim);

    if (baru->nim.empty() ||
        findChild(L, baru->nim) != nullptr) {
        cout << "NIM kosong atau sudah terdaftar!\n";
        delete baru;
        return;
    }

    cout << "Nama: ";
    getline(cin, baru->nama);

    cout << "Program Studi: ";
    getline(cin, baru->programStudi);

    cout << "Semester: ";
    cin >> baru->semester;
    cin.ignore();

    baru->next = nullptr;

    if (L.head == nullptr) {
        L.head = baru;
    } else {
        Anggota* p = L.head;

        while (p->next != nullptr) {
            p = p->next;
        }

        p->next = baru;
    }

    cout << "Anggota berhasil ditambahkan!\n";
}

void deleteChild(ListAnggota &L, ListRelasi &LR) {
    string nim;

    cout << "\nNIM Anggota yang dihapus: ";
    getline(cin, nim);

    Anggota* target = findChild(L, nim);

    if (target == nullptr) {
        cout << "Anggota tidak ditemukan!\n";
        return;
    }

    Relasi* r = LR.head;
    Relasi* prevR = nullptr;

    while (r != nullptr) {
        if (r->child == target) {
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

    Anggota* p = L.head;
    Anggota* prev = nullptr;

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

    cout << "Anggota dan relasinya berhasil dihapus!\n";
}

void menuFindChild(ListAnggota L) {
    string nim;

    cout << "\nMasukkan NIM: ";
    getline(cin, nim);

    Anggota* p = findChild(L, nim);

    if (p == nullptr) {
        cout << "Anggota tidak ditemukan!\n";
        return;
    }

    cout << "\n=== ANGGOTA DITEMUKAN ===\n";
    cout << "NIM     : " << p->nim << endl;
    cout << "Nama    : " << p->nama << endl;
    cout << "Prodi   : " << p->programStudi << endl;
    cout << "Semester: " << p->semester << endl;
}

void showAllChild(ListAnggota L) {
    Anggota* p = L.head;

    cout << "\n=== SELURUH ANGGOTA ===\n";

    if (p == nullptr) {
        cout << "Data anggota kosong!\n";
        return;
    }

    while (p != nullptr) {
        cout << "\nNIM     : " << p->nim;
        cout << "\nNama    : " << p->nama;
        cout << "\nProdi   : " << p->programStudi;
        cout << "\nSemester: " << p->semester;
        cout << "\n-------------------------\n";

        p = p->next;
    }
}
