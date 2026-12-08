
#include "circularlist.h"

// Fungsi membuat data mahasiswa
address createData(string nama, string nim,
                   char jenis_kelamin, float ipk) {

    infotype x;
    address P;

    x.nama = nama;
    x.nim = nim;
    x.jenis_kelamin = jenis_kelamin;
    x.ipk = ipk;

    P = alokasi(x);

    return P;
}

int main() {

    List L;
    address P1, P2;
    infotype x;

    CreateList(L);

    cout << "=== INSERT FIRST, LAST, DAN AFTER ==="
         << endl;

    // Insert First
    P1 = createData("Danu", "04", 'L', 4.00);
    insertFirst(L, P1);

    // Insert Last
    P1 = createData("Fahmi", "06", 'L', 3.45);
    insertLast(L, P1);

    // Insert First
    P1 = createData("Bobi", "02", 'L', 3.71);
    insertFirst(L, P1);

    // Insert First
    P1 = createData("Ali", "01", 'L', 3.30);
    insertFirst(L, P1);

    // Insert Last
    P1 = createData("Gita", "07", 'P', 3.80);
    insertLast(L, P1);

    // Insert After Gita
    x.nim = "07";
    P1 = findElm(L, x);

    P2 = createData("Cindi", "03", 'P', 3.50);
    insertAfter(L, P1, P2);

    // Insert After Bobi
    x.nim = "02";
    P1 = findElm(L, x);

    P2 = createData("Hilmi", "08", 'P', 3.60);
    insertAfter(L, P1, P2);

    // Insert After Danu
    x.nim = "04";
    P1 = findElm(L, x);

    P2 = createData("Eli", "05", 'P', 3.40);
    insertAfter(L, P1, P2);

    // Menampilkan seluruh data
    cout << "\n=== DATA MAHASISWA ==="
         << endl;

    printInfo(L);

    // Mencari mahasiswa
    cout << "\n=== PENCARIAN MAHASISWA ==="
         << endl;

    x.nim = "05";
    P1 = findElm(L, x);

    if (P1 != Nil) {
        cout << "Mahasiswa ditemukan!" << endl;
        cout << "Nama: " << P1->info.nama << endl;
        cout << "NIM : " << P1->info.nim << endl;
    } else {
        cout << "Mahasiswa tidak ditemukan."
             << endl;
    }

    // Menghapus elemen terakhir
    cout << "\n=== DELETE LAST ==="
         << endl;

    deleteLast(L, P1);

    if (P1 != Nil) {
        cout << "Data yang dihapus: "
             << P1->info.nama << endl;

        dealokasi(P1);
    }

    // Menampilkan data setelah penghapusan
    cout << "\n=== DATA SETELAH DELETE ==="
         << endl;

    printInfo(L);

    // Membersihkan seluruh list
    while (L.First != Nil) {
        deleteFirst(L, P1);
        dealokasi(P1);
    }

    return 0;
}
