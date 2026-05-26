#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "structuri.h"

double calculeazaMedia(Echipa e)
{
    double suma = 0;
    for (int i = 0; i < e.nrJucatori; i++)
        suma += e.jucatori[i].puncte;
    return suma / e.nrJucatori;
}

void adaugaLaInceput(Nod **head, Echipa e)
{
    Nod *nou = malloc(sizeof(Nod));
    nou->echipa = e;
    nou->next = *head;
    *head = nou;
}

void elibereazaEchipa(Echipa *e)
{
    for (int i = 0; i < e->nrJucatori; i++)
    {
        free(e->jucatori[i].prenume);
        free(e->jucatori[i].numeFamilie);
    }
    free(e->jucatori);
    free(e->nume);
}

void eliminaEchipaSlaba(Nod **head) // elimina echipa cu cel mai mic punctaj
{
    if (*head == NULL)
        return;
    Nod *prevMin = NULL;
    Nod *nodMin = *head;
    Nod *prev = *head;
    Nod *curent = (*head)->next;
    while (curent != NULL)
    {
        if (curent->echipa.punctajEchipa < nodMin->echipa.punctajEchipa)
        {
            prevMin = prev;
            nodMin = curent;
        }
        prev = curent;
        curent = curent->next;
    }
    if (prevMin == NULL)
        *head = nodMin->next;
    else
        prevMin->next = nodMin->next;
    elibereazaEchipa(&nodMin->echipa);
    free(nodMin);
}

int determinaTarget(int n) // aflam cea mai mare putere a lui 2 care ne convine
{
    int p = 1;
    while (p * 2 <= n)
        p *= 2;
    return p;
}

Nod *citesteEchipe(FILE *fDate, int *nrEchipe) // citim echipele din fisier si le adaugam in lista
{
    fscanf(fDate, "%d", nrEchipe);
    Nod *head = NULL;
    for (int i = 0; i < *nrEchipe; i++)
    {
        Echipa e;
        char buffer[100];
        fscanf(fDate, "%d ", &e.nrJucatori);
        fgets(buffer, 100, fDate);
        buffer[strcspn(buffer, "\r\n")] = 0;
        int len = strlen(buffer);
        while (len > 0 && buffer[len - 1] == ' ')
            buffer[--len] = 0;
        e.nume = strdup(buffer);
        e.jucatori = malloc(e.nrJucatori * sizeof(Jucator));
        for (int j = 0; j < e.nrJucatori; j++) // citim jucatorii si punctele lor
        {
            char p[50], n[50];
            fscanf(fDate, "%s %s %d", p, n, &e.jucatori[j].puncte);
            e.jucatori[j].prenume = strdup(p);
            e.jucatori[j].numeFamilie = strdup(n);
        }
        e.punctajEchipa = calculeazaMedia(e);
        adaugaLaInceput(&head, e);
    }
    return head;
}

void afiseazaLista(Nod *head, FILE *fIesire) // afisarea echipelor ramase
{
    while (head != NULL)
    {
        fprintf(fIesire, "%s\n", head->echipa.nume);
        head = head->next;
    }
}

void adaugaInCoada(NodCoada **head, NodCoada **tail, Echipa e1, Echipa e2)
{
    NodCoada *nou = malloc(sizeof(NodCoada));
    nou->e1 = e1;
    nou->e2 = e2;
    nou->next = NULL;
    if (*tail == NULL)
    {
        *head = *tail = nou;
        return;
    }
    (*tail)->next = nou;
    *tail = nou;
}

NodCoada *scoateDinCoada(NodCoada **head, NodCoada **tail)
{
    if (*head == NULL)
        return NULL;
    NodCoada *temp = *head;
    *head = (*head)->next;
    if (*head == NULL)
        *tail = NULL;
    temp->next = NULL;
    return temp;
}

void adaugaInStiva(NodStiva **top, Echipa e)
{
    NodStiva *nou = malloc(sizeof(NodStiva));
    nou->echipa = e;
    nou->next = *top;
    *top = nou;
}

Echipa scoateDinStiva(NodStiva **top)
{
    NodStiva *temp = *top;
    Echipa e = temp->echipa;
    *top = (*top)->next;
    free(temp);
    return e;
}

void afiseazaCoada(NodCoada *head, FILE *f)
{
    while (head != NULL)
    {
        fprintf(f, "%-33s-  %31s\n", head->e1.nume, head->e2.nume);
        head = head->next;
    }
}

void afiseazaStiva(NodStiva *top, FILE *f)
{
    NodStiva *curent = top;
    while (curent != NULL)
    {
        fprintf(f, "%-34s-  %.2f\n", curent->echipa.nume, curent->echipa.punctajEchipa);
        curent = curent->next;
    }
}

NodArbore *insereazaInArbore(NodArbore *radacina, Echipa e)
{
    if (radacina == NULL)
    {
        NodArbore *nou = malloc(sizeof(NodArbore));
        nou->echipa = e;
        nou->stanga = NULL;
        nou->dreapta = NULL;
        return nou;
    }
    // daca punctajul e mai mare mergem la dreapta
    if (e.punctajEchipa > radacina->echipa.punctajEchipa)
        radacina->dreapta = insereazaInArbore(radacina->dreapta, e);
    // daca punctajul e mai mic mergem la stanga
    else if (e.punctajEchipa < radacina->echipa.punctajEchipa)
        radacina->stanga = insereazaInArbore(radacina->stanga, e);
    // la egalitate de punctaj comparam numele descrescator
    else if (strcmp(e.nume, radacina->echipa.nume) > 0)
        radacina->dreapta = insereazaInArbore(radacina->dreapta, e);
    else
        radacina->stanga = insereazaInArbore(radacina->stanga, e);
    return radacina;
}

void parcurgeDescrescator(NodArbore *radacina, FILE *f)
{
    if (radacina == NULL)
        return;
    // parcurgem dreapta primul pentru ordine descrescatoare
    parcurgeDescrescator(radacina->dreapta, f);
    fprintf(f, "%-34s-  %.2f\n", radacina->echipa.nume, radacina->echipa.punctajEchipa);
    parcurgeDescrescator(radacina->stanga, f);
}