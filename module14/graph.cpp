
#include "graph.h"
#include <queue>

// Membuat graph kosong
void CreateGraph(Graph &G) {
    G.First = NULL;
}

// Membuat node baru
adrNode AllocateNode(infoGraph X) {
    adrNode P = new ElmNode;

    P->info = X;
    P->visited = 0;
    P->firstEdge = NULL;
    P->Next = NULL;

    return P;
}

// Membuat edge baru
adrEdge AllocateEdge(adrNode N) {
    adrEdge P = new ElmEdge;

    P->Node = N;
    P->Next = NULL;

    return P;
}

// Mencari node
adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.First;

    while (P != NULL) {
        if (P->info == X) {
            return P;
        }
        P = P->Next;
    }

    return NULL;
}

// Menambahkan node ke graph
void InsertNode(Graph &G, infoGraph X) {
    if (FindNode(G, X) != NULL) {
        return;
    }

    adrNode P = AllocateNode(X);

    if (G.First == NULL) {
        G.First = P;
    } else {
        adrNode Q = G.First;

        while (Q->Next != NULL) {
            Q = Q->Next;
        }

        Q->Next = P;
    }
}

// Menghubungkan dua node (graph tidak berarah)
void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 == NULL || N2 == NULL || N1 == N2) {
        return;
    }

    // Cek apakah edge sudah ada
    adrEdge P = N1->firstEdge;

    while (P != NULL) {
        if (P->Node == N2) {
            return;
        }
        P = P->Next;
    }

    // Hubungkan N1 ke N2
    adrEdge E1 = AllocateEdge(N2);

    if (N1->firstEdge == NULL) {
        N1->firstEdge = E1;
    } else {
        P = N1->firstEdge;

        while (P->Next != NULL) {
            P = P->Next;
        }

        P->Next = E1;
    }

    // Hubungkan N2 ke N1
    adrEdge E2 = AllocateEdge(N1);

    if (N2->firstEdge == NULL) {
        N2->firstEdge = E2;
    } else {
        P = N2->firstEdge;

        while (P->Next != NULL) {
            P = P->Next;
        }

        P->Next = E2;
    }
}

// Menampilkan informasi graph
void PrintInfoGraph(Graph G) {
    adrNode P = G.First;

    cout << "\nInformasi Graph:\n";

    while (P != NULL) {
        cout << P->info << " : ";

        adrEdge E = P->firstEdge;

        while (E != NULL) {
            cout << E->Node->info << " ";
            E = E->Next;
        }

        cout << endl;
        P = P->Next;
    }
}

// Mengatur ulang status visited
void ResetVisited(Graph G) {
    adrNode P = G.First;

    while (P != NULL) {
        P->visited = 0;
        P = P->Next;
    }
}

// Penelusuran Depth First Search
void DFS(adrNode N) {
    if (N == NULL || N->visited == 1) {
        return;
    }

    N->visited = 1;
    cout << N->info << " ";

    adrEdge E = N->firstEdge;

    while (E != NULL) {
        if (E->Node->visited == 0) {
            DFS(E->Node);
        }

        E = E->Next;
    }
}

// Menampilkan hasil DFS
void PrintDFS(Graph G, adrNode N) {
    ResetVisited(G);

    cout << "\nHasil Penelusuran DFS: ";
    DFS(N);

    cout << endl;
}

// Menampilkan hasil BFS
void PrintBFS(Graph G, adrNode N) {
    ResetVisited(G);

    if (N == NULL) {
        return;
    }

    queue<adrNode> Q;

    Q.push(N);
    N->visited = 1;

    cout << "\nHasil Penelusuran BFS: ";

    while (!Q.empty()) {
        adrNode P = Q.front();
        Q.pop();

        cout << P->info << " ";

        adrEdge E = P->firstEdge;

        while (E != NULL) {
            adrNode QNode = E->Node;

            if (QNode->visited == 0) {
                QNode->visited = 1;
                Q.push(QNode);
            }

            E = E->Next;
        }
    }

    cout << endl;
}
