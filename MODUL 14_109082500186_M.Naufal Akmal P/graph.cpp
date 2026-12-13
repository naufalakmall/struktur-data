#include "graph.h"

int main() {
    Graph G;
    CreateGraph(G);

    // 1. Insert semua node (A - H)
    char nodes[] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H'};
    for (char c : nodes) {
        InsertNode(G, c);
    }

    // Ambil alamat masing-masing node
    adrNode A = FindNode(G, 'A');
    adrNode B = FindNode(G, 'B');
    adrNode C = FindNode(G, 'C');
    adrNode D = FindNode(G, 'D');
    adrNode E = FindNode(G, 'E');
    adrNode F = FindNode(G, 'F');
    adrNode G_node = FindNode(G, 'G');
    adrNode H = FindNode(G, 'H');

    // 2. Hubungkan node sesuai Gambar 14-14
    ConnectNode(A, B);
    ConnectNode(A, C);
    ConnectNode(B, D);
    ConnectNode(B, E);
    ConnectNode(C, F);
    ConnectNode(C, G_node);
    ConnectNode(D, H);
    ConnectNode(E, H);
    ConnectNode(F, H);
    ConnectNode(G_node, H);

    // 3. Tampilkan struktur Adjacency List Graph
    cout << "=== Info Graph ===" << endl;
    PrintInfoGraph(G);

    // 4. Tampilkan hasil penelusuran DFS & BFS dari node A
    cout << "\n=== Penelusuran DFS (mulai dari A) ===" << endl;
    PrintDFS(G, A);

    cout << "\n=== Penelusuran BFS (mulai dari A) ===" << endl;
    PrintBFS(G, A);

    return 0;
}