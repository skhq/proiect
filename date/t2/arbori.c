#include <stdio.h>
#include <stdlib.h>

typedef struct Nod
{
    int data;
    struct Nod *stanga;
    struct Nod *dreapta;
} Nod;

Nod *creeazaNod(int val) // aloca un nod nou
{
    Nod *n = malloc(sizeof(Nod));
    n->data = val;
    n->stanga = NULL;
    n->dreapta = NULL;
    return n;
}

int cauta(Nod *radacina, int val) // returneaza 1 daca val exista in arbore, 0 altfel
{
    if (radacina == NULL)
        return 0;
    if (radacina->data == val)
        return 1;
    return cauta(radacina->stanga, val) || cauta(radacina->dreapta, val);
}

int numara(Nod *radacina, int val) // numara de cate ori apare val in arbore
{
    if (radacina == NULL)
        return 0;
    int cnt = (radacina->data == val) ? 1 : 0;
    return cnt + numara(radacina->stanga, val) + numara(radacina->dreapta, val);
}

int main(void)
{
    Nod *radacina = creeazaNod(5);
    radacina->stanga          = creeazaNod(3);
    radacina->dreapta         = creeazaNod(5);
    radacina->stanga->stanga  = creeazaNod(2);
    radacina->stanga->dreapta = creeazaNod(5);

    int val = 5;

    if (cauta(radacina, val))
        printf("Valoarea %d a fost gasita in arbore.\n", val);
    else
        printf("Valoarea %d NU a fost gasita in arbore.\n", val);

    printf("Valoarea %d apare de %d ori.\n", val, numara(radacina, val));

    return 0;
}