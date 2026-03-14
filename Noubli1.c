
/******* monôme Noubli Mehdi  mehdi.noubli@universite-paris-saclay.fr   ******/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <float.h>

/*************************************************/
/*                                               */
/*                type booléen                   */
/*                                               */
/*************************************************/

typedef enum {false, true} bool;

/*************************************************/
/*                                               */
/*            factorielle                        */
/*                                               */
/*************************************************/

long fact1 (int n) 
{ if (n==0) return 1 ;
  else return fact1(n-1) * n ; 
}

/*************************************************/

// itou avec un argument out => passage par adresse
             
             // (...(((1*1)*2)*3) ... *n)
void bisfact2(int n, long * r) 
{ if (n==0) 
         *r = 1 ;
  else { bisfact2(n-1,r) ;
         *r = n**r ;  // ou *r*n
       }        // Notez le double sens de * ...
}

long fact2 (int n)
{ long r ;
  bisfact2(n,&r) ;
  return r ;
}

/*************************************************/

// variante qui consiste en fait à initialier r beaucoup plus tôt
// du coup, r est inout

void bisfact3(int n, long * r) 
{ if (n==0) {}
  else { bisfact3(n-1,r) ;
         *r = n**r ;  }  
}

long fact3 (int n)
{ long r = 1 ;
  bisfact3(n,&r) ;
  return r ;
}

/*************************************************/

// Ici r est vraiment inout, récursif terminal
// le calcul est différent : (((...((1*n)*(n-1)) ... *3)*2)*1)

void bisfact4(int n, long * r) 
{ if (n==0) {}
  else { *r = n**r ;  
        bisfact4(n-1,r) ; }  
}

long fact4 (int n)
{ long r = 1 ;
  bisfact4(n,&r) ;
  return r ;
}

/*************************************************/

// et ce code-ci est *** FAUX **** !!! Comprenez-vous pourquoi ?

void bisfact5(int n, long * r) 
{ if (n==0) *r = 1 ;
  else { *r = n**r ;  
        bisfact5(n-1,r) ; }  
}

long fact5 (int n)
{ long r ;
  bisfact5(n,&r) ;
  return r ;
}

/*************************************************/

// itou en stoquant tout dans un tableau... (très bof en complexité espace)
// c'est juste pour manipuler un peu les tableaux

long fact6(int n) 
{ long * T = (long *) malloc((n+1)*sizeof(long)) ;
  T[0] = 1 ;
  for (int i=1 ; i <= n ; i++)
          T[i] = i* T[i-1] ;
  long r = T[n] ;
  free(T) ;
  return r ;
}

/*************************************************/

#define VersionsFact 6
     // nombre de versions de factorielle

/*************************************************/

long fact(int n , int v )   // numéro de version
{ switch (v)  
   {
   case 1 : return fact1(n) ; break ;
   case 2 : return fact2(n) ; break ; 
   case 3 : return fact3(n) ; break ;
   case 4 : return fact4(n) ; break ;
   case 5 : return fact5(n) ; break ;
   case 6 : return fact6(n) ; break ;
     default : return 0 ; 
   }
}


/*************************************************/
/*                                               */
/*            Calcul de e                        */
/*                                               */
/*************************************************/

/* Idée : calculer e = sum_{n>=0} 1/n!
   sans refaire fact(n) à chaque fois.
   On utilise le terme récurrent : term_{n+1} = term_n / (n+1),
   et on s'arrête quand l'addition n'a plus d'effet (sum+term == sum)
   ce qui colle à la précision du type (float/double/long double).
*/

float Efloat (void)
{
  float sum = 1.0f;   // somme courante
  float term = 1.0f;  // terme courant = 1/n!
  float eps = 1e-7f; 
  int n = 1;

  float old;
  do {
    old = sum;
    term = term / (float)n;  // 1/n!
    sum = sum + term;
    n++;
  } while (fabsf(sum - old) > eps);

  return sum;
}



/*************************************************/

double Edouble (void)
{
  double sum = 1.0;
  double term = 1.0;
  double eps = 1e-15;
  int n = 1;

  double old;
  do {
    old = sum;
    term = term / (double)n;
    sum = sum + term;
    n++;
  } while (fabs(sum - old) > eps);

  return sum;
}

  
/*************************************************/

long double Elongdouble (void)
{
  long double sum = 1.0L;
  long double term = 1.0L;
  long double eps = 1e-18L;
  int n = 1;

  long double old;
  do {
    old = sum;
    term = term / (long double)n;
    sum = sum + term;
    n++;
  } while (fabsl(sum - old) > eps);

  return sum;
}


/*************************************************/
/*                                               */
/*            Suite Y                            */
/*                                               */
/*************************************************/

/* y0 = e - 1 ; y_n = n*y_{n-1} - 1
   On affiche n termes (0..n-1) ou bien 0..n ? Le sujet dit "les 30 premiers termes".
   Ici on affiche y0...y_{n-1} pour n passé en paramètre.
*/

void afficheYfloat (int n) 
{
  float e = Efloat();
  float y = e - 1.0f;            // y0
  printf("[float] y0..y%d :\n", n-1);
  for (int k = 0; k < n; k++) {
    printf("  y[%2d] = %.9g\n", k, y);
    // prépare le prochain si on continue
    y = (float)(k+1) * y - 1.0f; // y_{k+1} = (k+1)*y_k - 1
  }
  printf("\n");
}

/*************************************************/

void afficheYdouble (int n)  
{
  double e = Edouble();
  double y = e - 1.0;            // y0
  printf("[double] y0..y%d :\n", n-1);
  for (int k = 0; k < n; k++) {
    printf("  y[%2d] = %.17g\n", k, y);
    y = (double)(k+1) * y - 1.0; // y_{k+1}
  }
  printf("\n");
}

/*************************************************/

void afficheYlongdouble (int n)
{
  long double e = Elongdouble();
  long double y = e - 1.0L;      // y0
  printf("[long double] y0..y%d :\n", n-1);
  for (int k = 0; k < n; k++) {
    // impression portable pour long double : utiliser %Lf
    printf("  y[%2d] = %.21Lf\n", k, y);
    y = (long double)(k+1) * y - 1.0L; // y_{k+1}
  }
  printf("\n");
}

/*************************************************/
/*                                               */
/*          Permutations tableaux                */
/*                                               */
/*************************************************/

int Int_Lire ()     // Lecture simpliste d'un entier positif ou nul
                    // ignore les char avant le premier chiffre
                    // s'arrête en absorbant le char après le dernier chiffre
                    // exemple "truc bidule 345x" donne 345
{ char c ; 
 do c = getchar() ; while ( c<'0' || c>'9') ;
 int n = (int) (c - '0') ;
 do { c = getchar() ;
      if ( c<'0' || c>'9') break ;
      n = n*10 + (int) (c - '0') ;
    } while (true) ;
 return n ;
 }
 
/*************************************************/

int* P_Lire (int n)
{ printf("Input Permutation 0..%d : ", n-1) ;
int* T = (int*) malloc(n*sizeof(int)) ;
  for (int i=0 ; i<n ; i++) T[i] = Int_Lire() ;
  return T ;
}

/*************************************************/

int* P_Zero (int n)    // Permutation bidon, qui n'est pas une permutation (sauf n=0 ou 1 ...)
{ int* T = (int*) malloc(n*sizeof(int)) ;
  for (int i=0 ; i<n ; i++) T[i] = 0 ;
  return T ;
}

/*************************************************/

void P_Affiche (int* P , int n)
{ printf("[") ;
  for (int i=0 ; i<n ; i++) printf(" %d",P[i]) ;
  printf(" ]\n") ;
} 

/*************************************************/

int* P_identite (int n)
{
  int *T = (int*) malloc(n * sizeof(int));
  for (int i = 0; i < n; i++) T[i] = i;
  return T;
}

/*************************************************/

int* P_Inverse (int* P , int n)
{
  int *Inv = (int*) malloc(n * sizeof(int));
  for (int i = 0; i < n; i++) {
    Inv[P[i]] = i;
  }
  return Inv;
}


/*************************************************/

// écrit PoQ dans R, i.e. (P o Q)[i] = P[ Q[i] ]
void P_Compose(int* P, int* Q, int* R , int n)  
{
  for (int i = 0; i < n; i++) {
    R[i] = P[Q[i]];
  }
}


/*************************************************/

bool P_Verifie (int* P , int n)
{
  if (n < 0) return false;
  bool *vu = (bool*) calloc(n, sizeof(bool));
  if (!vu) return false;

  for (int i = 0; i < n; i++) {
    int v = P[i];
    if (v < 0 || v >= n || vu[v]) {
      free(vu);
      return false;
    }
    vu[v] = true;
  }
  free(vu);
  return true;
}


/**********************/

// helpers pour puissances
static int* P_dup(int* P, int n) {
  int *C = (int*) malloc(n * sizeof(int));
  for (int i = 0; i < n; i++) C[i] = P[i];
  return C;
}
static void P_copy_into(int* src, int* dst, int n) {
  for (int i = 0; i < n; i++) dst[i] = src[i];
}

/**********************/

 int* P_power1(int* P, int n, int k)
{
  int *res = P_identite(n);
  int *tmp = (int*) malloc(n * sizeof(int));
  for (int t = 0; t < k; t++) {
    P_Compose(P, res, tmp, n);
    P_copy_into(tmp, res, n);
  }
  free(tmp);
  return res;
}


/**********************/

// récursif simple : P^k = (P^(k-1)) o P
static int* P_power2_rec(int* P, int n, int k)
{
  if (k == 0) return P_identite(n);
  int *prev = P_power2_rec(P, n, k-1);
  int *out  = (int*) malloc(n * sizeof(int));
  P_Compose(P, prev, out, n); // out = P o prev = P^k
  free(prev);
  return out;
}

int* P_power2(int* P, int n, int k) // récursif, complexité environ k
{
  if (k < 0) return NULL;
  return P_power2_rec(P, n, k);
}

/**********************/

// récursif rapide (log k) : exponentiation par dichotomie
static int* P_compose_new(int* A, int* B, int n) {
  int *R = (int*) malloc(n * sizeof(int));
  P_Compose(A, B, R, n);
  return R;
}

static int* P_power3_rec(int* P, int n, int k)
{
  if (k == 0) return P_identite(n);
  if (k % 2 == 0) {
    int *half = P_power3_rec(P, n, k/2);
    int *res  = P_compose_new(half, half, n); // half o half
    free(half);
    return res;
  } else {
    int *less = P_power3_rec(P, n, k-1);
    int *res  = P_compose_new(P, less, n); // P o (P^(k-1))
    free(less);
    return res;
  }
}

int* P_power3(int* P, int n, int k) // récursif, complexité environ log2(k)  
{
  if (k < 0) return NULL;
  return P_power3_rec(P, n, k);
}

/**********************/

int* P_power4(int* P, int n, int k) // itératif, complexité ~ log2(k)
{
  int *res  = P_identite(n);
  int *base = P_dup(P, n);
  int *tmp;

  while (k > 0) {
    if (k % 2 == 1) {                 
      tmp = P_compose_new(base, res, n); // res <- base o res
      free(res);
      res = tmp;
    }
    k = k / 2;
    if (k > 0) {                     
      tmp = P_compose_new(base, base, n); // base <- base o base
      free(base);
      base = tmp;
    }
  }

  free(base);
  return res;
}


/*************************************************/

const int VersionsPuissance = 4 ;
    // nombre de versions de Puissance, soit 4 selon énoncé

/*************************************************/

int* P_power(int* P, int n, int k, int v )   // version v de 1 à VersionsPuissance
{ switch (v)  
   {
   case 1 : return P_power1(P,n,k) ; break ;
   case 2 : return P_power2(P,n,k) ; break ;
   case 3 : return P_power3(P,n,k) ; break ;
   case 4 : return P_power4(P,n,k) ; break ;
   default : return NULL ; 
   }
}

/*************************************************/

// Fisher-Yates pour permutation uniforme
int* P_random (int n) 
{ 
  int *T = P_identite(n);
  // seed global (inoffensif si appelé plusieurs fois)
  static bool seeded = false;
  if (!seeded) { srand((unsigned) time(NULL)); seeded = true; }
  for (int i = n-1; i > 0; i--) {
    int j = rand() % (i+1);
    int tmp = T[i]; T[i] = T[j]; T[j] = tmp;
  }
  return T;
}


/*************************************************/
/*                                               */
/*            Syracuse                           */
/*                                               */
/*************************************************/

        /**********************/
        
#define CSyr 2025
      
        /**********************/
        


/*************************************************/

int SyracuseI (int n)
{
  int x = CSyr;
  while (n > 0) {
    if ((x & 1) == 0) x = x / 2;
    else              x = 3*x + 1;
    n--;
  }
  return x;
}


  
/*************************************************/

// récursif terminal avec sous-fonction (retourne un int)
static int syr_sf_rec(int current, int steps)
{
  if (steps == 0) return current;
  int next = ((current & 1) == 0) ? (current/2) : (3*current + 1);
  return syr_sf_rec(next, steps - 1);
}

int SyracuseSF (int n)
{
  return syr_sf_rec(CSyr, n);
}

/*************************************************/

// récursif terminal avec sous-procédure (inout par pointeur)
static void syr_sp_rec(int *current_io, int steps)
{
  if (steps == 0) return;
  int c = *current_io;
  *current_io = ((c & 1) == 0) ? (c/2) : (3*c + 1);
  syr_sp_rec(current_io, steps - 1);
}

int SyracuseSP (int n)
{
  int x = CSyr;
  syr_sp_rec(&x, n);
  return x;
}

/*************************************************/

// récursif direct (non terminal)
int SyracuseR (int n)
{
  if (n == 0) return CSyr;
  int prev = SyracuseR(n-1);
  return ((prev & 1) == 0) ? (prev/2) : (3*prev + 1);
}

 
/*************************************************/

#define VersionsSyracuse 4
    // nombre de versions codees

/*************************************************/

int Syracuse (int n, int i)
{ switch (i)  
   {
   case 1 : return SyracuseI  (n) ; // break ;  
   case 2 : return SyracuseSF (n) ; // break ;  
   case 3 : return SyracuseSP (n) ; // break ;  
   case 4 : return SyracuseR  (n) ; // break ;  
   default : return 0 ; 
   }
}



/*************************************************/
/*                                               */
/*               main                            */
/*                                               */
/*************************************************/


int main()
{
       

       
/************************************************************************/
 
      // mettre "if true" vs "if false" selon que vous voulez les tests ou pas
  
/************************  taille des nombres  *************************/
      
if (true) {  
  

       printf("tailles des nombres (peuvent varier selon le compilo) :\n") ;
       
       printf("short : %d octets\n", (int) sizeof(short));
       printf("int : %d octets\n", (int) sizeof(int));
       printf("long : %d octets\n", (int) sizeof(long));
       printf("long long : %d octets\n", (int) sizeof(long long));
       printf("float : %d octets\n", (int) sizeof(float));
       printf("double : %d octets\n", (int) sizeof(double));
       printf("long double : %d octets\n", (int) sizeof(long double));
       printf("\n") ;
 
       printf("limite des flottants (peuvent varier selon le compilo) :\n") ;
             
       float z1 ;
       double z2 ;
       long double z3 ;
       
       int cpt ;

       z1 = 2.0 ; cpt = 0 ;
       while ( z1 > 1 ) { z1 = (z1-1)/10+1 ; cpt ++ ; }
       printf("1+1/10^c devient 1 a partir de c=%d pour les float\n", cpt) ; 
    
       z2 = 2.0 ; cpt = 0 ;
       while ( z2 > 1 ) { z2 = (z2-1)/10+1 ; cpt ++ ; }
       printf("1+1/10^c devient 1 a partir de c=%d pour les double\n", cpt) ; 
      
       z3 = 2.0 ; cpt = 0 ;
       while ( z3 > 1 ) { z3 = (z3-1)/10+1 ; cpt ++ ; }
       printf("1+1/10^c devient 1 a partir de c=%d pour les long double\n", cpt) ; 
       
       z1 = 1.0 ; cpt = 0 ;
       while ( z1 > 0 ) { z1 = z1/10 ; cpt ++ ; }
       printf("1/10^c devient 0 a partir de c=%d pour les float\n", cpt) ; 
       
       z2 = 1.0 ; cpt = 0 ;
       while ( z2 > 0 ) { z2 = z2/10 ; cpt ++ ; }
       printf("1/10^c devient 0 a partir de c=%d pour les double\n", cpt) ; 
       
       z3 = 1.0 ; cpt = 0 ;
       while ( z3 > 0 ) { z3 = z3/10 ; cpt ++ ; }
       printf("1/10^c devient 0 a partir de c=%d pour les long double\n", cpt) ; 

       printf("\n") ;

}

/************************  factorielle  *************************/

if (true) {

     printf("factorielles de 0, 1, 2, 3, 4, 5, 10, 30, 100, %d codes : \n", VersionsFact) ;
     for (short v=1 ; v<=VersionsFact ; v++ )
        printf("version %d : %ld %ld %ld %ld %ld %ld %ld %ld %ld \n",
            v, fact(0,v), fact(1,v), fact(2,v), fact(3,v), fact(4,v), fact(5,v), fact(10,v), fact(30,v), fact(100,v)) ; 
     printf("\n") ;
}


/******************    Autour de e      *******************************/

  // d'après google,
  // e = 2,7182818284 5904523536 0287471352 6624977572 4709369995 
  //       9574966967 6277240766 3035354759 4571382178 5251664274

if (false) {  

        printf(" e1 = %.20f  \n", Efloat() ) ;
        printf(" e3 = %.30lf \n", Edouble() ) ; 
        printf(" e3 = %.40LF \n", Elongdouble() ) ; 
        printf("\n") ;

        
}

if (false) {  
            printf("Valeurs de Y, selon float, double, longdouble :\n") ;
            afficheYfloat(30) ;
            afficheYdouble(30) ;
            afficheYlongdouble(30) ;
            printf("\n") ;
}
 

/******************************* Permutations **************************/

if (false) 

{ printf("dim des permutations ? : \n") ; 
   int dim = Int_Lire() ;
   
   printf("Identite : ") ; 
   P_Affiche(P_identite(dim),dim) ;
    
   int * tmp1 = P_Lire(dim) ; 
   P_Affiche(tmp1,dim) ;    
   printf("Permutation correcte ? : %d \n", P_Verifie(tmp1,dim)) ;
   
   int * tmp2 = P_Lire(dim) ;
   int * tmp3 = (int *) malloc(dim*sizeof(int)) ;
   P_Compose(tmp1,tmp2,tmp3,dim) ;
   printf("Composee des permutations en input :" ) ; P_Affiche(tmp3,dim) ; 
   
   int * tmp = P_random(dim) ; 
         printf("permutation aleatoire :" ) ; P_Affiche(tmp,dim) ;

     printf ("puissances 0, 1, 2, 3, dim, dim! \n") ;       
     for(int v=1 ; v<= VersionsPuissance ; v++)
    { printf ("version puissance %d \n", v) ;
      P_Affiche(P_power(tmp,dim,0,v),dim) ;    // note : fuite memoire ici....
      P_Affiche(P_power(tmp,dim,1,v),dim) ;  
      P_Affiche(P_power(tmp,dim,2,v),dim) ;  
      P_Affiche(P_power(tmp,dim,3,v),dim) ;  
      P_Affiche(P_power(tmp,dim,dim,v),dim) ;  
      P_Affiche(P_power(tmp,dim,fact1(dim),v),dim) ;   
     }

   free(tmp1) ; free(tmp2) ; free(tmp3) ; free(tmp) ; 
   
       printf("\n") ;


}

/******************    Syracuse    *******************************/
 
 
         
if (false) {   // Test de toutes les versions
 
    for(int v=1 ; v<=VersionsSyracuse ; v++)  // numéro de version       
        {        
        printf("\n Syr %d \n", v) ;        
        for(int j=0 ; j<=3 ; j++) 
        printf("Syr%d(%d) = %d \n", v, j, Syracuse(j,v)) ;  
        
        long n = 1 ; 
        for (int j=1 ; j<=3 ; j++)
           { n = n*10 ;
             printf("Syr%d(10^%d) = %d \n", v, j, Syracuse(n,v)) ; }  
             
        printf("\n") ;
 
             
                  
       }
}



/***********************************************************************/

 

    return 0;
}







