#include <stdio.h>
#include <stdlib.h>
#include "structuri.h"

int main(int argc, char *argv[])
{
    if (argc < 4)
        return 1;

    FILE *fCerinte = fopen(argv[1], "r");
    FILE *fDate    = fopen(argv[2], "r");
    FILE *fIesire  = fopen(argv[3], "w");

    int taskuri[5];
    for (int i = 0; i < 4; i++) // citim taskurile active din fisierul de cerinte
    {
        int citit = fscanf(fCerinte, "%d", &taskuri[i]);
        if (citit != 1)
            taskuri[i] = 0;
    }

    if (taskuri[0] == 1 || taskuri[1] == 1 || taskuri[2] == 1) // daca e activ macar un task care necesita citirea echipelor din fisier, le citim o singura data si le salvam in lista
    {
        int nrEchipe; // numarul de echipe citit din fisier
        Nod *head = citesteEchipe(fDate, &nrEchipe);

        int target = determinaTarget(nrEchipe);
        while (nrEchipe > target) // eliminam echipe pana raman doar cele care sunt puteri ale lui 2
        {
            eliminaEchipaSlaba(&head); 
            nrEchipe--;
        }

        if (taskuri[0] == 1) // daca e activ task 1, afisam echipele ramase
            afiseazaLista(head, fIesire);

        NodStiva *top8Stiva = NULL; // lista top 8 echipe salvata pentru task 3

        if (taskuri[1] == 1 || taskuri[2] == 1)
        {
            if (taskuri[0] != 1)
                afiseazaLista(head, fIesire);
            fprintf(fIesire, "\n");

            // formam coada de meciuri din lista
            NodCoada *coadaHead = NULL, *coadaTail = NULL; 
            Nod *curent = head;
            while (curent != NULL && curent->next != NULL)
            {
                adaugaInCoada(&coadaHead, &coadaTail, curent->echipa, curent->next->echipa);
                curent = curent->next->next;
            }

            int runda = 1;
            int echipeRamase = target; // numarul de echipe ramase dupa fiecare runda

            while (coadaHead != NULL)
            {
                fprintf(fIesire, "--- ROUND NO:%d\n", runda);
                afiseazaCoada(coadaHead, fIesire);
                fprintf(fIesire, "\n");

                NodStiva *stiva = NULL;
                while (coadaHead != NULL) // simulam meciurile din runda curenta
                {
                    NodCoada *meci = scoateDinCoada(&coadaHead, &coadaTail);
                    Echipa castigator;

                    if (meci->e1.punctajEchipa > meci->e2.punctajEchipa) // la egalitate castiga echipa adaugata a doua in meci
                        castigator = meci->e1;
                    else
                        castigator = meci->e2;

                    for (int i = 0; i < castigator.nrJucatori; i++) // actualizam punctele jucatorilor castigatori cu +1
                        castigator.jucatori[i].puncte++;
                    castigator.punctajEchipa = calculeazaMedia(castigator);

                    adaugaInStiva(&stiva, castigator);
                    free(meci);
                }

                fprintf(fIesire, "WINNERS OF ROUND NO:%d\n", runda);
                afiseazaStiva(stiva, fIesire);

                echipeRamase /= 2;
                if (echipeRamase > 1) // adaugam linie goala doar daca mai urmeaza runde
                    fprintf(fIesire, "\n");

                if (echipeRamase == 8) // salvam top 8 dupa runda care reduce la 8 echipe
                {
                    NodStiva *temp = stiva;
                    while (temp != NULL)
                    {
                        adaugaInStiva(&top8Stiva, temp->echipa);
                        temp = temp->next;
                    }
                }

                // formam noua coada direct din stiva
                while (stiva != NULL)
                {
                    Echipa e1 = scoateDinStiva(&stiva);
                    if (stiva != NULL)
                    {
                        Echipa e2 = scoateDinStiva(&stiva);
                        adaugaInCoada(&coadaHead, &coadaTail, e1, e2);
                    }
                }

                runda++;
            }

            if (taskuri[2] == 1) // construim arborele si afisam top 8
            {
                NodArbore *radacina = NULL;
                NodStiva *temp = top8Stiva;
                while (temp != NULL)
                {
                    radacina = insereazaInArbore(radacina, temp->echipa);
                    temp = temp->next;
                }

                fprintf(fIesire, "\nTOP 8 TEAMS:\n");
                parcurgeDescrescator(radacina, fIesire);
            }
        }
    }

    fclose(fCerinte);
    fclose(fDate);
    fclose(fIesire);
    return 0;
}

// task 1: citirea echipelor din fisier, eliminarea echipelor pana raman doar cele care sunt puteri ale lui 2, afisarea echipelor ramase

// task 2: simularea meciurilor, afisarea castigatorilor fiecarei runde

// task 3: salvarea top 8 echipe, construirea arborelui binar de cautare cu acestea, afisarea top 8 in ordine descrescatoare a punctajului