#include <stdio.h>
#include <stdlib.h>
#include "structuri.h"

int main(int argc, char *argv[])
{
    if (argc < 4)
        return 1;

    FILE *fCerinte = fopen(argv[1], "r");
    FILE *fDate = fopen(argv[2], "r");
    FILE *fIesire = fopen(argv[3], "w");

    int taskuri[5];
    for (int i = 0; i < 4; i++) // citim taskurile din fisier
    {
        int citit = fscanf(fCerinte, "%d", &taskuri[i]);
        if (citit != 1)
            taskuri[i] = 0;
    }

    if (taskuri[0] == 1 || taskuri[1] == 1)
    {
        int nrEchipe; // numarul de echipe citit din fisier
        Nod *head = citesteEchipe(fDate, &nrEchipe);

        int target = determinaTarget(nrEchipe);
        while (nrEchipe > target) // eliminam echipe pana raman doar cele care sunt puteri ale lui 2
        {
            eliminaEchipaSlaba(&head);
            nrEchipe--;
        }

        if (taskuri[0] == 1)
            afiseazaLista(head, fIesire);

        if (taskuri[1] == 1)
        {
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
            NodStiva *top8Stiva = NULL;
            int echipeRamase = target;

            while (coadaHead != NULL)
            {
                fprintf(fIesire, "--- ROUND NO:%d\n", runda);
                afiseazaCoada(coadaHead, fIesire);
                fprintf(fIesire, "\n");

                // simulam meciurile din runda curenta
                NodStiva *stiva = NULL;
                while (coadaHead != NULL)
                {
                    NodCoada *meci = scoateDinCoada(&coadaHead, &coadaTail);
                    Echipa castigator;

                    // la egalitate castiga prima echipa
                    if (meci->e1.punctajEchipa >= meci->e2.punctajEchipa)
                        castigator = meci->e1;
                    else
                        castigator = meci->e2;

                    // actualizam punctele jucatorilor castigatori cu +1
                    for (int i = 0; i < castigator.nrJucatori; i++)
                        castigator.jucatori[i].puncte++;
                    castigator.punctajEchipa = calculeazaMedia(castigator);

                    adaugaInStiva(&stiva, castigator);
                    free(meci);
                }

                fprintf(fIesire, "WINNERS OF ROUND NO:%d\n", runda);
                afiseazaStiva(stiva, fIesire);
                fprintf(fIesire, "\n");

                // salvam top 8 dupa runda care reduce la 8 echipe
                echipeRamase /= 2;
                if (echipeRamase == 8)
                {
                    NodStiva *temp = stiva;
                    while (temp != NULL)
                    {
                        adaugaInStiva(&top8Stiva, temp->echipa);
                        temp = temp->next;
                    }
                }

                // scoatem din stiva si bagam in noua coada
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
        }
    }

    fclose(fCerinte);
    fclose(fDate);
    fclose(fIesire);
    return 0;
}