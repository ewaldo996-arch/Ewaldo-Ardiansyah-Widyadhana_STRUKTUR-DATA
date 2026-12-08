
#include "multilist.h"

// Pengecekan list kosong
bool ListEmpty(listinduk L) {
    return L.first == Nil;
}

bool ListEmptyAnak(listanak L) {
    return L.first == Nil;
}

// Membuat list kosong
void CreateList(listinduk &L) {
    L.first = Nil;
    L.last = Nil;
}

void CreateListAnak(listanak &L) {
    L.first = Nil;
    L.last = Nil;
}

// Alokasi elemen
address alokasi(infotypeinduk X) {
    address P = new elemen_list_induk;

    if (P != Nil) {
        P->info = X;
        P->next = Nil;
        P->prev = Nil;
        CreateListAnak(P->lanak);
    }

    return P;
}

address_anak alokasiAnak(infotypeanak X) {
    address_anak P = new elemen_list_anak;

    if (P != Nil) {
        P->info = X;
        P->next = Nil;
        P->prev = Nil;
    }

    return P;
}

// Dealokasi
void dealokasi(address P) {
    if (P != Nil) {
        delete P;
    }
}

void dealokasiAnak(address_anak P) {
    if (P != Nil) {
        delete P;
    }
}

// Pencarian elemen induk
address findElm(listinduk L, infotypeinduk X) {
    address P = L.first;

    while (P != Nil) {
        if (P->info == X) {
            return P;
        }
        P = P->next;
    }

    return Nil;
}

// Pencarian elemen anak
address_anak findElm(listanak L, infotypeanak X) {
    address_anak P = L.first;

    while (P != Nil) {
        if (P->info == X) {
            return P;
        }
        P = P->next;
    }

    return Nil;
}

// Mengecek alamat induk
bool fFindElm(listinduk L, address P) {
    address Q = L.first;

    while (Q != Nil) {
        if (Q == P) return true;
        Q = Q->next;
    }

    return false;
}

// Mengecek alamat anak
bool fFindElmanak(listanak L, address_anak P) {
    address_anak Q = L.first;

    while (Q != Nil) {
        if (Q == P) return true;
        Q = Q->next;
    }

    return false;
}

// Mencari elemen sebelum induk
address findBefore(listinduk L, address P) {
    if (P == Nil || P == L.first) return Nil;

    address Q = L.first;

    while (Q != Nil && Q->next != P) {
        Q = Q->next;
    }

    return Q;
}

// Mencari elemen sebelum anak
address_anak findBeforeAnak(listanak L,
                            infotypeanak X,
                            address_anak P) {
    if (P == Nil || P == L.first) return Nil;

    address_anak Q = L.first;

    while (Q != Nil && Q->next != P) {
        Q = Q->next;
    }

    return Q;
}

// INSERT INDUK
void insertFirst(listinduk &L, address P) {
    if (P == Nil) return;

    P->prev = Nil;
    P->next = L.first;

    if (L.first != Nil) {
        L.first->prev = P;
    } else {
        L.last = P;
    }

    L.first = P;
}

void insertAfter(listinduk &L, address P, address Prec) {
    if (P == Nil || Prec == Nil || !fFindElm(L, Prec))
        return;

    P->prev = Prec;
    P->next = Prec->next;

    if (Prec->next != Nil) {
        Prec->next->prev = P;
    } else {
        L.last = P;
    }

    Prec->next = P;
}

void insertLast(listinduk &L, address P) {
    if (P == Nil) return;

    if (ListEmpty(L)) {
        insertFirst(L, P);
    } else {
        P->next = Nil;
        P->prev = L.last;

        L.last->next = P;
        L.last = P;
    }
}

// INSERT ANAK
void insertFirstAnak(listanak &L, address_anak P) {
    if (P == Nil) return;

    P->prev = Nil;
    P->next = L.first;

    if (L.first != Nil) {
        L.first->prev = P;
    } else {
        L.last = P;
    }

    L.first = P;
}

void insertAfterAnak(listanak &L, address_anak P,
                     address_anak Prec) {
    if (P == Nil || Prec == Nil || !fFindElmanak(L, Prec))
        return;

    P->prev = Prec;
    P->next = Prec->next;

    if (Prec->next != Nil) {
        Prec->next->prev = P;
    } else {
        L.last = P;
    }

    Prec->next = P;
}

void insertLastAnak(listanak &L, address_anak P) {
    if (P == Nil) return;

    if (ListEmptyAnak(L)) {
        insertFirstAnak(L, P);
    } else {
        P->next = Nil;
        P->prev = L.last;

        L.last->next = P;
        L.last = P;
    }
}

// DELETE INDUK
void delFirst(listinduk &L, address &P) {
    P = L.first;

    if (P == Nil) return;

    L.first = P->next;

    if (L.first != Nil) {
        L.first->prev = Nil;
    } else {
        L.last = Nil;
    }

    P->next = Nil;
    P->prev = Nil;
}

void delLast(listinduk &L, address &P) {
    P = L.last;

    if (P == Nil) return;

    L.last = P->prev;

    if (L.last != Nil) {
        L.last->next = Nil;
    } else {
        L.first = Nil;
    }

    P->next = Nil;
    P->prev = Nil;
}

void delAfter(listinduk &L, address &P, address Prec) {
    P = Nil;

    if (Prec == Nil || Prec->next == Nil ||
        !fFindElm(L, Prec)) return;

    P = Prec->next;
    Prec->next = P->next;

    if (P->next != Nil) {
        P->next->prev = Prec;
    } else {
        L.last = Prec;
    }

    P->next = Nil;
    P->prev = Nil;
}

// Menghapus induk beserta seluruh anaknya
void delP(listinduk &L, infotypeinduk X) {
    address P = findElm(L, X);

    if (P == Nil) return;

    address_anak A = P->lanak.first;

    while (A != Nil) {
        address_anak nextA = A->next;
        dealokasiAnak(A);
        A = nextA;
    }

    P->lanak.first = Nil;
    P->lanak.last = Nil;

    if (P == L.first) {
        address T;
        delFirst(L, T);
    } else {
        address Prec = findBefore(L, P);
        address T;
        delAfter(L, T, Prec);
    }

    dealokasi(P);
}

// DELETE ANAK
void delFirstAnak(listanak &L, address_anak &P) {
    P = L.first;

    if (P == Nil) return;

    L.first = P->next;

    if (L.first != Nil) {
        L.first->prev = Nil;
    } else {
        L.last = Nil;
    }

    P->next = Nil;
    P->prev = Nil;
}

void delLastAnak(listanak &L, address_anak &P) {
    P = L.last;

    if (P == Nil) return;

    L.last = P->prev;

    if (L.last != Nil) {
        L.last->next = Nil;
    } else {
        L.first = Nil;
    }

    P->next = Nil;
    P->prev = Nil;
}

void delAfterAnak(listanak &L, address_anak &P,
                  address_anak Prec) {
    P = Nil;

    if (Prec == Nil || Prec->next == Nil ||
        !fFindElmanak(L, Prec)) return;

    P = Prec->next;
    Prec->next = P->next;

    if (P->next != Nil) {
        P->next->prev = Prec;
    } else {
        L.last = Prec;
    }

    P->next = Nil;
    P->prev = Nil;
}

void delPAnak(listanak &L, infotypeanak X) {
    address_anak P = findElm(L, X);

    if (P == Nil) return;

    if (P == L.first) {
        address_anak T;
        delFirstAnak(L, T);
    } else {
        address_anak Prec = findBeforeAnak(L, X, P);
        address_anak T;
        delAfterAnak(L, T, Prec);
    }

    dealokasiAnak(P);
}

// Menampilkan data anak
void printInfoAnak(listanak L) {
    address_anak P = L.first;

    while (P != Nil) {
        cout << P->info << " ";
        P = P->next;
    }
}

// Menampilkan data induk dan anak
void printInfo(listinduk L) {
    address P = L.first;

    if (P == Nil) {
        cout << "List induk kosong.\n";
        return;
    }

    while (P != Nil) {
        cout << "Induk " << P->info << " -> Anak: ";

        if (ListEmptyAnak(P->lanak)) {
            cout << "(kosong)";
        } else {
            printInfoAnak(P->lanak);
        }

        cout << endl;
        P = P->next;
    }
}

// Menghitung jumlah induk
int nbList(listinduk L) {
    int n = 0;
    address P = L.first;

    while (P != Nil) {
        n++;
        P = P->next;
    }

    return n;
}

// Menghitung jumlah anak
int nbListAnak(listanak L) {
    int n = 0;
    address_anak P = L.first;

    while (P != Nil) {
        n++;
        P = P->next;
    }

    return n;
}

// Menghapus seluruh list
void delAll(listinduk &L) {
    address P;

    while (!ListEmpty(L)) {
        delFirst(L, P);

        address_anak A = P->lanak.first;

        while (A != Nil) {
            address_anak nextA = A->next;
            dealokasiAnak(A);
            A = nextA;
        }

        dealokasi(P);
    }
}
