#include <bits/stdc++.h>
using namespace std;

#define MAXN 100

// N: Numarul de linii ale matricei
// M: Numarul de coloane ale matricei
// K: Diferenta maxima permisa intre valorile minime si maxime dintr-o zona
int N, M, K;

// Matricea de valori citita din fisier
int matrix[MAXN][MAXN];

// Matrice pentru a marca celulele vizitate in BFS
int visited[MAXN][MAXN];

// Cozi pentru coordonatele x si y folosite in BFS
int queue_x[MAXN * MAXN];
int queue_y[MAXN * MAXN];

/**
 * Realizam o parcurgere BFS pornind de la celula (start_x, start_y)
 * si determinam aria maxima a unei zone conexe in care diferenta dintre
 * valorile minime si maxime ale celulelor nu depaseste K.
*/
int bfs(int start_x, int start_y) {
    // Indexul de inceput al cozii BFS
    int front = 0;
    // Indexul de sfarsit al cozii BFS
    int back = 0;
    // Valoarea minima curenta din BFS.
    int min_val = matrix[start_x][start_y];
    // Valoarea maxima curenta din BFS.
    int max_val = matrix[start_x][start_y];
    // Numarul de celule din zona conectata
    int size = 0;

    // Marcam celula de start ca vizitata
    visited[start_x][start_y] = 1;
    // Adaugam coordonata x a celulei de start in coada
    queue_x[back] = start_x;
    // Adaugam coordonata y a celulei de start in coada si incrementam back
    queue_y[back++] = start_y;

    // Cat timp coada nu este goala
    while (front < back) {
        // Extragem coordonatele celulei curente din coada
        int x = queue_x[front];
        // Extragem coordonata y si incrementsm front-ul cozii
        int y = queue_y[front++];
        // Incrementam numarul de celule din zona curenta
        size++;

        // Pentru fiecare vecin, calculam valorile minime si maxime
        // posibile daca acesta ar fi inclus.

        // Vecin sus
        if (x > 0 && visited[x - 1][y] == 0) {
            int val = matrix[x - 1][y];
            int new_min = min_val;
            int new_max = max_val;
            // Valorile minime si maxime se actualizeaza global
            // pentru intreaga zona pe masura ce BFS-ul avanseaza.
            if (val < new_min)
                new_min = val;
            if (val > new_max)
                new_max = val;

            // Daca diferenta dintre noul maxim si noul minim nu depaseste K,
            // vecinul este adaugat in coada.
            if (new_max - new_min <= K) {
                visited[x - 1][y] = 1;
                queue_x[back] = x - 1;
                queue_y[back++] = y;
                min_val = new_min;
                max_val = new_max;
            }
        }

        // Vecin jos
        if (x < N - 1 && visited[x + 1][y] == 0) {
            int val = matrix[x + 1][y];
            int new_min = min_val;
            int new_max = max_val;
            if (val < new_min)
                new_min = val;
            if (val > new_max)
                new_max = val;

            if (new_max - new_min <= K) {
                visited[x + 1][y] = 1;
                queue_x[back] = x + 1;
                queue_y[back++] = y;
                min_val = new_min;
                max_val = new_max;
            }
        }

        // Vecin stanga
        if (y > 0 && visited[x][y - 1] == 0) {
            int val = matrix[x][y - 1];
            int new_min = min_val;
            int new_max = max_val;
            if (val < new_min)
                new_min = val;
            if (val > new_max)
                new_max = val;

            if (new_max - new_min <= K) {
                visited[x][y - 1] = 1;
                queue_x[back] = x;
                queue_y[back++] = y - 1;
                min_val = new_min;
                max_val = new_max;
            }
        }

        // Vecin dreapta
        if (y < M - 1 && visited[x][y + 1] == 0) {
            int val = matrix[x][y + 1];
            int new_min = min_val;
            int new_max = max_val;
            if (val < new_min)
                new_min = val;
            if (val > new_max)
                new_max = val;

            if (new_max - new_min <= K) {
                visited[x][y + 1] = 1;
                queue_x[back] = x;
                queue_y[back++] = y + 1;
                min_val = new_min;
                max_val = new_max;
            }
        }
    }

    return size;
}

int main() {
    ifstream fin("p2.in");
    ofstream fout("p2.out");

    fin >> N >> M >> K;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            fin >> matrix[i][j];
        }
    }

    int max_area = 0;


    // Parcurgem fiecare celula a matricei ca punct de pornire pentru BFS.
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            // Resetam matricea visited pentru a marca
            // toate celulele ca nevizitate.
            for (int x = 0; x < N; x++) {
                for (int y = 0; y < M; y++) {
                    visited[x][y] = 0;
                }
            }

            // Calculam aria maxima a unei regiuni conexe
            // pornind din i, j folosind BFS.
            int area = bfs(i, j);
            // Actualizam max_area daca aria gasita
            // este mai mare decat valoarea curenta.
            if (area > max_area)
                max_area = area;
        }
    }

    fout << max_area << '\n';
    return 0;
}
