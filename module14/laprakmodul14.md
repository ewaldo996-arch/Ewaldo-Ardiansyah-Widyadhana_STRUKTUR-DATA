# <h1 align="center">Laporan Praktikum Modul 14 - GRAPH</h1>

<p align="center">Ewaldo Ardiansyah Widyadhana - 109082500008</p>

## Dasar Teori

Graph merupakan struktur data non-linear yang terdiri dari sekumpulan node (vertex) dan edge yang menghubungkan antar-node. Pada latihan ini digunakan graph tidak berarah, yaitu graph yang hubungan antar-node tidak memiliki arah tertentu. Implementasi graph menggunakan Multi Linked List dengan memanfaatkan pointer untuk menghubungkan setiap node dan edge secara dinamis.

Metode penelusuran graph yang digunakan adalah Depth First Search (DFS) dan Breadth First Search (BFS). DFS melakukan penelusuran dengan mengunjungi node sedalam mungkin sebelum kembali ke node sebelumnya, sedangkan BFS melakukan penelusuran berdasarkan tingkat kedalaman dengan menggunakan struktur data Queue. Kedua metode tersebut menggunakan penanda visited untuk memastikan setiap node hanya dikunjungi satu kali.


## Guided

### 1. File Header graph

```C++
#ifndef GRAPH_H
#define GRAPH_H
#include <iostream>

using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode
{
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge
{
    adrNode Node;
    adrEdge Next;
};

struct Graph
{
    adrNode First;
};

void CreateGraph(Graph &G);
adrNode AlokasiNode(infoGraph data);
adrEdge AlokasiEdge(adrNode nodeTujuan);
void InsertNode(Graph &G, infoGraph data);
adrNode FindNode(Graph G, infoGraph data);
void ConnectNode(Graph &G, infoGraph info1, infoGraph info2);
void PrintInfoGraph(Graph G);

void DisconnectNode(adrNode Node1, adrNode Node2);
void DeleteNode(Graph &G, infoGraph X);
void ResetVisited(Graph &G);
void PrintBFS(Graph G, infoGraph StartInfo);
void PrintDFS(Graph G, infoGraph StartInfo);
#endif
```

penjelasan singkat guided 1

File header ini mendefinisikan struktur data utama untuk graf tak berarah berbasis adjacency list beserta deklarasi fungsinya, mencakup Graph (pointer ke node pertama), ElmNode (menyimpan karakter info, status visited, firstEdge, dan Next), serta ElmEdge (pointer ke node tujuan dan edge berikutnya).

### 2. Code Utama graph

```C++
#include "graph.h"
#include <iostream>
#include <queue>
#include <stack>
using namespace std;

void CreateGraph(Graph &G)
{
    G.First = NULL;
}

adrNode AlokasiNode(infoGraph data)
{
    adrNode nodeBaru = new ElmNode;
    nodeBaru->info = data;
    nodeBaru->visited = 0;
    nodeBaru->firstEdge = NULL;
    nodeBaru->Next = NULL;
    return nodeBaru;
}

adrEdge AlokasiEdge(adrNode nodeTujuan)
{
    adrEdge edgeBaru = new ElmEdge;
    edgeBaru->Node = nodeTujuan;
    edgeBaru->Next = NULL;
    return edgeBaru;
}

void InsertNode(Graph &G, infoGraph data)
{
    adrNode nodeBaru = AlokasiNode(data);
    if (G.First == NULL)
    {
        G.First = nodeBaru;
    }
    else
    {
        adrNode nodeBantu = G.First;
        while (nodeBantu->Next != NULL)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeBaru;
    }
}

adrNode FindNode(Graph G, infoGraph data)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        if (nodeBantu->info == data)
        {
            return nodeBantu;
        }
        nodeBantu = nodeBantu->Next;
    }
    return NULL;
}

void ConnectNode(Graph &G, infoGraph info1, infoGraph info2)
{
    adrNode node1 = FindNode(G, info1);
    adrNode node2 = FindNode(G, info2);

    if(node1 != NULL && node2 != NULL)
    {
        adrEdge Edge1 = AlokasiEdge(node2);
        Edge1->Next = node1->firstEdge;
        node1->firstEdge = Edge1;

        adrEdge Edge2 = AlokasiEdge(node1);
        Edge2->Next = node2->firstEdge;
        node2->firstEdge = Edge2;
    }
    else
    {
        cout<< "Node tidak ditemukan!" << endl;
    }
}

void PrintInfoGraph(Graph G)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        cout << "Node " << nodeBantu->info << " terhubung ke: ";
        adrEdge edgeBantu = nodeBantu->firstEdge;
        while(edgeBantu != NULL)
        {
            cout << edgeBantu->Node->info << " ";
            edgeBantu = edgeBantu->Next;
        }
        cout << endl;
        nodeBantu = nodeBantu->Next;
    }
}

void DisconnectNode(adrNode Node1, adrNode Node2)
{
    if (Node1 != NULL && Node2 != NULL)
    {
        adrEdge edgeBantu = Node1->firstEdge;
        adrEdge PrevE = NULL;

        // Cari edge yang mengarah ke node2 di dalam list milik node1
        while (edgeBantu != NULL && edgeBantu->Node != Node2)
        {
            PrevE = edgeBantu;
            edgeBantu = edgeBantu->Next;
        }

        if (edgeBantu != NULL)
        { // jika Edge ditemukan
            if (PrevE == NULL)
            {
                // Hapus edge pertama
                Node1->firstEdge = edgeBantu->Next;
            }
            else
            {
                // Hapus edge di tengah/akhir
                PrevE->Next = edgeBantu->Next;
            }
            delete edgeBantu;
        }
    }
}

void DeleteNode(Graph &G, infoGraph X)
{
    adrNode nodeHapus = FindNode(G, X);
    if (nodeHapus == NULL)
    {
        cout << "Node tidak ditemukan." << endl;
        return;
    }

    adrNode nodeLainnya = G.First;
    while(nodeLainnya != NULL)
    {
        DisconnectNode(nodeLainnya, nodeHapus);
        nodeLainnya = nodeLainnya->Next;
    }

    adrEdge edgeBantu = nodeHapus->firstEdge;
    while(edgeBantu != NULL)
    {
        adrEdge tempE = edgeBantu;
        edgeBantu = edgeBantu->Next;
        delete tempE;
    }
    nodeHapus->firstEdge = NULL;

    if(G.First == nodeHapus)
    {
        G.First = nodeHapus->Next;
    }
    else
    {
        adrNode nodeBantu = G.First;
        while(nodeBantu->Next != nodeHapus)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeHapus->Next;
    }

    delete nodeHapus;
}

void ResetVisited(Graph &G)
{
    adrNode nodeReset = G.First;
    while (nodeReset != NULL)
    {
        nodeReset->visited = 0;
        nodeReset = nodeReset->Next;
    }
}

void PrintBFS(Graph G, infoGraph StarttInfo)
{
    ResetVisited(G);
    adrNode StartNode = FindNode(G, StartInfo);

    if(StartNode == NULL)
        return;
    
    queue<adrNode> Qyu;

    Qyu.push(StartNode);
    StartNode->visited = 1;

    cout << "BFS Traversal: ";
    while(!Qyu.empty())
    {
        adrNode nodeBantu = Qyu.front();
        Qyu.pop();
        cout << nodeBantu->info<< " - ";

        adrEdge edgeBantu = nodeBantu->firstEdge;
        while(edgeBantu != NULL)
        {
            if(edgeBantu->Node->visited == 0)
            {
                edgeBantu->Node->visited = 1;
                Qyu.push(edgeBantu->Node);
            }
            edgeBantu = edgeBantu->Next;
        }
    }
    cout<< endl;
}

void PrintDFS(Graph G, infoGraph StartInfo)
{
    ResetVisited(G);
    adrNode StartNode = FindNode(G, StartInfo);

    if(StartNode == NULL)
        return;

    stack<adrNode>Stak;

    Stak.push(StartNode);

    cout << "DFS Traversal: ";
    while(!Stak.empty())
    {
        adrNode nodeBantu = Stak.top();
        Stak.pop();

        if(nodeBantu->visited == 0)
        {
            nodeBantu->visited = 1;
            cout << nodeBantu->info << " - ";

            adrEdge edgeBantu = nodeBantu->firstEdge;
            while (edgeBantu != NULL)
            {
                if (edgeBantu->Node->visited == 0)
                {
                    Stak.push(edgeBantu->Node);
                }
                edgeBantu = edgeBantu->Next;
            }
        }
    }
    cout << endl;
}
```

penjelasan singkat guided 2

File implementasi ini berisi logika operasi graf seperti pembuatan, alokasi, penyisipan, pencarian, penghubungan dua arah (ConnectNode), pencetakan adjacency list, pemutusan edge, serta penghapusan node beserta relasinya (DeleteNode). Selain itu, file ini juga menyediakan penelusuran PrintBFS (memakai queue) dan PrintDFS (memakai stack) setelah mereset status visited, meski memiliki typo parameter StarttInfo pada PrintBFS yang perlu diperbaiki agar bisa dikompilasi.

### 3. mian.cpp

```C++
#include "graph.h"
#include <iostream>
using namespace std;

int main()
{
    Graph G;
    CreateGraph(G);

    InsertNode(G, 'A');
    InsertNode(G, 'B');
    InsertNode(G, 'C');
    InsertNode(G, 'D');
    InsertNode(G, 'E');
    InsertNode(G, 'F');

    ConnectNode (G, 'A', 'B');
    ConnectNode (G, 'A', 'D');
    ConnectNode (G, 'B', 'C');
    ConnectNode (G, 'D', 'C');
    ConnectNode (G, 'B', 'E');
    ConnectNode (G, 'C', 'E');
    ConnectNode (G, 'C', 'F');
    ConnectNode (G, 'E', 'F');

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "=== HASIL TRAVERSAL ===" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    cout << endl;

    cout <<"=== HAPUS NODE E ===" << endl;
    DeleteNode(G, 'E');
    if(FindNode(G, 'E') == NULL)
    {
        cout << "Node E berhasil terhapus" << endl;
    }
    else
    {
        cout << "Node E tidak berhasil terhapus" << endl;
    }
    cout << endl;

    cout << "=== REPRESENTASI ADJACENCY LIST ===" <<endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "=== HASIL TRAVERSAL ===" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    return 0;
}
```

penjelasan singkat guided 3

File utama ini menjalankan skenario uji dengan membuat graf berisi node A–F, menghubungkan beberapa pasangan node, lalu menampilkan adjacency list serta hasil BFS dan DFS mulai dari A. Setelah itu, program menghapus node E, memverifikasi penghapusannya, dan mencetak ulang struktur graf beserta hasil traversal-nya.

## Unguided

### 1. Buatlah ADT Graph tidak berarah

```C++

#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
using namespace std;

typedef char infoGraph;

typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode First;
};

void CreateGraph(Graph &G);
adrNode AllocateNode(infoGraph X);
adrEdge AllocateEdge(adrNode N);

void InsertNode(Graph &G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);

void PrintInfoGraph(Graph G);
void PrintDFS(Graph G, adrNode N);
void PrintBFS(Graph G, adrNode N);

adrNode FindNode(Graph G, infoGraph X);
void ResetVisited(Graph G);

#endif

```
File graph.h merupakan file header yang berfungsi untuk mendeklarasikan struktur data dan fungsi-fungsi yang digunakan dalam implementasi Graph. Pada file ini terdapat deklarasi infoGraph dengan tipe data char untuk menyimpan informasi berupa karakter, serta deklarasi pointer adrNode dan adrEdge yang digunakan untuk menghubungkan elemen dalam struktur graph. Struktur ElmNode digunakan untuk menyimpan informasi node, status kunjungan (visited), pointer menuju edge pertama (firstEdge), dan pointer menuju node berikutnya (Next). Sementara itu, struktur ElmEdge digunakan untuk menyimpan alamat node yang terhubung dan alamat edge berikutnya. Struktur Graph memiliki pointer First sebagai penunjuk node pertama. Selain itu, file ini juga mendeklarasikan fungsi seperti CreateGraph, InsertNode, ConnectNode, PrintInfoGraph, PrintDFS, dan PrintBFS yang akan diimplementasikan pada file graph.cpp.

### 2. 

```C++

#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
using namespace std;

typedef char infoGraph;

typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode First;
};

void CreateGraph(Graph &G);
adrNode AllocateNode(infoGraph X);
adrEdge AllocateEdge(adrNode N);

void InsertNode(Graph &G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);

void PrintInfoGraph(Graph G);
void PrintDFS(Graph G, adrNode N);
void PrintBFS(Graph G, adrNode N);

adrNode FindNode(Graph G, infoGraph X);
void ResetVisited(Graph G);

#endif

```
File graph.cpp merupakan file implementasi yang berisi seluruh fungsi dan prosedur untuk mengelola struktur data Graph. Fungsi CreateGraph digunakan untuk membuat graph kosong dengan mengatur pointer pertama menjadi NULL. Fungsi AllocateNode digunakan untuk membuat node baru dan menginisialisasi seluruh atributnya, sedangkan AllocateEdge digunakan untuk membuat hubungan antar-node. Fungsi FindNode berfungsi mencari node berdasarkan informasi yang diberikan. Prosedur InsertNode digunakan untuk menambahkan node baru ke dalam graph, sedangkan ConnectNode digunakan untuk menghubungkan dua node secara dua arah karena graph yang dibuat merupakan graph tidak berarah. Selanjutnya, PrintInfoGraph digunakan untuk menampilkan informasi setiap node beserta node yang terhubung dengannya. Prosedur ResetVisited digunakan untuk mengatur kembali status kunjungan seluruh node sebelum proses penelusuran dilakukan. Pada file ini juga terdapat fungsi DFS dan prosedur PrintDFS untuk melakukan penelusuran menggunakan metode Depth First Search, serta prosedur PrintBFS yang menggunakan Queue untuk melakukan penelusuran menggunakan metode Breadth First Search.

### 3. 

```C++

#include "graph.h"

int main() {
    Graph G;

    // Membuat graph
    CreateGraph(G);

    // Menambahkan node
    InsertNode(G, 'A');
    InsertNode(G, 'B');
    InsertNode(G, 'C');
    InsertNode(G, 'D');
    InsertNode(G, 'E');
    InsertNode(G, 'F');

    // Menghubungkan node
    ConnectNode(FindNode(G, 'A'), FindNode(G, 'B'));
    ConnectNode(FindNode(G, 'A'), FindNode(G, 'C'));
    ConnectNode(FindNode(G, 'B'), FindNode(G, 'D'));
    ConnectNode(FindNode(G, 'B'), FindNode(G, 'E'));
    ConnectNode(FindNode(G, 'C'), FindNode(G, 'F'));
    ConnectNode(FindNode(G, 'E'), FindNode(G, 'F'));

    // Menampilkan graph
    PrintInfoGraph(G);

    // Menampilkan DFS
    PrintDFS(G, FindNode(G, 'A'));

    // Menampilkan BFS
    PrintBFS(G, FindNode(G, 'A'));

    return 0;
}

```
File main.cpp merupakan file utama yang digunakan untuk menjalankan dan menguji seluruh fungsi Graph yang telah dibuat pada file graph.h dan graph.cpp. Program diawali dengan membuat variabel Graph bernama G, kemudian memanggil fungsi CreateGraph untuk menginisialisasi graph kosong. Selanjutnya, program menambahkan enam node, yaitu A, B, C, D, E, dan F menggunakan prosedur InsertNode. Setelah seluruh node berhasil dibuat, program menghubungkan node-node tersebut menggunakan prosedur ConnectNode sesuai dengan hubungan graph yang telah ditentukan. Kemudian, program memanggil PrintInfoGraph untuk menampilkan hubungan antar-node. Setelah itu, program menjalankan PrintDFS untuk menampilkan hasil penelusuran menggunakan metode Depth First Search dan PrintBFS untuk menampilkan hasil penelusuran menggunakan metode Breadth First Search. Dengan demikian, file main.cpp berfungsi sebagai penghubung sekaligus tempat pengujian seluruh operasi Graph yang telah diimplementasikan.

### Output Unguided 1 :

##### Output 1

![Screenshot Output Unguided 1_1](https://github.com/ewaldo996-arch/Ewaldo-Ardiansyah-Widyadhana_STRUKTUR-DATA/blob/main/output%20_ss/outputmodul14.png)

## Kesimpulan

Berdasarkan latihan 14.3, dapat disimpulkan bahwa graph dapat diimplementasikan menggunakan struktur data Multi Linked List dengan bantuan pointer. Program berhasil menerapkan operasi pembuatan graph, penambahan node, serta penghubungan antar-node. Selain itu, program juga dapat melakukan penelusuran menggunakan algoritma DFS dan BFS. Kedua algoritma menghasilkan urutan kunjungan yang berbeda sesuai dengan cara kerja masing-masing metode.

## Referensi

[1] Triase. (2020). Diktat Edisi Revisi : STRUKTUR DATA. Medan: UNIVERSTAS ISLAM NEGERI SUMATERA UTARA MEDAN.
<br>[2] Indahyati, Uce., Rahmawati Yunianita. (2020). "BUKU AJAR ALGORITMA DAN PEMROGRAMAN DALAM BAHASA C++". Sidoarjo: Umsida Press. Diakses pada 10 Maret 2024 melalui https://doi.org/10.21070/2020/978-623-6833-67-4.
<br>...
