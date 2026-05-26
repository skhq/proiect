#ifndef STRUCTURI_H
#define STRUCTURI_H

typedef struct Jucator
{
    char *prenume;
    char *numeFamilie;
    int puncte;
} Jucator;

typedef struct Echipa
{
    char *nume;
    int nrJucatori;
    Jucator *jucatori;
    double punctajEchipa;
} Echipa;

typedef struct Nod
{
    Echipa echipa;
    struct Nod *next;
} Nod;

typedef struct NodCoada
{
    Echipa e1;
    Echipa e2;
    struct NodCoada *next;
} NodCoada;

typedef struct NodStiva
{
    Echipa echipa;
    struct NodStiva *next;
} NodStiva;

typedef struct NodArbore
{
    Echipa echipa;
    struct NodArbore *stanga;
    struct NodArbore *dreapta;
} NodArbore;

double calculeazaMedia(Echipa e);
void adaugaLaInceput(Nod **head, Echipa e);
void elibereazaEchipa(Echipa *e);
void eliminaEchipaSlaba(Nod **head);
int determinaTarget(int n);
Nod *citesteEchipe(FILE *fDate, int *nrEchipe);
void afiseazaLista(Nod *head, FILE *fIesire);
void adaugaInCoada(NodCoada **head, NodCoada **tail, Echipa e1, Echipa e2);
NodCoada *scoateDinCoada(NodCoada **head, NodCoada **tail);
void adaugaInStiva(NodStiva **top, Echipa e);
Echipa scoateDinStiva(NodStiva **top);
void afiseazaCoada(NodCoada *head, FILE *f);
void afiseazaStiva(NodStiva *top, FILE *f);
NodArbore *insereazaInArbore(NodArbore *radacina, Echipa e);
void parcurgeDescrescator(NodArbore *radacina, FILE *f);

#endif