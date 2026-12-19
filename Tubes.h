#ifndef TUBES_H_INCLUDED
#define TUBES_H_INCLUDED
#include <iostream>
#include <string>

using namespace std;

struct Reservasi;
struct Film;
typedef Reservasi* adrChild;
typedef Film* adrParent;

struct Reservasi {
    string idReservasi;
    string nama;
    string kursi;
    adrChild next;
};

struct Film {
    string idFilm;
    string judul;
    string jam;
    adrChild firstChild;
    adrParent next;
};

struct ListFilm {
    adrParent first;
};

void createList(ListFilm &L);
adrParent createParent(string id, string judul, string jam);
void insertParent(ListFilm &L, adrParent p);
void deleteParent(ListFilm &L, string id);
adrParent findParent(ListFilm L, string id);
void printParent(ListFilm L);
adrChild createChild(string id, string nama, string kursi);
void insertChild(ListFilm &L, string idFilm, adrChild c);
void deleteChild(ListFilm &L, string idFilm, string idReservasi);
adrChild findChild(adrParent p, string idReservasi);
void printChild(ListFilm L, string idFilm);
void inputParent(ListFilm &L);
void inputChild(ListFilm &L);
void printAll(ListFilm L);

#endif
