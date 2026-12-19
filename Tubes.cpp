#include "Tubes.h"

void createList(ListFilm &L) {
    L.first = NULL;
}

adrParent createParent(string id, string judul, string jam) {
    adrParent p = new Film;
    p->idFilm = id;
    p->judul = judul;
    p->jam = jam;
    p->firstChild = NULL;
    p->next = NULL;
    return p;
}
// ini insert parent uy
void insertParent(ListFilm &L, adrParent p) {
    if (L.first == NULL) {
        L.first = p;
    } else {
        adrParent q = L.first;
        while (q->next != NULL) {
            q = q->next;
        }
        q->next = p;
    }
}

adrParent findParent(ListFilm L, string id) {
    adrParent p = L.first;
    while (p != NULL) {
        if (p->idFilm == id) {
            return p;
        }
        p = p->next;
    }
    return NULL;
}

void deleteParent(ListFilm &L, string id) {
    adrParent p = L.first;
    adrParent prev = NULL;

    while (p != NULL && p->idFilm != id) {
        prev = p;
        p = p->next;
    }

    if (p == NULL) {
        cout << "Film tidak ditemukan.\n";
        return;
    }

    adrChild c = p->firstChild;
    while (c != NULL) {
        adrChild hapus = c;
        c = c->next;
        delete hapus;
    }

    if (prev == NULL) {
        L.first = p->next;
    } else {
        prev->next = p->next;
    }
    delete p;
    cout << "Film berhasil dihapus.\n";
}

void printParent(ListFilm L) {
    adrParent p = L.first;
    if (p == NULL) {
        cout << "Daftar film kosong.\n";
        return;
    }
    while (p != NULL) {
        cout << p->idFilm << " | " << p->judul << " | Jam " << p->jam << endl;
        p = p->next;
    }
}

adrChild createChild(string id, string nama, string kursi) {
    adrChild c = new Reservasi;
    c->idReservasi = id;
    c->nama = nama;
    c->kursi = kursi;
    c->next = NULL;
    return c;
}

void insertChild(ListFilm &L, string idFilm, adrChild c) {
    adrParent p = findParent(L, idFilm);
    if (p == NULL) {
        cout << "Film tidak ditemukan.\n";
        return;
    }
    if (p->firstChild == NULL) {
        p->firstChild = c;
    } else {
        adrChild q = p->firstChild;
        while (q->next != NULL) {
            q = q->next;
        }
        q->next = c;
    }
    cout << "Reservasi berhasil ditambahkan.\n";
}

adrChild findChild(adrParent p, string idReservasi) {
    adrChild c = p->firstChild;
    while (c != NULL) {
        if (c->idReservasi == idReservasi) {
            return c;
        }
        c = c->next;
    }
    return NULL;
}

void deleteChild(ListFilm &L, string idFilm, string idReservasi) {
    adrParent p = findParent(L, idFilm);
    if (p == NULL) {
        cout << "Film tidak ditemukan.\n";
        return;
    }

    adrChild c = p->firstChild;
    adrChild prev = NULL;
    while (c != NULL && c->idReservasi != idReservasi) {
        prev = c;
        c = c->next;
    }

    if (c == NULL) {
        cout << "Reservasi tidak ditemukan.\n";
        return;
    }

    if (prev == NULL) {
        p->firstChild = c->next;
    } else {
        prev->next = c->next;
    }
    delete c;
    cout << "Reservasi berhasil dihapus.\n";
}

void printChild(ListFilm L, string idFilm) {
    adrParent p = findParent(L, idFilm);
    if (p == NULL) {
        cout << "Film tidak ditemukan.\n";
        return;
    }
    cout << "Reservasi film " << p->judul << ":\n";
    adrChild c = p->firstChild;
    if (c == NULL) {
        cout << "   (belum ada reservasi)\n";
    }
    while (c != NULL) {
        cout << "   - " << c->idReservasi << " | " << c->nama
             << " | Kursi " << c->kursi << endl;
        c = c->next;
    }
}

void printAll(ListFilm L) {
    adrParent p = L.first;
    if (p == NULL) {
        cout << "Data kosong.\n";
        return;
    }
    while (p != NULL) {
        cout << "\nFILM " << p->idFilm << " | " << p->judul
             << " | Jam " << p->jam << endl;
        adrChild c = p->firstChild;
        if (c == NULL) {
            cout << "   (belum ada reservasi)\n";
        }
        while (c != NULL) {
            cout << "   - " << c->idReservasi << " | " << c->nama
                 << " | Kursi " << c->kursi << endl;
            c = c->next;
        }
        p = p->next;
    }
}

void inputParent(ListFilm &L) {
    string id, judul, jam;
    cout << "ID Film : "; cin >> id;
    if (findParent(L, id) != NULL) {
        cout << "ID film sudah dipakai.\n";
        return;
    }
    cout << "Judul   : "; cin.ignore(); getline(cin, judul);
    cout << "Jam     : "; cin >> jam;
    insertParent(L, createParent(id, judul, jam));
    cout << "Film berhasil ditambahkan.\n";
}

void inputChild(ListFilm &L) {
    string idFilm, idR, nama, kursi;
    cout << "ID Film      : "; cin >> idFilm;
    if (findParent(L, idFilm) == NULL) {
        cout << "Film tidak ditemukan.\n";
        return;
    }
    cout << "ID Reservasi : "; cin >> idR;
    cout << "Nama         : "; cin.ignore(); getline(cin, nama);
    cout << "Kursi        : "; cin >> kursi;
    insertChild(L, idFilm, createChild(idR, nama, kursi));
}
