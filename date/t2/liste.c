#include <stdio.h>
#include <stdlib.h>

typedef struct Nod
{
    int data;
    struct Nod *prev;
    struct Nod *next;
} Nod;

Nod *creeazaNod(int val) // aloca un nod nou cu valoarea val
{
    Nod *n = malloc(sizeof(Nod));
    n->data = val;
    n->prev = NULL;
    n->next = NULL;
    return n;
}

void inserare(Nod **head, Nod *sentinel, int val) // adauga la sfarsit, inaintea santinelei
{
    Nod *nou = creeazaNod(val);
    nou->next = sentinel;

    if (*head == sentinel)
    {
        *head = nou;
        sentinel->prev = nou;
    }
    else
    {
        Nod *ultim = sentinel->prev;
        ultim->next = nou;
        nou->prev = ultim;
        sentinel->prev = nou;
    }
}

void stergere(Nod **head, Nod *sentinel, int val) // sterge primul nod cu valoarea val
{
    Nod *c = *head;
    while (c != sentinel && c->data != val)
        c = c->next;

    if (c == sentinel)
        return;

    if (c->prev) c->prev->next = c->next;
    else         *head = c->next;

    if (c->next == sentinel) sentinel->prev = c->prev;
    else                     c->next->prev = c->prev;

    free(c);
}

void afisare(Nod *head, Nod *sentinel) // printeaza lista de la head spre santinela
{
    Nod *c = head;
    printf("HEAD <-> ");
    while (c != sentinel)
    {
        printf("[%d] <-> ", c->data);
        c = c->next;
    }
    printf("[S]\n");
}

int main(void)
{
    Nod *sentinel = creeazaNod(0); // santinela marcheaza sfarsitul listei
    Nod *head = sentinel;          // lista goala: head == sentinel

    inserare(&head, sentinel, 10);
    inserare(&head, sentinel, 20);
    inserare(&head, sentinel, 30);
    afisare(head, sentinel);

    stergere(&head, sentinel, 20);
    afisare(head, sentinel);

    return 0;
}