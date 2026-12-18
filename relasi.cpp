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

void showChildDariParent(
    ListRelasi LR,
    ListOrganisasi LO
) {
    string id;

    cout << "\nMasukkan ID Organisasi: ";
    getline(cin, id);

    Organisasi* parent = findParent(LO, id);

    if (parent == nullptr) {
        cout << "Organisasi tidak ditemukan!\n";
        return;
    }

    cout << "\n=== ANGGOTA ORGANISASI ===\n";
    cout << "Organisasi: " << parent->namaOrganisasi << endl;

    bool ditemukan = false;
    Relasi* r = LR.head;

    while (r != nullptr) {
        if (r->parent == parent) {
            ditemukan = true;

            cout << "\nNIM     : " << r->child->nim;
            cout << "\nNama    : " << r->child->nama;
            cout << "\nJabatan : " << r->jabatan;
            cout << "\nTahun   : " << r->tahunKepengurusan;
            cout << "\n-------------------------\n";
        }

        r = r->next;
    }

    if (!ditemukan) {
        cout << "Organisasi belum memiliki anggota.\n";
    }
}


void showParentDariChild(
    ListRelasi LR,
    ListAnggota LA
) {
    string nim;

    cout << "\nMasukkan NIM Anggota: ";
    getline(cin, nim);

    Anggota* child = findChild(LA, nim);

    if (child == nullptr) {
        cout << "Anggota tidak ditemukan!\n";
        return;
    }

    cout << "\n=== ORGANISASI YANG DIIKUTI ===\n";
    cout << "Nama Anggota: " << child->nama << endl;

    bool ditemukan = false;
    Relasi* r = LR.head;

    while (r != nullptr) {
        if (r->child == child) {
            ditemukan = true;

            cout << "\nID Organisasi: "
                 << r->parent->idOrganisasi;

            cout << "\nNama Organisasi: "
                 << r->parent->namaOrganisasi;

            cout << "\nJabatan: " << r->jabatan;
            cout << "\nTahun: " << r->tahunKepengurusan;
            cout << "\n-------------------------\n";
        }

        r = r->next;
    }

    if (!ditemukan) {
        cout << "Anggota belum mengikuti organisasi.\n";
    }
}


void showParentDenganChild(
    ListRelasi LR,
    ListOrganisasi LO
) {
    Organisasi* p = LO.head;

    cout << "\n=== ORGANISASI BESERTA ANGGOTA ===\n";

    if (p == nullptr) {
        cout << "Data organisasi kosong!\n";
        return;
    }

    while (p != nullptr) {
        cout << "\nID Organisasi: " << p->idOrganisasi;
        cout << "\nNama: " << p->namaOrganisasi;

        bool ditemukan = false;
        Relasi* r = LR.head;

        while (r != nullptr) {
            if (r->parent == p) {
                ditemukan = true;

                cout << "\nAnggota: " << r->child->nama;
                cout << "\nNIM: " << r->child->nim;
                cout << "\nJabatan: " << r->jabatan;
                cout << "\nTahun Kepengurusan: "
                     << r->tahunKepengurusan << endl;
            }

            r = r->next;
        }

        if (!ditemukan) {
            cout << "Belum memiliki anggota.\n";
        }

        cout << "-----------------------------\n";

        p = p->next;
    }
}

void showChildDenganParent(
    ListRelasi LR,
    ListAnggota LA
) {
    Anggota* p = LA.head;

    cout << "\n=== ANGGOTA BESERTA ORGANISASI ===\n";

    if (p == nullptr) {
        cout << "Data anggota kosong!\n";
        return;
    }

    while (p != nullptr) {
        cout << "\nNIM: " << p->nim;
        cout << "\nNama: " << p->nama;
        cout << "\nProgram Studi: " << p->programStudi;
        cout << "\nSemester: " << p->semester << endl;

        bool ditemukan = false;
        Relasi* r = LR.head;

        while (r != nullptr) {
            if (r->child == p) {
                ditemukan = true;

                cout << "\nOrganisasi: "
                     << r->parent->namaOrganisasi;

                cout << "\nID Organisasi: "
                     << r->parent->idOrganisasi;

                cout << "\nJabatan: " << r->jabatan;
                cout << "\nTahun Kepengurusan: "
                     << r->tahunKepengurusan << endl;
            }

            r = r->next;
        }

        if (!ditemukan) {
            cout << "Belum mengikuti organisasi.\n";
        }

        cout << "-----------------------------\n";

        p = p->next;
    }
}

void countChildDariParent(
    ListRelasi LR,
    ListOrganisasi LO
) {
    string id;
    int jumlah = 0;

    cout << "\nMasukkan ID Organisasi: ";
    getline(cin, id);

    Organisasi* parent = findParent(LO, id);

    if (parent == nullptr) {
        cout << "Organisasi tidak ditemukan!\n";
        return;
    }

    Relasi* r = LR.head;

    while (r != nullptr) {
        if (r->parent == parent) {
            jumlah++;
        }

        r = r->next;
    }

    cout << "\nJumlah anggota organisasi "
         << parent->namaOrganisasi
         << " adalah " << jumlah << endl;
}

void countParentDariChild(
    ListRelasi LR,
    ListAnggota LA
) {
    string nim;
    int jumlah = 0;

    cout << "\nMasukkan NIM Anggota: ";
    getline(cin, nim);

    Anggota* child = findChild(LA, nim);

    if (child == nullptr) {
        cout << "Anggota tidak ditemukan!\n";
        return;
    }

    Relasi* r = LR.head;

    while (r != nullptr) {
        if (r->child == child) {
            jumlah++;
        }

        r = r->next;
    }

    cout << "\nJumlah organisasi yang diikuti "
         << child->nama
         << " adalah " << jumlah << endl;
}

void countChildTanpaParent(
    ListRelasi LR,
    ListAnggota LA
) {
    int jumlah = 0;

    Anggota* p = LA.head;

    while (p != nullptr) {
        bool punyaRelasi = false;

        Relasi* r = LR.head;

        while (r != nullptr) {
            if (r->child == p) {
                punyaRelasi = true;
                break;
            }

            r = r->next;
        }

        if (!punyaRelasi) {
            jumlah++;
        }

        p = p->next;
    }

    cout << "\nJumlah anggota tanpa organisasi: "
         << jumlah << endl;
}

void countParentTanpaChild(
    ListRelasi LR,
    ListOrganisasi LO
) {
    int jumlah = 0;

    Organisasi* p = LO.head;

    while (p != nullptr) {
        bool punyaRelasi = false;

        Relasi* r = LR.head;

        while (r != nullptr) {
            if (r->parent == p) {
                punyaRelasi = true;
                break;
            }

            r = r->next;
        }

        if (!punyaRelasi) {
            jumlah++;
        }

        p = p->next;
    }

    cout << "\nJumlah organisasi tanpa anggota: "
         << jumlah << endl;
}

void editRelasi(
    ListRelasi LR,
    ListOrganisasi LO,
    ListAnggota LA
) {
    string id;

    cout << "\n=== EDIT RELASI ===\n";
    cout << "Masukkan ID Relasi: ";
    getline(cin, id);

    Relasi* r = findRelasiID(LR, id);

    if (r == nullptr) {
        cout << "Relasi tidak ditemukan!\n";
        return;
    }

    cout << "\nRelasi saat ini:\n";

    cout << "Organisasi: "
         << r->parent->namaOrganisasi << endl;

    cout << "Anggota: "
         << r->child->nama << endl;

    cout << "Jabatan: "
         << r->jabatan << endl;

    cout << "\n1. Ganti Anggota dari Organisasi\n";
    cout << "2. Ganti Organisasi dari Anggota\n";
    cout << "Pilihan: ";

    int pilihan;
    cin >> pilihan;
    cin.ignore();

    if (pilihan == 1) {
        string nim;

        cout << "Masukkan NIM Anggota baru: ";
        getline(cin, nim);

        Anggota* childBaru = findChild(LA, nim);

        if (childBaru == nullptr) {
            cout << "Anggota tidak ditemukan!\n";
            return;
        }

        if (cariRelasi(LR, r->parent, childBaru) != nullptr) {
            cout << "Relasi tersebut sudah ada!\n";
            return;
        }

        r->child = childBaru;

        cout << "Anggota berhasil diganti!\n";
    }

    else if (pilihan == 2) {
        string idParent;

        cout << "Masukkan ID Organisasi baru: ";
        getline(cin, idParent);

        Organisasi* parentBaru = findParent(LO, idParent);

        if (parentBaru == nullptr) {
            cout << "Organisasi tidak ditemukan!\n";
            return;
        }

        if (cariRelasi(LR, parentBaru, r->child) != nullptr) {
            cout << "Relasi tersebut sudah ada!\n";
            return;
        }

        r->parent = parentBaru;

        cout << "Organisasi berhasil diganti!\n";
    }

    else {
        cout << "Pilihan tidak valid!\n";
    }
}
