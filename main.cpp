#include <iostream>
#include "organisasi.h"
#include "anggota.h"
#include "relasi.h"

using namespace std;

int main() {

    ListOrganisasi LO;
    ListAnggota LA;
    ListRelasi LR;

    createListOrganisasi(LO);
    createListAnggota(LA);
    createListRelasi(LR);

    int pilihan;

    do {
        cout << " SISTEM PENGELOLAAN DATA ORGANISASI\n";
        cout << "       KEMAHASISWAAN DAN ANGGOTA\n";
        cout << "========================================\n";

        cout << "1. Masukan Organisasi\n";
        cout << "2. Masukan Anggota\n";
        cout << "3. Masukan Relasi\n";

        cout << "4. Hapus Organisasi\n";
        cout << "5. Hapus Anggota\n";
        cout << "6. Hapus Relasi\n";

        cout << "7. Temukan Organisasi\n";
        cout << "8. Temukan Anggota\n";
        cout << "9. Temukan Relasi\n";

        cout << "10. Tampilkan Seluruh Organisasi\n";
        cout << "11. Tampilkan Seluruh Anggota\n";
        cout << "12. Tampilkan Anggota dari Organisasi Tertentu\n";
        cout << "13. Tampilkan Organisasi dari Anggota Tertentu\n";
        cout << "14. Tampilkan Organisasi beserta Anggota dan Relasi\n";
        cout << "15. Tampilkan Anggota beserta Organisasi dan Relasi\n";
        cout << "16. Count Anggota dari Organisasi Tertentu\n";
        cout << "17. Count Organisasi dari Anggota Tertentu\n";
        cout << "18. Count Anggota tanpa Organisasi\n";
        cout << "19. Count Organisasi tanpa Anggota\n";
        cout << "20. Edit Relasi\n";


        cout << "\n0. Keluar\n";
        cout << "========================================\n";
        cout << "Masukkan pilihan: ";

        cin >> pilihan;
        cin.ignore();

        switch (pilihan) {

            case 1:
                insertParent(LO);
                break;

            case 2:
                insertChild(LA);
                break;

            case 3:
                insertRelation(LR, LO, LA);
                break;

            case 4:
                deleteParent(LO, LR);
                break;

            case 5:
                deleteChild(LA, LR);
                break;

            case 6:
                deleteRelation(LR);
                break;

            case 7:
                menuFindParent(LO);
                break;

            case 8:
                menuFindChild(LA);
                break;

            case 9:
                findRelation(LR, LO, LA);
                break;

            case 10:
                showAllParent(LO);
                break;

            case 11:
                showAllChild(LA);
                break;

            case 12:
                showChildDariParent(LR, LO);
                break;

            case 13:
                showParentDariChild(LR, LA);
                break;

            case 14:
                showParentDenganChild(LR, LO);
                break;

            case 15:
                showChildDenganParent(LR, LA);
                break;

            case 16:
                countChildDariParent(LR, LO);
                break;
            case 17:
                countParentDariChild(LR, LA);
                break;

            case 18:
                countChildTanpaParent(LR, LA);
                break;

            case 19:
                countParentTanpaChild(LR, LO);
                break;

            case 20:
                editRelasi(LR, LO, LA);
                break;

            case 0:
                cout << "\nProgram selesai. Terima kasih!\n";
                break;

            default:
                cout << "\nPilihan tidak valid!\n";
        }

    } while (pilihan != 0);

    while (LR.head != nullptr) {
        Relasi* hapus = LR.head;
        LR.head = LR.head->next;
        delete hapus;
    }

    while (LO.head != nullptr) {
        Organisasi* hapus = LO.head;
        LO.head = LO.head->next;
        delete hapus;
    }

    while (LA.head != nullptr) {
        Anggota* hapus = LA.head;
        LA.head = LA.head->next;
        delete hapus;
    }

    return 0;
}
