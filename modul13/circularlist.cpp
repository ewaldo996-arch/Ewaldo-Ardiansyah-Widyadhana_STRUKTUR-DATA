
#include "circularlist.h"

// Membuat list kosong
void CreateList(List &L) {
    L.First = Nil;
}

// Alokasi elemen baru
address alokasi(infotype x) {
    address P = new ElmList;

    if (P != Nil) {
        P->info = x;
        P->next = Nil;
    }

    return P;
}

// Menghapus alokasi memori
void dealokasi(address &P) {
    if (P != Nil) {
        delete P;
        P = Nil;
    }
}

// Insert First
void insertFirst(List &L, address P) {
    if (P == Nil) return;

    if (L.First == Nil) {
        L.First = P;
        P->next = P;
    } else {
        address last = L.First;

        while (last->next != L.First) {
            last = last->next;
        }

        P->next = L.First;
        last->next = P;
        L.First = P;
    }
}

// Insert After
void insertAfter(List &L, address Prec, address P) {
    if (L.First == Nil || Prec == Nil || P == Nil)
        return;

    address Q = L.First;
    bool found = false;

    do {
        if (Q == Prec) {
            found = true;
            break;
        }

        Q = Q->next;

    } while (Q != L.First);

    if (!found) return;

    P->next = Prec->next;
    Prec->next = P;
}

// Insert Last
void insertLast(List &L, address P) {
    if (P == Nil) return;

    if (L.First == Nil) {
        insertFirst(L, P);
    } else {
        address last = L.First;

        while (last->next != L.First) {
            last = last->next;
        }

        P->next = L.First;
        last->next = P;
    }
}

// Delete First
void deleteFirst(List &L, address &P) {
    P = L.First;

    if (P == Nil) return;

    if (P->next == P) {
        L.First = Nil;
    } else {
        address last = L.First;

        while (last->next != L.First) {
            last = last->next;
        }

        L.First = P->next;
        last->next = L.First;
    }

    P->next = Nil;
}

// Delete After
void deleteAfter(List &L, address Prec, address &P) {
    P = Nil;

    if (L.First == Nil || Prec == Nil)
        return;

    address Q = L.First;
    bool found = false;

    do {
        if (Q == Prec) {
            found = true;
            break;
        }

        Q = Q->next;

    } while (Q != L.First);

    if (!found) return;

    P = Prec->next;

    if (P == Prec) {
        L.First = Nil;
    } else {
        Prec->next = P->next;

        if (P == L.First) {
            L.First = P->next;
        }
    }

    P->next = Nil;
}

// Delete Last
void deleteLast(List &L, address &P) {
    P = Nil;

    if (L.First == Nil) return;

    if (L.First->next == L.First) {
        P = L.First;
        L.First = Nil;
        P->next = Nil;
    } else {
        address Prec = L.First;

        while (Prec->next->next != L.First) {
            Prec = Prec->next;
        }

        P = Prec->next;
        Prec->next = L.First;
        P->next = Nil;
    }
}

// Find Element berdasarkan NIM
address findElm(List L, infotype x) {
    if (L.First == Nil) {
        return Nil;
    }

    address P = L.First;

    do {
        if (P->info.nim == x.nim) {
            return P;
        }

        P = P->next;

    } while (P != L.First);

    return Nil;
}

// Menampilkan seluruh data mahasiswa
void printInfo(List L) {
    if (L.First == Nil) {
        cout << "Circular List kosong.\n";
        return;
    }

    address P = L.First;
    int no = 1;

    do {
        cout << "Mahasiswa ke-" << no++ << endl;

        cout << "Nama          : "
             << P->info.nama << endl;

        cout << "NIM           : "
             << P->info.nim << endl;

        cout << "Jenis Kelamin : "
             << P->info.jenis_kelamin << endl;

        cout << "IPK           : "
             << P->info.ipk << endl;

        cout << "-----------------------------"
             << endl;

        P = P->next;

    } while (P != L.First);
}
