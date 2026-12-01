#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    cout << "Hello World" << endl;

    address root = Nil;

    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);

    cout << "InOrder : ";
    InOrder(root);

    cout << "\nKedalaman : "
         << hitungKedalaman(root, 0) << endl;

    cout << "Jumlah Node : "
         << hitungNode(root) << endl;

    cout << "Total : "
         << hitungTotal(root) << endl;

    return 0;
}
