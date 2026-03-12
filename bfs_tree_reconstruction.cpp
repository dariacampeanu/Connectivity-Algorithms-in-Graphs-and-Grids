#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;

// Vector ce stocheaza distanta BFS pentru fiecare nod.
int bfs_distance[MAXN];
// Vector folosit pentru a stoca distantele calculate
// prin BFS pentru verificare.
int computed_dist[MAXN];
// Contine nodurile aflate la nivelul i in arbore.
vector<int> nodes_at_level[MAXN];
// Retine muchiile arborelui construit.
vector<pair<int, int>> tree_edges;
// Lista de adiacenta pentru arborele construit,
// folosia la parcurgerea BFS.
vector<int> adjacency_list[MAXN];

int main() {
    ifstream fin("p1.in");
    ofstream fout("p1.out");

    int num_nodes;
    fin >> num_nodes;

    // Citim vectorul de distante si grupam nodurile dupa nivel
    for (int i = 0; i < num_nodes; i++) {
        fin >> bfs_distance[i];
        nodes_at_level[bfs_distance[i]].push_back(i + 1);
    }

    // Cream muchiile astfel incat fiecare nod de nivel d sa aiba
    // un parinte din nivelul d-1
    for (int level = 1; level <= num_nodes; level++) {
        // Cazul in care nu mai sunt noduri la nivelul respectiv
        if (nodes_at_level[level].empty()) break;

        // Rotim prin parintii disponibili
        int parent_idx = 0;
        for (int i = 0; i < nodes_at_level[level].size(); i++) {
            int child_node = nodes_at_level[level][i];
            int parent_node = nodes_at_level[level - 1][parent_idx];

            // Adaugam muchia in lista de raspuns
            tree_edges.emplace_back(parent_node, child_node);

            // Construim lista de adiacenta pentru BFS
            adjacency_list[parent_node].push_back(child_node);
            adjacency_list[child_node].push_back(parent_node);

            // Trecem la urmatorul parinte
            parent_idx = (parent_idx + 1) % nodes_at_level[level - 1].size();
        }
    }

    // Coada pentru BFS, pornind de la radacina (nodul 1)
    queue<int> bfs_queue;
    // Initializam vectorul de vizitare si coada pentru BFS
    vector<bool> is_visited(num_nodes + 1, false);

    bfs_queue.push(1);
    is_visited[1] = true;
    computed_dist[1] = 0;

    // BFS pentru a calcula distantele de la radacina la toate celelalte noduri
    while (!bfs_queue.empty()) {
        // Extragem nodul curent din coada BFS
        int current_node = bfs_queue.front(); bfs_queue.pop();
        // Parcurgem toti vecinii nodului curent si actualizam distantele
        for (int i = 0; i < adjacency_list[current_node].size(); i++) {
            int neighbor = adjacency_list[current_node][i];
            // Daca vecinul nu a fost vizitat, il marcam ca vizitat,
            // ii calculam distanta fata de radacina si il adaugam in coada BFS
            if (!is_visited[neighbor]) {
                is_visited[neighbor] = true;
                computed_dist[neighbor] = computed_dist[current_node] + 1;
                bfs_queue.push(neighbor);
            }
        }
    }

    // Verificam daca distantele calculate prin BFS coincid
    // cu cele citite initial. Daca exista vreo discrepanta
    // sau un nod nu a fost vizitat, afisam -1 si iesim.
    for (int i = 1; i <= num_nodes; i++) {
        if (!is_visited[i] || computed_dist[i] != bfs_distance[i - 1]) {
            fout << -1 << '\n';
            return 0;
        }
    }

    fout << tree_edges.size() << '\n';
    for (size_t i = 0; i < tree_edges.size(); i++)
        fout << tree_edges[i].first << ' ' << tree_edges[i].second << '\n';

    return 0;
}
