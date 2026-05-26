Programul primește 3 fișiere: cerința (ce task să ruleze), datele (echipele) și fișierul de ieșire.
Task 1 — Se citesc echipele și se calculează punctajul fiecăreia (media punctelor jucătorilor). Dacă numărul de echipe nu e putere a lui 2, se elimină pe rând echipele cu punctaj mai mic până rămâne un număr valid. Echipele rămase se afișează.
Task 2 — Echipele intră în turneu. La fiecare rundă se formează o coadă de meciuri, câștigătorii merg într-o stivă, iar stiva devine coada pentru runda următoare. Câștigătorul unui meci primește +1 punct per jucător. Se afișează meciurile și câștigătorii fiecărei runde.
Task 3 — Top 8 echipe sunt introduse într-un arbore binar de căutare ordonat după punctaj, și afișate în ordine descrescătoare.
Structura proiectului

structuri.h — declarațiile structurilor și funcțiilor
liste.c — implementarea tuturor funcțiilor
main.c — orchestrează totul, apelează funcțiile în ordinea corectă