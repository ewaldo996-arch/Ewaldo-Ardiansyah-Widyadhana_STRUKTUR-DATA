
#ifndef CIRCULARLIST_H
#define CIRCULARLIST_H

#include <iostream>
#include <string>
using namespace std;

#define Nil nullptr

// Informasi mahasiswa
struct mahasiswa {
    string nama;
    string nim;
    char jenis_kelamin;
    float ipk;
};

typedef mahasiswa infotype;
typedef struct ElmList *address;

// Elemen linked list
struct ElmList {
    infotype info;
    address next;
};

// Struktur list
struct List {
    address First;
};

// 11 fungsi dan prosedur

void CreateList(List &L);

address alokasi(infotype x);

void dealokasi(address &P);

void insertFirst(List &L, address P);

void insertAfter(List &L, address Prec, address P);

void insertLast(List &L, address P);

void deleteFirst(List &L, address &P);

void deleteAfter(List &L, address Prec, address &P);

void deleteLast(List &L, address &P);

address findElm(List L, infotype x);

void printInfo(List L);

#endif
