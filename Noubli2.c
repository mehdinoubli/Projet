/******* monôme Noubli Mehdi  mehdi.noubli@universite-paris-saclay.fr   ******/


#include <stdio.h>
#include <stdlib.h>

/*************************************************/
/*                                               */
/*                type booléen                   */
/*                                               */
/*************************************************/

typedef enum {false, true} bool;

/*************************************************/
/*                                               */
/*          definition type liste                */
/*                                               */
/*************************************************/

typedef struct Bloc
{
    int valeur ;
    struct Bloc * suite;
} Bloc;

typedef Bloc *Liste ;

/*************************************************/
/*                                               */
/*                briques de base                */
/*                                               */
/*************************************************/


/*** les 5 fonctionnalit s suivantes sont plus du sucre syntaxique que du code utile  ***/
/*** sauf   vouloir pouvoir basculer   moindre frais sur une impl menation des listes ***/
/**** diff rentes des listes chain es propos es dans le cadre de ce projet            ***/

// Liste Vide() { return NULL ; }
// void initVide(Liste *L) { *L = NULL ; }
// bool estVide(Liste l) { return l == NULL ; }
// int premier(Liste l) { return l->valeur ; }
// Liste suite(Liste l) { return l->suite ; }

/****************/


void depile(Liste *L)
{   Liste tmp = *L ;
    *L = (*L)->suite ;
    free(tmp) ;
}

/*******/


Liste ajoute(int x, Liste l)
{   Liste tmp = (Liste) malloc(sizeof(Bloc)) ;
    tmp->valeur = x ;
    tmp->suite = l ;
    return tmp ;
}

/*******/

void empile(int x, Liste *L) 
{ *L = ajoute(x,*L) ; }

/*****************************/
/*                           */
/*       Affiche             */
/*                           */
/*****************************/

void affiche_rec(Liste l)
{
    if (l == NULL)
        printf("\n");
    else
    {
        printf("%d ", l->valeur);
        affiche_rec(l->suite);
    }
}


/*******/

void affiche_iter(Liste l)
{
    Liste L2 = l;
    while( L2 != NULL )
    {
        printf("%d ", L2->valeur);
        L2 = L2->suite;
    }
    printf("\n");
}

/****************************/
/*                          */
/*       Longueur           */
/*                          */
/****************************/

int longueur_rec (Liste l)
{
    if (l == NULL)
         return 0 ;
    else return (1 + longueur_rec(l->suite)) ;
}

/*******/

int longueur_iter (Liste l)
{
    Liste P = l;
    int cpt = 0 ;
    while (P != NULL)
    {   P = P->suite ;
        cpt++ ;
    }
    return cpt ;
}

/*****************************************/
/*                                       */
/*                 VireDernier           */
/*     avec un depile                    */
/*   la main opportuniste (version iter) */
/* ou en utilisant depile (version rec ) */ 
/*                                       */
/*****************************************/

void VD (Liste *L)
          // *L non NULL ie liste non vide
{
     if ( (*L)->suite == NULL )
            depile(L) ;   // moralement : depile(& (*L)) ;
     else VD (& (*L)->suite) ;
}

void VireDernier_rec (Liste *L)
{
     if ( *L != NULL )
          VD(L);        // moralement : VD(& (*L)) ;
}

/*************/
void VireDernier_iter (Liste *L)
{
    if ( *L != NULL)
    {
        while ( (*L)->suite != NULL )
                 L = & (*L)->suite  ;   //  &  (**L).suite  ;
        free(*L) ;
        *L = NULL ;
     }
}


/*************************************************/
/*                                               */
/*       Libere la memoire                       */
/*                                               */
/*************************************************/
void VideListe(Liste *L)
{
    if ( *L != NULL )
    {
        depile(L);
        VideListe(L);
    }
      
}

/********************************************/
/*                                          */
/*          UnPlusDeuxgalTrois              */
/*                                          */
/********************************************/

// Fonction qui vérifie si les trois premiers éléments d'une liste
// vérifient la condition : premier + deuxième = troisième.
bool UnPlusDeuxEgalTrois (Liste L)
{
    int a = 0, b = 0, c = 0;
    if (L != NULL) { a = L->valeur; L = L->suite; } 
    if (L != NULL) { b = L->valeur; L = L->suite; }  
    if (L != NULL) { c = L->valeur; }  
    return (c == a + b);   
}

/********************************************/
/*                                          */
/*             PlusCourte                   */
/*                                          */
/********************************************/


// Fonction récursive qui retourne true si L1 est strictement plus courte que L2
bool PlusCourteRec (Liste L1, Liste L2)
{
    if (L2 == NULL)       // si L2 vide, L1 ne peut pas être STRICTEMENT plus courte
        return false;
    if (L1 == NULL)       // ici L2 != NULL, donc L1 plus courte
        return true;
    return PlusCourteRec(L1->suite, L2->suite);
}

/*******/

// Fonction itérative qui retourne true si L1 est plus courte que L2
bool PlusCourteIter (Liste L1, Liste L2)
{
    // Tant que les deux listes ont encore des éléments,
    // on avance dans chacune d'elles en parallèle
    while (L1 != NULL && L2 != NULL) {
        L1 = L1->suite;   
        L2 = L2->suite;   
    }

    // Si L1 est vide mais pas L2, alors L1 est plus courte
    // Sinon (L2 vide ou les deux vides), L1 n'est pas plus courte
    return (L1 == NULL && L2 != NULL);
}

  
/********************************************/
/*                                          */
/*              Verifiek0                   */
/*                                          */
/********************************************/

// Fonction récursive qui vérifie s'il y a exactement k zéros dans la liste L
bool Verifiek0Rec (Liste L, int k)
{
    // Si k devient négatif, il y a trop de zéros → impossible
    if (k < 0)  return false;

    // Si on arrive à la fin de la liste,
    // il faut que k soit exactement 0 pour que ce soit vrai
    if (L == NULL) return (k == 0);

    // Si la valeur courante est 0, on décrémente k
    if (L->valeur == 0) 
        return Verifiek0Rec(L->suite, k - 1);

    // Sinon, on continue sans changer k
    else 
        return Verifiek0Rec(L->suite, k);
}

/*******/

// Fonction itérative qui vérifie s'il y a exactement k zéros dans la liste L
bool Verifiek0Iter (Liste L, int k)
{
    while (L != NULL && k >= 0) {
        if (L->valeur == 0)
            k--;
        L = L->suite;
    }
    return (k == 0);
}

/********************************************/
/*                                          */
/*     NombreTermesAvantZero                */
/*                                          */
/********************************************/


// Fonction itérative qui retourne le nombre d’éléments avant le premier zéro 
int NTAZ_It (Liste L)
{
    int cpt = 0; 
    // On avance dans la liste tant qu’elle n’est pas vide
    // et tant qu’on n’a pas rencontré un zéro
    while (L != NULL && L->valeur != 0) {
        cpt++;          
        L = L->suite;   
    }
    return cpt;
}

/*******/

// Fonction récursive qui retourne le nombre d’éléments avant le premier zéro.
int NTAZ_Rec (Liste L)
{
    // Si la liste est vide OU si la valeur courante vaut 0,
    // on s'arrête et on retourne 0.
    if (L == NULL || L->valeur == 0)
        return 0;

    // Sinon, on compte 1 élément et on continue sur la suite
    return 1 + NTAZ_Rec(L->suite);
}

/*******/

 // Sous fonction récursive qui compte le nombre d’éléments avant le premier zéro
int bisNTAZ(Liste L, int cpt)
{
    if (L == NULL || L->valeur == 0)
        return cpt;

    return bisNTAZ(L->suite, cpt + 1);
}

// Fonction principale qui appelle la sous-fonction bisNTAZ avec un compteur initial à 0
int NTAZ_RTSF (Liste L)
{
    return bisNTAZ(L, 0);
}

/*******/

// Sous-fonction récursive qui compte le nombre d’éléments avant le premier zéro
// en modifiant directement le compteur passé par adresse
void bisNTAZ2(Liste L, int *cpt)
{
    // Si la liste est finie ou si la valeur courante est 0, on s’arrête
    if (L == NULL || L->valeur == 0)
        return;
        
    // Sinon, on incrémente le compteur
    (*cpt)++;

    // Et on continue sur l’élément suivant
    bisNTAZ2(L->suite, cpt);
}


// Fonction principale qui utilise la sous-fonction avec un compteur passé par adresse
int NTAZ_RTSP (Liste L)
{
    int cpt = 0;          
    bisNTAZ2(L, &cpt);    
    return cpt;           
}


/********************************************/
/*                                          */
/*              TuePos                      */
/*                                          */
/********************************************/

 
// Sous Fonction récursive qui supprime tous les éléments dont la valeur correspond à leur position
void VD_Tue(Liste *L, int pos)
{
  
    if (*L != NULL) {
        if ((*L)->valeur == pos) {
            depile(L);          
            VD_Tue(L, pos);     
        } 
        else {
            VD_Tue(&((*L)->suite), pos + 1);
        }
    }
}

// Fonction principale qui lance la suppressionn en commençant à la position 11
void TuePosRec (Liste * L) 
{
    VD_Tue(L, 1);
}

/*******/

// Procédure itérative qui supprime les éléments dont la valeur est égale à leur position
void TuePosIt (Liste * L)
{
    int pos = 1;    
    Liste *p = L;     

    while (*p != NULL) {
        if ((*p)->valeur == pos) {
            depile(p);    
        } 
        else {
            p = &((*p)->suite);  
        }
        pos++;  
    }
}

/********************************************/
/*                                          */
/*            TueRetroPos                   */
/*                                          */
/********************************************/

// Sous-fonction récursive : parcourt la liste jusqu'à la fin,
// puis remonte en comptant les rétro-positions.
void bisTueRetroPos(Liste *L, int *k)
{
    if (*L == NULL) {
        // Fin de la liste : on ne fait rien, k reste à 1
        return;
    }

    // On traite d'abord la suite pour atteindre la fin
    bisTueRetroPos(&((*L)->suite), k);

    // À la remontée :
    // *k est la rétro-position de l'élément pointé par *L
    if ((*L)->valeur == *k) {
        // Si la valeur est égale à sa rétro-position, on supprime
        depile(L);
        // On ne change pas k : on a supprimé un élément
    } else {
        // Sinon, on passe à la rétro-position suivante
        (*k)++;
    }
}

// Procédure principale : supprime les éléments égaux à leur rétro-position
void TueRetroPos (Liste *L)
{
    int k = 1;             
    bisTueRetroPos(L, &k);  // Un seul parcours récursif
}


/*************************************************/
/*                                               */
/*           Main                                */
/*                                               */
/*************************************************/


// int main(int argc, char** argv)

int main()
{
    Liste l ;

        l = NULL ;
        VireDernier_rec  (&l) ;
        VireDernier_iter (&l) ;
        affiche_rec(l) ; 
        affiche_iter(l) ; 
        printf(" %d \n", longueur_iter(l)) ; 
        printf(" %d \n", longueur_rec(l)) ; 
        VideListe(&l);
        return 0;
}
