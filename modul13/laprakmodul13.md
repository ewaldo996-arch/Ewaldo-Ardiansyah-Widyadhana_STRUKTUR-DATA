# <h1 align="center">Laporan Praktikum Modul 13 - MULTI LINKED LIST</h1>

<p align="center">Ewaldo Ardiansyah Widyadhana - 109082500008</p>

## Dasar Teori

Struktur data Linked List merupakan struktur data linear yang terdiri dari kumpulan elemen atau node yang saling terhubung menggunakan pointer. Setiap node memiliki bagian informasi (data) dan pointer yang berfungsi untuk menunjukkan hubungan dengan node lainnya. Berbeda dengan array yang memiliki ukuran tetap, Linked List memungkinkan penambahan dan penghapusan elemen secara dinamis melalui pengaturan pointer dan alokasi memori.

Multi Linked List merupakan struktur data yang terdiri dari beberapa list yang saling berhubungan. Setiap elemen dalam list dapat memiliki list tersendiri. Pada umumnya, Multi Linked List memiliki dua bagian, yaitu list induk dan list anak. List induk berfungsi sebagai tempat penyimpanan data utama, sedangkan list anak berisi data yang berhubungan dengan elemen induk tertentu. Dalam penerapannya, penambahan maupun penghapusan data anak harus memperhatikan hubungan dengan induknya. Apabila sebuah elemen induk dihapus, seluruh elemen anak yang terhubung dengannya juga harus dihapus.

Circular Linked List merupakan salah satu jenis Linked List yang memiliki hubungan melingkar antara setiap elemennya. Pada struktur ini, pointer dari elemen terakhir akan menunjuk kembali ke elemen pertama sehingga tidak terdapat pointer terakhir yang bernilai NULL. Circular Linked List dapat digunakan untuk menyimpan dan mengelola data secara berulang. Operasi yang dapat dilakukan meliputi pembuatan list, penambahan elemen, pencarian data, penghapusan elemen, dan menampilkan seluruh isi list.

Dalam implementasi Linked List menggunakan bahasa pemrograman C++, terdapat konsep pointer, alokasi memori, dan dealokasi memori. Pointer digunakan untuk menyimpan alamat suatu elemen, sedangkan alokasi memori digunakan untuk menyediakan ruang penyimpanan bagi elemen baru. Dealokasi memori berfungsi untuk mengembalikan ruang penyimpanan yang sudah tidak digunakan. Dengan memahami konsep-konsep tersebut, struktur data Multi Linked List dan Circular Linked List dapat diterapkan untuk mengelola data secara dinamis dan terstruktur.
## Guided

### 1. MLL.h

```C++
#ifndef MLL_H
#define MLL_H

#include<iostream>
#include<string>

using namespace std;

struct DataMakanan
{
    string idMakanan;
    string namaMakanan;
    float harga;
};

struct KategoriMakanan
{
    string idKategori;
    string namaKategori;
};

typedef struct nodeParent *NodeParent;
typedef struct nodeChild *NodeChild;

struct nodeChild
{
    DataMakanan isidata;
    NodeChild next;
    NodeChild prev;
};

struct listAnak
{
    NodeChild first;
    NodeChild last;
};

struct nodeParent
{
    KategoriMakanan isidata;
    NodeParent next;
    NodeParent prev;
    listAnak L_Anak;
};

struct listInduk
{
    NodeParent first;
    NodeParent last;
};

bool isEmptyInduk(listInduk LInduk);
bool isEmptyAnak(listAnak LAnak);
void createListInduk(listInduk &LInduk);
void createListAnak(listAnak &LAnak);

NodeParent alokasiNodeParent(string idKategori, string namaKategori);
NodeChild alokasiNodeChild(string idMakana, string namaMakanan, float harga);
void dealokasiNodeChild(NodeChild &nodeAnak);
void dealokasiNodeParent(NodeChild &nodeInduk);

void insertFirstParent(listInduk &LInduk, NodeParent nodeBaruParent);
void insertLastParent(listInduk &LInduk, NodeParent nodeBaruParent);
void insertAfterParent(listInduk &LInduk, NodeParent nodeBaruParent, NodeParent nodePrevParent);
void deleteFirstParent(listInduk &LInduk);
void deleteLastParent(listInduk &LInduk);
void deleteAfterParent(listInduk &LInduk, NodeParent nodePrev);
void findParentByID(listInduk &LInduk, string IDCari);
void updateDataParentByID(listInduk &LInduk, string IDCari, string newNamaKategori);

void insertFirstChild(listAnak &LAnak, NodeChild nodeBaruChild);
void insertLastChild(listAnak &LAnak, NodeChild nodeBaruChild);
void insertAfterChild(listAnak &LAnak, NodeChild nodeBaruChild, NodeChild nodePrevChild);
void deleteFirstChild(listAnak &LAnak);
void deleteLastChild(listAnak &LAnak);
void deleteAfterChild(listAnak &LAnak, NodeChild nodePrev);
void findChildByID(listInduk &LInduk, string IDCari);
void updateDataChildByID(listAnak &LAnak, string IDCari, string newNamaKategori, float newHarga);

void printStrukturMLL(listInduk &LInduk);
void printListInduk(listInduk &LInduk);
void printListAnak(listInduk &LInduk, nodeParent nodeInduk);

void hapusListInduk(listInduk &LInduk);
void hapusListAnak(listAnak &LAnak);

#endif
```

penjelasan singkat guided 1

### 2. implementasi MLL.cpp

```C++
#include "mll.h"
#include <iostream>
#include <string>

using namespace std;

// isEmpty & create list
bool isEmptyInduk(listInduk LInduk)
{
    if (LInduk.first == NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool isEmptyAnak(listAnak LAnak)
{
    if (LAnak.first == NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createListInduk(listInduk &LInduk)
{
    LInduk.first = LInduk.last = NULL;
}

void createListAnak(listAnak &LAnak)
{
    LAnak.first = LAnak.last = NULL;
}

// alokasi & dealokasi
NodeParent alokasiNodeParent(string idKategori, string namaKategori)
{
    NodeParent nodeBaruParent = new nodeParent;
    nodeBaruParent->isidata.idKategori = idKategori;
    nodeBaruParent->isidata.namaKategori = namaKategori;
    nodeBaruParent->next = NULL;
    nodeBaruParent->prev = NULL;
    createListAnak(nodeBaruParent->L_Anak);
    return nodeBaruParent;
}

NodeChild alokasiNodeChild(string idMakanan, string namaMakanan, float harga)
{
    NodeChild nodeBaruChild = new nodeChild;
    nodeBaruChild->isidata.idMakanan = idMakanan;
    nodeBaruChild->isidata.namaMakanan = namaMakanan;
    nodeBaruChild->isidata.harga = harga;
    nodeBaruChild->next = NULL;
    nodeBaruChild->prev = NULL;
    return nodeBaruChild;
}

void dealokasiNodeChild(NodeChild &nodeAnak)
{
    if (nodeAnak != NULL)
    {
        nodeAnak->next = nodeAnak->prev = NULL;
        delete nodeAnak;
        nodeAnak = NULL;
    }
}

void dealokasiNodeParent(NodeParent &nodeInduk)
{
    if (nodeInduk != NULL)
    {
        nodeInduk->next = nodeInduk->prev = NULL;
        delete nodeInduk;
        nodeInduk = NULL;
    }
}

// operasi pada parent
void insertFirstParent(listInduk &LInduk, NodeParent nodeBaruParent)
{
    if (isEmptyInduk(LInduk) == true)
    {
        LInduk.first = LInduk.last = nodeBaruParent;
    }
    else
    {
        nodeBaruParent->next = LInduk.first;
        LInduk.first->prev = nodeBaruParent;
        LInduk.first = nodeBaruParent;
    }
    cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam urutan pertama di list Induk!" << endl;
}

void insertLastParent(listInduk &LInduk, NodeParent nodeBaruParent)
{
    if (isEmptyInduk(LInduk) == true)
    {
        LInduk.first = LInduk.last = nodeBaruParent;
    }
    else
    {
        nodeBaruParent->prev = LInduk.last;
        LInduk.last->next = nodeBaruParent;
        LInduk.last = nodeBaruParent;
    }
    cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam urutan terakhir di list Induk!" << endl;
}

void insertAfterParent(listInduk &LInduk, NodeParent nodeBaruParent, NodeParent nodePrevParent)
{
    if (nodePrevParent == NULL)
    {
        cout << "Node Prev Parent tidak valid!" << endl;
    }
    else
    {
        if (nodePrevParent == LInduk.last)
        {
            insertLastParent(LInduk, nodeBaruParent);
            return;
        }
        else
        {
            nodeBaruParent->next = nodePrevParent->next;
            nodeBaruParent->prev = nodePrevParent;
            (nodePrevParent->next)->prev = nodeBaruParent;
            nodePrevParent->next = nodeBaruParent;
            cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam list induk setelah node parent " << nodePrevParent->isidata.namaKategori << endl;
        }
    }
}

void deleteFirstParent(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeHapus = LInduk.first;
        if (LInduk.first == LInduk.last)
        { // KASUS KHUSUS 1 ELEMEN
            LInduk.first = NULL;
            LInduk.last = NULL;
        }
        else
        {
            LInduk.first = LInduk.first->next;
            LInduk.first->prev = NULL;
            nodeHapus->next = NULL;
        }
        if (nodeHapus->L_Anak.first != NULL)
        {
            hapusListAnak(nodeHapus->L_Anak);
        }
        dealokasiNodeParent(nodeHapus);
        cout << "Node pertama list induk berhasil dihapus beserta anak-anaknya!" << endl;
    }
}

void deleteLastParent(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeHapus = LInduk.last;
        if (LInduk.first == LInduk.last)
        {
            LInduk.first = NULL;
            LInduk.last = NULL;
        }
        else
        {
            LInduk.last = LInduk.last->prev;
            nodeHapus->prev = NULL;
            LInduk.last->next = NULL;
        }
        if (nodeHapus->L_Anak.first != NULL)
        {
            hapusListAnak(nodeHapus->L_Anak);
        }
        dealokasiNodeParent(nodeHapus);
        cout << "Node terakhir list induk berhasil dihapus beserta anak-anaknya!" << endl;
    }
}

void deleteAfterParent(listInduk &LInduk, NodeParent nodePrev)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        if (nodePrev != NULL && nodePrev->next != NULL)
        {
            NodeParent nodeHapus = nodePrev->next;
            nodePrev->next = nodeHapus->next;
            if (nodeHapus->next != NULL)
            {
                (nodeHapus->next)->prev = nodePrev;
            }
            else
            {
                LInduk.last = nodePrev;
            }
            nodeHapus->next = NULL;
            if (nodeHapus->L_Anak.first != NULL)
            {
                hapusListAnak(nodeHapus->L_Anak);
            }
            dealokasiNodeParent(nodeHapus);
            cout << "Node parent setelah node " << nodePrev->isidata.namaKategori << " berhasil dihapus beserta anak-anaknya!" << endl;
        }
        else
        {
            cout << "Node prev tidak valid!" << endl;
        }
    }
}

void findParentByID(listInduk &LInduk, string IDCari)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantu = LInduk.first;
        int index = 1;
        int ketemu = false;
        while (nodeBantu != NULL)
        {
            if (nodeBantu->isidata.idKategori == IDCari)
            {
                cout << "Data ID parent ditemukan pada list induk posisi ke-" << index << "!" << endl;
                cout << "ID : " << nodeBantu->isidata.idKategori << endl;
                cout << "Posisi dalam list induk : posisi ke-" << index << endl;
                cout << "Nama Kategori : " << nodeBantu->isidata.namaKategori << endl;
                ketemu = true;
                break;
            }
            else
            {
                nodeBantu = nodeBantu->next;
                index++;
            }
        }
        if (!ketemu)
        {
            cout << "Data ID parent tidak ditemukan didalam list induk!" << endl;
        }
    }
}

void updateDataParentByID(listInduk &LInduk, string IDCari, string newNamaKategori)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantu = LInduk.first;
        bool ketemu = false;
        while (nodeBantu != NULL)
        {
            if (nodeBantu->isidata.idKategori == IDCari)
            {
                // Proses Update
                nodeBantu->isidata.namaKategori = newNamaKategori;
                cout << "Update Parent Berhasil!" << endl;
                cout << "Node parent dengan ID " << IDCari << " berhasil diupdate menjadi : " << endl;
                cout << "Nama Kategori baru  : " << newNamaKategori << endl;
                ketemu = true;
                break;
            }
            else
            {
                nodeBantu = nodeBantu->next;
            }
        }
        if (!ketemu)
        {
            cout << "Parent dengan ID " << IDCari << " tidak ditemukan" << endl;
        }
    }
}

// operasi pada child
void insertFirstChild(listAnak &LAnak, NodeChild nodeBaruChild)
{
    if (isEmptyAnak(LAnak))
    {
        LAnak.first = LAnak.last = nodeBaruChild;
    }
    else
    {
        nodeBaruChild->next = LAnak.first;
        LAnak.first->prev = nodeBaruChild;
        LAnak.first = nodeBaruChild;
    }
    cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam urutan pertama di list Anak!" << endl;
}

void insertLastChild(listAnak &LAnak, NodeChild nodeBaruChild)
{
    if (isEmptyAnak(LAnak))
    {
        LAnak.first = LAnak.last = nodeBaruChild;
    }
    else
    {
        nodeBaruChild->prev = LAnak.last;
        LAnak.last->next = nodeBaruChild;
        LAnak.last = nodeBaruChild;
    }
    cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam urutan terakhir di list Anak!" << endl;
}

void insertAfterChild(listAnak &LAnak, NodeChild nodeBaruChild, NodeChild nodePrevChild)
{
    if (nodePrevChild == NULL)
    {
        cout << "Node Prev Parent tidak valid!" << endl;
    }
    else
    {
        if (nodePrevChild == LAnak.last)
        {
            insertLastChild(LAnak, nodeBaruChild);
            return;
        }
        else
        {
            nodeBaruChild->next = nodePrevChild->next;
            nodeBaruChild->prev = nodePrevChild;
            (nodePrevChild->next)->prev = nodeBaruChild;
            nodePrevChild->next = nodeBaruChild;
            cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam list anak setelah node child " << nodePrevChild->isidata.namaMakanan << endl;
        }
    }
}

void deleteFirstChild(listAnak &LAnak)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List anak kosong!" << endl;
    }
    else
    {
        NodeChild nodeHapus = LAnak.first;
        if (LAnak.first == LAnak.last)
        { // KASUS KHUSUS 1 ELEMEN
            LAnak.first = NULL;
            LAnak.last = NULL;
        }
        else
        {
            LAnak.first = LAnak.first->next;
            LAnak.first->prev = NULL;
            nodeHapus->next = NULL;
        }
        dealokasiNodeChild(nodeHapus);
        cout << "Node pertama list anak berhasil dihapus!" << endl;
    }
}

void deleteLastChild(listAnak &LAnak)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List anak kosong!" << endl;
    }
    else
    {
        NodeChild nodeHapus = LAnak.last;
        if (LAnak.first == LAnak.last)
        {
            LAnak.first = NULL;
            LAnak.last = NULL;
        }
        else
        {
            LAnak.last = LAnak.last->prev;
            nodeHapus->prev = NULL;
            LAnak.last->next = NULL;
        }
        dealokasiNodeChild(nodeHapus);
        cout << "Node terakhir list anak berhasil dihapus!" << endl;
    }
}

void deleteAfterChild(listAnak &LAnak, NodeChild nodePrev)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        if (nodePrev != NULL && nodePrev->next != NULL)
        {
            NodeChild nodeHapus = nodePrev->next;
            nodePrev->next = nodeHapus->next;
            if (nodeHapus->next != NULL)
            {
                (nodeHapus->next)->prev = nodePrev;
            }
            else
            {
                LAnak.last = nodePrev;
            }
            nodeHapus->next = NULL;
            dealokasiNodeChild(nodeHapus);
            cout << "Node child setelah node " << nodePrev->isidata.namaMakanan << " berhasil dihapus!" << endl;
        }
        else
        {
            cout << "Node prev tidak valid!" << endl;
        }
    }
}

void findChildByID(listInduk &LInduk, string IDCari)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int indexParent = 1;
        int ketemu = false;
        while (nodeBantuParent != NULL)
        {
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            int indexChild = 1;
            while (nodeBantuChild != NULL)
            {
                if (nodeBantuChild->isidata.idMakanan == IDCari)
                {
                    cout << "Data ID child ditemukan pada list anak dari node parent " << nodeBantuParent->isidata.namaKategori << " pada posisi ke-" << indexChild << "!" << endl;
                    cout << "--- Data Child ---" << endl;
                    cout << "ID Child : " << nodeBantuChild->isidata.idMakanan << endl;
                    cout << "Posisi dalam list anak : posisi ke-" << indexChild << endl;
                    cout << "Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                    cout << "Harga : " << nodeBantuChild->isidata.harga << endl;
                    cout << "---------------------------" << endl;
                    cout << "--- Data Parent ---" << endl;
                    cout << "ID Parent : " << nodeBantuParent->isidata.idKategori << endl;
                    cout << "Posisi dalam list induk : posisi ke-" << indexParent << endl;
                    cout << "Nama kategori : " << nodeBantuParent->isidata.namaKategori << endl;
                    ketemu = true;
                    break;
                }
                else
                {
                    nodeBantuChild = nodeBantuChild->next;
                    indexChild++;
                }
            }
            if (ketemu)
            {
                break;
            }
            else
            {
                nodeBantuParent = nodeBantuParent->next;
                indexParent++;
            }
        }
        if (!ketemu)
        {
            cout << "Data ID child tidak ditemukan didalam list anak!" << endl;
        }
    }
}

void updateDataChildByID(listInduk &LInduk, string IDCari, string newNamaMakanan, float newHarga)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        bool ketemu = false;
        // Loop Parent (karena child ada di dalam parent)
        while (nodeBantuParent != NULL)
        {
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            // Loop Child
            while (nodeBantuChild != NULL)
            {
                if (nodeBantuChild->isidata.idMakanan == IDCari)
                {
                    // Proses Update
                    nodeBantuChild->isidata.namaMakanan = newNamaMakanan;
                    nodeBantuChild->isidata.harga = newHarga;
                    cout << "Update Child Berhasil!" << endl;
                    cout << "Lokasi : Ada di dalam Parent " << nodeBantuParent->isidata.namaKategori << endl;
                    cout << "Node child dengan ID " << IDCari << " berhasil diupdate menjadi : " << endl;
                    cout << "Nama Makanan Baru  : " << newNamaMakanan << endl;
                    cout << "Harga Baru : " << newHarga << endl;
                    ketemu = true;
                    break; // Break loop child
                }
                else
                {
                    nodeBantuChild = nodeBantuChild->next;
                }
            }
            if (ketemu)
            {
                break; // Break loop parent jika sudah ketemu di dalam
            }
            else
            {
                nodeBantuParent = nodeBantuParent->next;
            }
        }
        if (!ketemu)
        {
            cout << "Child dengan ID " << IDCari << " tidak ditemukan di parent manapun." << endl;
        }
    }
}

// operasi print
void printStrukturMLL(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int indexParent = 1;
        while (nodeBantuParent != NULL)
        {
            cout << "=== Parent " << indexParent << " ===" << endl;
            cout << "ID Kategori : " << nodeBantuParent->isidata.idKategori << endl;
            cout << "Nama Kategori : " << nodeBantuParent->isidata.namaKategori << endl;

            // print list anak dari node parentnya
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            if (nodeBantuChild == NULL)
            {
                cout << "  (tidak ada child)" << endl;
            }
            else
            {
                int indexChild = 1;
                while (nodeBantuChild != NULL)
                {
                    cout << "  - Child " << indexChild << " :" << endl;
                    cout << "      ID Makanan : " << nodeBantuChild->isidata.idMakanan << endl;
                    cout << "      Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                    cout << "      Harga : " << nodeBantuChild->isidata.harga << endl;
                    nodeBantuChild = nodeBantuChild->next;
                    indexChild++;
                }
            }
            cout << "---------------------------" << endl;
            nodeBantuParent = nodeBantuParent->next;
            indexParent++;
        }
    }
}

void printListInduk(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List induk Kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int index = 1;
        while (nodeBantuParent != NULL)
        {
            cout << "=== Parent " << index << " ===" << endl;
            cout << "ID Kategori : " << nodeBantuParent->isidata.idKategori << endl;
            cout << "Nama Kategori : " << nodeBantuParent->isidata.namaKategori << endl;
            cout << "---------------------------" << endl;
            nodeBantuParent = nodeBantuParent->next;
            index++;
        }
    }
}

void printListAnak(listInduk &LInduk, NodeParent nodeInduk)
{
    if (isEmptyInduk(LInduk) == true || nodeInduk == NULL)
    {
        cout << "List induk kosong atau node induk tidak valid!" << endl;
    }
    else
    {
        NodeChild nodeBantuChild = nodeInduk->L_Anak.first;
        if (nodeBantuChild == NULL)
        {
            cout << "node parent " << nodeInduk->isidata.namaKategori << " tidak memiliki list anak!" << endl;
        }
        else
        {
            cout << "=== List Anak Node Parent " << nodeInduk->isidata.namaKategori << " ===" << endl;
            int index = 1;
            while (nodeBantuChild != NULL)
            {
                cout << "Child " << index << " :" << endl;
                cout << "ID Makanan : " << nodeBantuChild->isidata.idMakanan << endl;
                cout << "Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                cout << "Harga : " << nodeBantuChild->isidata.harga << endl;
                cout << "---------------------------" << endl;
                nodeBantuChild = nodeBantuChild->next;
                index++;
            }
        }
    }
}

// operasi hapus list
void hapusListInduk(listInduk &LInduk)
{
    NodeParent nodeBantu = LInduk.first;
    while (nodeBantu != NULL)
    {
        NodeParent nodeHapus = nodeBantu;
        nodeBantu = nodeBantu->next;
        // panggil prosedur hapusListAnak() untuk menghapus child-child nya
        hapusListAnak(nodeHapus->L_Anak);
        dealokasiNodeParent(nodeHapus);
    }
    LInduk.first = LInduk.last = NULL;
}

void hapusListAnak(listAnak &LAnak)
{
    NodeChild nodeBantu = LAnak.first;
    while (nodeBantu != NULL)
    {
        NodeChild nodeHapus = nodeBantu;
        nodeBantu = nodeBantu->next;
        dealokasiNodeChild(nodeHapus);
    }
    LAnak.first = LAnak.last = NULL;
}
```

penjelasan singkat guided 2

### 3. main.cpp

```C++
#include "mll.h"
#include <iostream>

using namespace std;

int main()
{
    // 1. Inisialisasi List
    listInduk L;
    createListInduk(L);
    cout << "=== MENU RESTORAN DIBUAT ===" << endl
         << endl;

    // 2. Membuat Data Parent (Kategori Makanan)
    // Kita simpan pointer-nya agar mudah memasukkan anak nanti
    NodeParent Kat1 = alokasiNodeParent("K01", "Makanan Berat");
    insertFirstParent(L, Kat1);

    NodeParent Kat2 = alokasiNodeParent("K02", "Minuman");
    insertAfterParent(L, Kat2, Kat1);

    NodeParent Kat3 = alokasiNodeParent("K03", "Dessert");
    insertLastParent(L, Kat3);

    cout << endl;

    // 3. Memasukkan Data Child (Menu Makanan) ke Kategori Tertentu

    // --> Isi Kategori Makanan Berat (K01)
    NodeChild Mkn1 = alokasiNodeChild("M01", "Nasi Goreng Spesial", 25000);
    insertFirstChild(Kat1->L_Anak, Mkn1);

    NodeChild Mkn2 = alokasiNodeChild("M02", "Ayam Bakar Madu", 30000);
    insertLastChild(Kat1->L_Anak, Mkn2);

    // --> Isi Kategori Minuman (K02)
    NodeChild Min1 = alokasiNodeChild("D01", "Es Teh Manis", 5000);
    insertLastChild(Kat2->L_Anak, Min1);

    NodeChild Min2 = alokasiNodeChild("D02", "Jus Alpukat", 15000);
    insertFirstChild(Kat2->L_Anak, Min2);

    // --> Isi Kategori Dessert (K03)
    NodeChild Des1 = alokasiNodeChild("S01", "Puding Coklat", 10000);
    insertLastChild(Kat3->L_Anak, Des1);
    cout << endl;

    cout << "=== TAMPILAN AWAL MENU ===" << endl;
    printStrukturMLL(L);
    cout << endl;

    // 4. Test Pencarian (Find)
    cout << "=== TEST PENCARIAN ===" << endl;
    findParentByID(L, "K02"); // Cari Kategori Minuman
    cout << "---------------------------" << endl;
    findChildByID(L, "M01"); // Cari Nasi Goreng
    cout << "---------------------------" << endl;
    findChildByID(L, "X99"); // Cari data ngawur (harus not found)
    cout << "---------------------------" << endl;
    cout << endl;

    // 5. Test Update Data
    cout << "=== TEST UPDATE ===" << endl;
    // Update Nama Kategori (Parent)
    // Mengubah "Dessert" menjadi "Makanan Penutup"
    updateDataParentByID(L, "K03", "Makanan Penutup");
    cout << "---------------------------" << endl;

    // Update Data Makanan (Child)
    // Mengubah "Nasi Goreng Spesial" jadi "Nasgor Gila", harga naik jadi 28000
    updateDataChildByID(L, "M01", "Nasgor Gila", 28000);
    cout << "---------------------------" << endl;

    cout << "\n=== SETELAH UPDATE ===" << endl;
    // Kita cek apakah data berubah
    printListInduk(L); // Cek nama kategori saja
    cout << endl;
    printListAnak(L, Kat1); // Cek list anak di kategori 1
    cout << endl;

    // 6. Test Penghapusan (Delete)
    cout << "=== TEST DELETE ===" << endl;

    // Hapus Child: Hapus Jus Alpukat (D02) dari Minuman
    cout << "> Menghapus Child D02..." << endl;
    deleteFirstChild(Kat2->L_Anak);

    // Hapus Parent: Hapus Kategori Dessert/Makanan Penutup (K03)
    // DeleteLastParent akan menghapus elemen terakhir (K03)
    cout << "> Menghapus Parent Terakhir (K03)..." << endl;
    deleteLastParent(L);

    cout << "\n=== TAMPILAN AKHIR MENU ===" << endl;
    printStrukturMLL(L);

    return 0;
}
```

penjelasan singkat guided 3

## Unguided

### 1. Multilist.h

```C++

#ifndef MULTILIST_H
#define MULTILIST_H

#include <iostream>
using namespace std;

#define Nil nullptr

typedef int infotypeanak;
typedef int infotypeinduk;

typedef struct elemen_list_induk *address;
typedef struct elemen_list_anak *address_anak;

struct elemen_list_anak {
    infotypeanak info;
    address_anak next;
    address_anak prev;
};

struct listanak {
    address_anak first;
    address_anak last;
};

struct elemen_list_induk {
    infotypeinduk info;
    listanak lanak;
    address next;
    address prev;
};

struct listinduk {
    address first;
    address last;
};

bool ListEmpty(listinduk L);
bool ListEmptyAnak(listanak L);

void CreateList(listinduk &L);
void CreateListAnak(listanak &L);

address alokasi(infotypeinduk X);
address_anak alokasiAnak(infotypeanak X);

void dealokasi(address P);
void dealokasiAnak(address_anak P);

address findElm(listinduk L, infotypeinduk X);
address_anak findElm(listanak L, infotypeanak X);

bool fFindElm(listinduk L, address P);
bool fFindElmanak(listanak L, address_anak P);

address findBefore(listinduk L, address P);
address_anak findBeforeAnak(listanak L,
                            infotypeanak X,
                            address_anak P);

void insertFirst(listinduk &L, address P);
void insertAfter(listinduk &L, address P, address Prec);
void insertLast(listinduk &L, address P);

void insertFirstAnak(listanak &L, address_anak P);
void insertAfterAnak(listanak &L, address_anak P,
                     address_anak Prec);
void insertLastAnak(listanak &L, address_anak P);

void delFirst(listinduk &L, address &P);
void delLast(listinduk &L, address &P);
void delAfter(listinduk &L, address &P, address Prec);
void delP(listinduk &L, infotypeinduk X);

void delFirstAnak(listanak &L, address_anak &P);
void delLastAnak(listanak &L, address_anak &P);
void delAfterAnak(listanak &L, address_anak &P,
                  address_anak Prec);
void delPAnak(listanak &L, infotypeanak X);

void printInfo(listinduk L);
int nbList(listinduk L);

void printInfoAnak(listanak Lanak);
int nbListAnak(listanak Lanak);

void delAll(listinduk &L);

#endif

```
File multilist.h merupakan file header yang berfungsi untuk mendeklarasikan struktur data, tipe data, pointer, serta fungsi dan prosedur yang digunakan dalam program Multi Linked List. Pada file ini terdapat dua struktur utama, yaitu elemen list induk dan elemen list anak. Elemen induk memiliki informasi data, pointer next dan prev, serta list anak yang terhubung dengannya. Sementara itu, elemen anak memiliki informasi data dan pointer untuk menghubungkan elemen lainnya. File ini juga berisi deklarasi fungsi untuk membuat list, melakukan alokasi memori, pencarian, penambahan, penghapusan, menghitung jumlah elemen, dan menampilkan data.

### 2. Multilist.cpp

```C++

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

```
File multilist.cpp merupakan file implementasi yang berisi seluruh fungsi dan prosedur yang telah dideklarasikan pada multilist.h. File ini digunakan untuk mengatur proses pengelolaan data pada Multi Linked List, mulai dari membuat list kosong, mengalokasikan dan membebaskan memori, mencari elemen induk maupun anak, serta menambahkan elemen pada posisi pertama, setelah elemen tertentu, dan posisi terakhir. Selain itu, file ini juga mengimplementasikan proses penghapusan elemen induk dan anak, menampilkan seluruh informasi, menghitung jumlah elemen, serta menghapus seluruh data dalam list. Dengan adanya file ini, hubungan antara list induk dan list anak dapat dikelola dengan baik.

### 3. main.cpp

```C++

#include "multilist.h"

int main() {
    listinduk L;
    CreateList(L);

    // Membuat elemen induk
    address peg1 = alokasi(1);
    address peg2 = alokasi(2);
    address peg3 = alokasi(3);

    insertLast(L, peg1);
    insertLast(L, peg2);
    insertLast(L, peg3);

    // Menambahkan anak pada induk 1
    insertLastAnak(peg1->lanak, alokasiAnak(101));
    insertLastAnak(peg1->lanak, alokasiAnak(102));
    insertFirstAnak(peg1->lanak, alokasiAnak(100));

    // Menambahkan anak pada induk 2
    insertLastAnak(peg2->lanak, alokasiAnak(201));
    insertLastAnak(peg2->lanak, alokasiAnak(202));

    // Menambahkan anak pada induk 3
    insertLastAnak(peg3->lanak, alokasiAnak(301));

    cout << "=== DATA MULTI LINKED LIST ===\n";
    printInfo(L);

    cout << "\nJumlah induk: " << nbList(L) << endl;

    cout << "Jumlah anak induk 1: "
         << nbListAnak(peg1->lanak) << endl;

    // Pencarian induk
    cout << "\n=== PENCARIAN ===\n";

    address hasil = findElm(L, 2);

    if (hasil != Nil) {
        cout << "Induk 2 ditemukan.\n";
    }

    // Pencarian anak
    address_anak hasilAnak =
        findElm(peg1->lanak, 102);

    if (hasilAnak != Nil) {
        cout << "Anak 102 ditemukan.\n";
    }

    // Menghapus anak
    cout << "\n=== HAPUS ANAK 102 ===\n";

    delPAnak(peg1->lanak, 102);
    printInfo(L);

    // Menghapus induk beserta anak
    cout << "\n=== HAPUS INDUK 3 ===\n";

    delP(L, 3);
    printInfo(L);

    // Menghapus seluruh list
    delAll(L);

    cout << "\nJumlah induk setelah delAll: "
         << nbList(L) << endl;

    return 0;
}

```

File main.cpp merupakan program utama yang digunakan untuk menjalankan dan menguji seluruh fungsi Multi Linked List yang telah dibuat pada file multilist.cpp. Pada file ini dilakukan pembuatan list induk, penambahan beberapa elemen induk dan anak, pencarian data, serta penghapusan elemen tertentu. Program juga menampilkan seluruh data induk beserta anaknya dan menghitung jumlah elemen yang terdapat dalam list. Melalui file ini, dapat diketahui apakah seluruh fungsi Multi Linked List sudah berjalan sesuai dengan yang diharapkan.

### Output Unguided 1 :

##### Output 1

![Screenshot Output Unguided 1_1](https://github.com/ewaldo996-arch/Ewaldo-Ardiansyah-Widyadhana_STRUKTUR-DATA/blob/main/output%20_ss/outputmodul13.1.png)

penjelasan unguided 1

## Circularlist

### 1..Circularlist.h

```C++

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

```
File circularlist.h merupakan file header yang berfungsi untuk mendeklarasikan struktur data dan fungsi yang digunakan dalam Circular Linked List. Pada file ini dibuat struktur data mahasiswa yang terdiri dari nama, NIM, jenis kelamin, dan IPK. Selain itu, terdapat struktur elemen list yang memiliki informasi mahasiswa dan pointer next untuk menghubungkan setiap elemen. File ini juga berisi deklarasi 11 fungsi dan prosedur, yaitu membuat list, alokasi, dealokasi, insert first, insert after, insert last, delete first, delete after, delete last, find element, dan print information. Deklarasi tersebut menjadi dasar dalam pembuatan program Circular Linked List.

### 2. Circularlist.cpp

```C++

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

```
File circularlist.cpp merupakan file implementasi yang berisi seluruh fungsi dan prosedur yang telah dideklarasikan dalam circularlist.h. File ini mengatur proses pengelolaan data mahasiswa menggunakan struktur Circular Linked List. Proses yang dilakukan meliputi pembuatan list kosong, penambahan elemen di awal maupun akhir list, penyisipan elemen setelah posisi tertentu, pencarian mahasiswa berdasarkan NIM, serta penghapusan elemen dari list. Selain itu, terdapat fungsi untuk menampilkan seluruh data mahasiswa. Ciri utama dari implementasi ini adalah elemen terakhir akan menunjuk kembali ke elemen pertama sehingga membentuk hubungan melingkar.

### 3. main.cpp

```C++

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

```

File main.cpp merupakan program utama yang digunakan untuk menguji seluruh fungsi Circular Linked List dengan menggunakan data mahasiswa. Pada file ini terdapat fungsi createData() yang digunakan untuk membuat data mahasiswa berdasarkan nama, NIM, jenis kelamin, dan IPK. Program kemudian melakukan proses penambahan data menggunakan insert first, insert last, dan insert after. Setelah itu, program menampilkan seluruh data mahasiswa, melakukan pencarian berdasarkan NIM, serta menghapus data mahasiswa menggunakan fungsi delete last. Dengan adanya program utama ini, seluruh fungsi Circular Linked List dapat diuji dan diketahui hasil kerjanya melalui output yang ditampilkan pada terminal.

### Output Unguided 2 :

##### Output 1

![Screenshot Output Unguided 2_1](https://github.com/ewaldo996-arch/Ewaldo-Ardiansyah-Widyadhana_STRUKTUR-DATA/blob/main/output%20_ss/outputmodul13.2.png)


##### Output 2

![Screenshot Output Unguided 2_2](https://github.com/ewaldo996-arch/Ewaldo-Ardiansyah-Widyadhana_STRUKTUR-DATA/blob/main/output%20_ss/outputmodul13.3.png)


## Kesimpulan

Pada praktikum Modul 13, dilakukan implementasi struktur data Multi Linked List dan Circular Linked List menggunakan bahasa pemrograman C++. Multi Linked List digunakan untuk menghubungkan list induk dengan list anak, sehingga satu elemen induk dapat memiliki beberapa elemen anak. Sementara itu, Circular Linked List merupakan struktur data yang memiliki hubungan melingkar, yaitu elemen terakhir menunjuk kembali ke elemen pertama. Melalui praktikum ini, dapat dipahami cara kerja pointer, alokasi memori, penambahan data, pencarian data, penghapusan data, dan penampilan informasi menggunakan struktur data linked list.

## Referensi

[1] Triase. (2020). Diktat Edisi Revisi : STRUKTUR DATA. Medan: UNIVERSTAS ISLAM NEGERI SUMATERA UTARA MEDAN.
<br>[2] Indahyati, Uce., Rahmawati Yunianita. (2020). "BUKU AJAR ALGORITMA DAN PEMROGRAMAN DALAM BAHASA C++". Sidoarjo: Umsida Press. Diakses pada 10 Maret 2024 melalui https://doi.org/10.21070/2020/978-623-6833-67-4.
<br>...
