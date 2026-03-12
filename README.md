## Problema 1

### Descriere

Se da un vector de distante **v[1..N]** care corespunde distantei fiecarui nod fata de nodul 1 intr-un arbore, conform unei parcurgeri BFS. Trebuie construit un graf neorientat cu **N** noduri, astfel incat parcurgerea BFS din nodul 1 sa returneze exact vectorul dat.

### Solutie

Pentru a construi arborele grupam nodurile dupa valoarea **v[i]**, adica dupa nivelul in care se afla in arbore. Pentru fiecare nivel **d > 0**, conectam fiecare nod la un nod disponibil din nivelul **d-1**. Folosim alocare rotativa pentru a distribui uniform parintii. Stocam muchiile formate si construim o lista de adiacenta. La final, verificam corectitudinea arborelui cu un BFS nou pornit din nodul 1. Daca vectorul rezultat nu coincide cu cel dat, raspunsul este **-1**.

Daca verificarea reuseste, programul va afisa numarul de muchii si lista muchiilor construite.

### Complexitate

- **Timp:** **O(N)** – fiecare nod este procesat o singura data
- **Spatiu:** **O(N)** – pentru stocarea nivelelor, adiacentei si verificare BFS

---

## Problema 2

### Descriere

Se da o matrice **N x M** de valori intregi si o constanta **K**. Se cere sa se determine cea mai mare zona conexa de celule adiacente (orizontal sau vertical), astfel incat diferenta dintre valoarea maxima si cea minima din acea zona sa nu depaseasca **K**.

### Solutie

Pentru fiecare celula a matricei, tratam acea pozitie ca punct de plecare si initiem o parcurgere de tip **BFS**. Exploram vecinii in cele patru directii si, pe masura ce extindem zona, actualizam valorile minime si maxime curente.

Un vecin este inclus in componenta doar daca, odata adaugat, noua diferenta **max - min** nu depaseste **K**. Daca respecta aceasta regula, il marcam ca vizitat si continuam extinderea.

Dupa fiecare explorare completa, comparam dimensiunea componentei cu un maxim global si pastram cea mai mare valoare gasita.

### Complexitate

- **Timp:** **O(N * N * M * M)** in cel mai rau caz (pentru fiecare celula se poate explora intreaga matrice)
- **Spatiu:** **O(N * M)** – pentru matricea de vizitare si coada BFS
