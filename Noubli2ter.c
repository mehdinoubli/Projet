/******* monôme Noubli Mehdi   mehdi.noubli@universite-paris-saclay.fr   ******/


#include <stdio.h>
#include <stdlib.h>

/************  Booléen  ************/
typedef enum {false, true} bool;

/************  Type Cellule et File  ************/
typedef struct Cell {
    int data;
    struct Cell *next;
    struct Cell **ptrLast;   /* pointeur vers la variable qui contient le dernier bloc */
} Cell;

typedef Cell *Queue;   /* la file = pointeur vers le dernier maillon */

/************  File vide ?  ************/
bool estVide(Queue F) {
    return (F == NULL);
}

/************  Création d’un maillon  ************/
Cell *creerCellule(int x, Queue *adresseDernier)
{
    Cell *c = malloc(sizeof(Cell));
    c->data = x;
    c->next = NULL;
    c->ptrLast = adresseDernier;
    return c;
}

/************  ENFILER : entrée dans la file  ************/
void enfiler(int x, Queue *pLast)
{
    if (*pLast == NULL) {
        /* cas file vide : 1 seul bloc circulaire */
        Cell *c = creerCellule(x, pLast);
        c->next = c;
        *pLast = c;
        return;
    }

    /* file non vide */
    Cell *last = *pLast;
    Cell *first = last->next;

    Cell *c = creerCellule(x, pLast);
    c->next = first;
    last->next = c;
    *pLast = c;
}

/************  DEFILER : sortie de la file  ************/
bool defiler(int *r, Queue *pLast)
{
    if (*pLast == NULL) return false;  /* file vide */

    Cell *last = *pLast;
    Cell *first = last->next;

    *r = first->data;

    if (first == last) {
        /* un seul élément */
        *(first->ptrLast) = NULL;
        free(first);
        return true;
    }

    /* plusieurs éléments */
    last->next = first->next;
    free(first);

    return true;
}

/************  Affichage  ************/
void afficherFile(Queue F)
{
    if (F == NULL) {
        printf("[]\n");
        return;
    }

    Cell *last = F;
    Cell *p = last->next; /* premier */

    printf("[");
    while (1) {
        printf("%d", p->data);
        if (p == last) break;
        printf(", ");
        p = p->next;
    }
    printf("]\n");
}

/************  Vider la file ************/
void vider(Queue *pLast)
{
    if (*pLast == NULL) return;

    Cell *last = *pLast;
    Cell *p = last->next;

    while (p != last) {
        Cell *q = p->next;
        free(p);
        p = q;
    }
    free(last);
    *pLast = NULL;
}

/************  MAIN DE TEST – DIFFÉRENT  ************/
int main()
{
    Queue F = NULL;

    /* ENFILER */
    enfiler(10, &F);
    enfiler(20, &F);
    enfiler(30, &F);
    enfiler(40, &F);

    printf("File initiale : ");
    afficherFile(F);

    /* DEFILER 2 fois */
    int y;

    defiler(&y, &F);
    printf("sortie -> %d, file = ", y);
    afficherFile(F);

    defiler(&y, &F);
    printf("sortie -> %d, file = ", y);
    afficherFile(F);

    /* AJOUT encore */
    enfiler(99, &F);
    printf("après ajout 99 : ");
    afficherFile(F);

    /* VIDER */
    vider(&F);
    printf("Après vidage : ");
    afficherFile(F);

    return 0;
}
