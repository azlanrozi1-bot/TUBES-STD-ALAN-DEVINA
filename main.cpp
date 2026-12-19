#include "Tubes.h"

int main() {
    ListFilm L;
    createList(L);

    int pilih;
    string id, idR;

    do {
        cout << "\n=== SISTEM JADWAL FILM & RESERVASI BIOSKOP ===\n";
        cout << "1. Insert Film\n";
        cout << "2. Delete Film\n";
        cout << "3. Cari Film\n";
        cout << "4. Tampilkan Film\n";
        cout << "5. Insert Reservasi\n";
        cout << "6. Delete Reservasi\n";
        cout << "7. Tampilkan Reservasi per Film\n";
        cout << "8. Tampilkan Semua\n";
        cout << "0. Keluar\n";
        cout << "Pilih: ";
        cin >> pilih;
        cout << endl;

        if (pilih == 1) {
            inputParent(L);
        } else if (pilih == 2) {
            cout << "ID Film : "; cin >> id;
            deleteParent(L, id);
        } else if (pilih == 3) {
            cout << "ID Film : "; cin >> id;
            adrParent p = findParent(L, id);
            if (p != NULL) {
                cout << "Ditemukan: " << p->judul << " | Jam " << p->jam << endl;
            } else {
                cout << "Film tidak ditemukan.\n";
            }
        } else if (pilih == 4) {
            printParent(L);
        } else if (pilih == 5) {
            inputChild(L);
        } else if (pilih == 6) {
            cout << "ID Film      : "; cin >> id;
            cout << "ID Reservasi : "; cin >> idR;
            deleteChild(L, id, idR);
        } else if (pilih == 7) {
            cout << "ID Film : "; cin >> id;
            printChild(L, id);
        } else if (pilih == 8) {
            printAll(L);
        } else if (pilih == 0) {
            cout << "Terima kasih!\n";
        } else {
            cout << "Menu tidak valid.\n";
        }
    } while (pilih != 0);

    return 0;
}
