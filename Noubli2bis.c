/************  Noubli Mehdi  mehdi.noubli@universite-paris-saclay.fr   ************/

#include <stdio.h>
#include <stdlib.h>

/*************   Liste d’entiers   *************/

typedef struct Cell {
    int val;
    struct Cell *next;
} Cell;

typedef Cell* Liste;

Liste cons(int x, Liste L) {
    Cell *c = malloc(sizeof(Cell));
    c->val = x;
    c->next = L;
    return c;
}

void free_liste(Liste L) {
    while (L != NULL) {
        Cell *tmp = L;
        L = L->next;
        free(tmp);
    }
}

void print_liste(Liste L) {
    printf("[");
    while (L != NULL) {
        printf("%d", L->val);
        if (L->next) printf(", ");
        L = L->next;
    }
    printf("]");
}

/*************   Liste de listes   *************/

typedef struct CellLL {
    Liste L;
    struct CellLL *next;
} CellLL;

typedef CellLL* LListe;

LListe ll_cons(Liste L, LListe R) {
    CellLL *c = malloc(sizeof(CellLL));
    c->L = L;
    c->next = R;
    return c;
}

void print_ll(LListe LL) {
    printf("[");
    while (LL != NULL) {
        print_liste(LL->L);
        if (LL->next) printf(", ");
        LL = LL->next;
    }
    printf("]\n");
}

void free_ll(LListe LL) {
    while (LL != NULL) {
        CellLL *tmp = LL;
        LL = LL->next;
        free_liste(tmp->L);
        free(tmp);
    }
}

/*************  OUTIL : Ajoute x en tête à toutes les listes d’un LListe  *************/

LListe prepend_to_all(int x, LListe LL) {
    LListe res = NULL, last = NULL;

    for (CellLL *p = LL; p != NULL; p = p->next) {
        Liste L2 = cons(x, p->L);

        CellLL *c = ll_cons(L2, NULL);

        if (res == NULL)
            res = c;
        else
            last->next = c;

        last = c;
    }
    return res;
}

/*************  OUTIL : Concaténation de deux LL  ****************/

LListe ll_append(LListe A, LListe B) {
    if (A == NULL) return B;
    LListe p = A;
    while (p->next != NULL) p = p->next;
    p->next = B;
    return A;
}

/*************   PPQ interne   ****************/

LListe PPQfixe(int p1, int p2, int q, int premier) {

    if (q == 0) {
        return ll_cons(NULL, NULL); // [[]]
    }

    if (q < p1) return NULL; // impossible
    if (premier > p2) return NULL;

    LListe res_total = NULL;

    for (int x = premier; x <= p2 && x <= q; x++) {

        LListe sous = PPQfixe(p1, p2, q - x, p1);

        LListe avec_x = prepend_to_all(x, sous);

        res_total = ll_append(res_total, avec_x);
    }

    return res_total;
}

/*************   PPQ externe   ****************/

LListe PPQ(int p1, int p2, int q) {
    return PPQfixe(p1, p2, q, p1);
}

/*************   MAIN TEST   ****************/

int main() {
    LListe r = PPQ(2, 4, 9);
    print_ll(r);
    free_ll(r);
    return 0;
}
