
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
