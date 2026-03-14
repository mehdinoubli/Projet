/****************** monôme mehdi.noubli@universite-paris-saclay.fr       ****/
#include <stdio.h>
#include <stdlib.h>

/*************************************************/
/*                type booléen                   */
/*************************************************/
typedef enum {false, true} bool;

/*************************************************/
/*          definition type bloc_image           */
/*************************************************/
typedef struct bloc_image {
    bool blanc;
    struct bloc_image *Im[4];
} bloc_image;

typedef bloc_image *image;

/*************************************************/
/*           Allocation / Libération             */
/*************************************************/
static image NewNode(bool blanc) {
    image img = (image)malloc(sizeof(bloc_image));
    if (!img) { fprintf(stderr, "malloc failed\n"); exit(1); }
    img->blanc = blanc;
    for (int i=0;i<4;i++) img->Im[i]=NULL;
    return img;
}

static void FreeImage(image img) {
    if (img==NULL) return;        // noir : rien alloué
    if (!img->blanc) {
        for (int i=0;i<4;i++) FreeImage(img->Im[i]);
    }
    free(img);
}

/*************************************************/
/* 1. Wht / Blk / Cut                            */
/*************************************************/
image Wht(void) { return NewNode(true); }
image Blk(void) { return NULL; }

image Cut(image i0, image i1, image i2, image i3) {
    image img = NewNode(false);
    img->Im[0]=i0; img->Im[1]=i1; img->Im[2]=i2; img->Im[3]=i3;
    return img;
}

/*************************************************/
/* 2. Affiche                                    */
/*************************************************/
void Affiche(image img) {
    if (img==NULL) { putchar('Z'); return; }
    if (img->blanc) { putchar('o'); return; }
    putchar('*');
    for (int i=0;i<4;i++) Affiche(img->Im[i]);
}

/*************************************************/
/* 3. ProfAffiche                                */
/*************************************************/
static void ProfAfficheRec(image img, int prof) {
    if (img==NULL) { printf("Z%d ", prof); return; }
    if (img->blanc) { printf("o%d ", prof); return; }
    printf("*%d ", prof);
    for (int i=0;i<4;i++) ProfAfficheRec(img->Im[i], prof+1);
}

void ProfAffiche(image img) {
    ProfAfficheRec(img, 0);
    printf("\n");
}

/*************************************************/
/* 4. Lecture (clavier, ignore autres chars)     */
/*************************************************/
static int LireSymbole(void) {
    int c;
    do {
        c = getchar();
        if (c==EOF) return EOF;
    } while (c!='o' && c!='Z' && c!='*');
    return c;
}

image Lecture(void) {
    int c = LireSymbole();
    if (c==EOF) return Blk(); // par défaut
    if (c=='Z') return Blk();
    if (c=='o') return Wht();
    // '*'
    image i0 = Lecture();
    image i1 = Lecture();
    image i2 = Lecture();
    image i3 = Lecture();
    return Cut(i0,i1,i2,i3);
}

/*************************************************/
/* 5. DessinNoir / DessinBlanc                   */
/*************************************************/
bool DessinNoir(image img) {
    if (img==NULL) return true;
    if (img->blanc) return false;
    return DessinNoir(img->Im[0]) && DessinNoir(img->Im[1]) &&
           DessinNoir(img->Im[2]) && DessinNoir(img->Im[3]);
}

bool DessinBlanc(image img) {
    if (img==NULL) return false;
    if (img->blanc) return true;
    return DessinBlanc(img->Im[0]) && DessinBlanc(img->Im[1]) &&
           DessinBlanc(img->Im[2]) && DessinBlanc(img->Im[3]);
}

/*************************************************/
/* 6. QuotaNoir                                  */
/*************************************************/
double QuotaNoir(image img) {
    if (img==NULL) return 1.0;
    if (img->blanc) return 0.0;
    return (QuotaNoir(img->Im[0]) + QuotaNoir(img->Im[1]) +
            QuotaNoir(img->Im[2]) + QuotaNoir(img->Im[3])) / 4.0;
}

/*************************************************/
/* 7. Copie                                      */
/*************************************************/
image Copie(image img) {
    if (img==NULL) return NULL;
    image cpy = NewNode(img->blanc);
    for (int i=0;i<4;i++) cpy->Im[i] = Copie(img->Im[i]);
    return cpy;
}

/*************************************************/
/* 8. Diagonale(p)                               */
/*************************************************/
image Diagonale(int p) {
    if (p==0) return Blk();                 // pixel noir
    return Cut(Diagonale(p-1), Wht(), Wht(), Diagonale(p-1));
}

/*************************************************/
/* 9. SimplifieProfP                             */
/*************************************************/
static void SimplifieRec(image *pimg, int prof, int p) {
    image img = *pimg;
    if (img==NULL) return;
    if (img->blanc) return;

    if (prof==p) {
        if (DessinNoir(img)) { FreeImage(img); *pimg = Blk(); return; }
        if (DessinBlanc(img)) { FreeImage(img); *pimg = Wht(); return; }
        return;
    }
    for (int i=0;i<4;i++) SimplifieRec(&(img->Im[i]), prof+1, p);
}

void SimplifieProfP(image *pimg, int p) {
    SimplifieRec(pimg, 0, p);
}

/*************************************************/
/* 10. Incluse                                   */
/*************************************************/
bool Incluse(image a, image b) {
    // si a est tout noir, b doit être tout noir
    if (DessinNoir(a)) return DessinNoir(b);
    // si a est tout blanc, inclus
    if (DessinBlanc(a)) return true;

    // a est composée (donc contient du noir et du blanc)
    if (DessinNoir(b)) return true;
    if (DessinBlanc(b)) return false;

    // deux composées
    for (int i=0;i<4;i++) {
        if (!Incluse(a->Im[i], b->Im[i])) return false;
    }
    return true;
}

/*************************************************/
/* 11. CompteSousImagesGrises                    */
/*************************************************/
static double GrisRec(image img, int *cpt) {
    if (img==NULL) return 1.0;
    if (img->blanc) return 0.0;

    double s=0.0;
    for (int i=0;i<4;i++) s += GrisRec(img->Im[i], cpt);
    double q = s/4.0;

    if (q >= 1.0/3.0 && q <= 2.0/3.0) (*cpt)++;
    return q;
}

int CompteSousImagesGrises(image img) {
    int c=0;
    (void)GrisRec(img, &c);
    return c;
}

/*************************************************/
/* 12. Labyrinthe                                */
/*************************************************/
/* On évite de construire une grille : on teste un pixel via le quadtree */
static int ProfMax(image img) {
    if (img==NULL || img->blanc) return 0;
    int m=0;
    for (int i=0;i<4;i++) {
        int p = ProfMax(img->Im[i]);
        if (p>m) m=p;
    }
    return 1+m;
}

static bool PixelBlanc(image img, int p, int x, int y) {
    // image de taille 2^p, x,y dans [0..2^p-1]
    if (img==NULL) return false;      // noir
    if (img->blanc) return true;      // blanc
    if (p==0) return false;           // sécurité

    int demi = 1 << (p-1);
    int idx;
    if (y < demi) idx = (x < demi) ? 0 : 1;
    else          idx = (x < demi) ? 2 : 3;

    int nx = (x < demi) ? x : x-demi;
    int ny = (y < demi) ? y : y-demi;

    return PixelBlanc(img->Im[idx], p-1, nx, ny);
}

static bool DFS(int p, int x, int y, char *vis) {
    int N = 1<<p;
    if (x<0 || y<0 || x>=N || y>=N) return false;
    int id = y*N + x;
    if (vis[id]) return false;
    vis[id]=1;
    // arrivée ?
    if (x==N-1 && y==N-1) return true;
    // 4 directions
    if (DFS(p, x+1,y,vis)) return true;
    if (DFS(p, x-1,y,vis)) return true;
    if (DFS(p, x,y+1,vis)) return true;
    if (DFS(p, x,y-1,vis)) return true;
    return false;
}

/* wrapper DFS mais avec accès à l’image */
static image gImg;
static int gP;

static bool DFSimg(int x, int y, char *vis) {
    int N = 1<<gP;
    if (x<0 || y<0 || x>=N || y>=N) return false;
    if (!PixelBlanc(gImg, gP, x, y)) return false;

    int id = y*N + x;
    if (vis[id]) return false;
    vis[id]=1;

    if (x==N-1 && y==N-1) return true;

    if (DFSimg(x+1,y,vis)) return true;
    if (DFSimg(x-1,y,vis)) return true;
    if (DFSimg(x,y+1,vis)) return true;
    if (DFSimg(x,y-1,vis)) return true;
    return false;
}

bool Labyrinthe(image img) {
    int p = ProfMax(img);
    int N = 1<<p;

    // départ ou arrivée noirs => impossible
    if (!PixelBlanc(img,p,0,0)) return false;
    if (!PixelBlanc(img,p,N-1,N-1)) return false;

    char *vis = (char*)calloc((size_t)N*N, 1);
    if (!vis) { fprintf(stderr,"calloc failed\n"); exit(1); }

    gImg = img; gP = p;
    bool ok = DFSimg(0,0,vis);

    free(vis);
    return ok;
}

/*************************************************/
/* -------------- TESTS intégrés --------------- */
/*************************************************/
#define RUN_TESTS 1

static image LectureDepuisChaine(const char **ps) {
    char c;
    do {
        c = **ps;
        if (c=='\0') return Blk();
        (*ps)++;
    } while (c!='o' && c!='Z' && c!='*');

    if (c=='Z') return Blk();
    if (c=='o') return Wht();
    image i0 = LectureDepuisChaine(ps);
    image i1 = LectureDepuisChaine(ps);
    image i2 = LectureDepuisChaine(ps);
    image i3 = LectureDepuisChaine(ps);
    return Cut(i0,i1,i2,i3);
}

static void Header(const char *t) {
    printf("\n================ %s ================\n", t);
}

int main(void) {

#if RUN_TESTS
    // 5 : DessinBlanc / DessinNoir
    Header("Test DessinBlanc / DessinNoir");
    const char *s1="**o*oooo*ooooooo*oooo";
    const char *p1=s1;
    image A = LectureDepuisChaine(&p1);
    printf("Affiche : "); Affiche(A); printf("\n");
    printf("DessinBlanc=%d (attendu 1)\n", DessinBlanc(A));
    printf("DessinNoir =%d (attendu 0)\n", DessinNoir(A));
    FreeImage(A);

    // 6 : QuotaNoir
    Header("Test QuotaNoir");
    const char *s2="*Z*oZooZ*ZZZo";
    const char *p2=s2;
    image B = LectureDepuisChaine(&p2);
    printf("Affiche : "); Affiche(B); printf("\n");
    printf("QuotaNoir=%.2f (attendu 0.75)\n", QuotaNoir(B));
    FreeImage(B);

    // 8 : Diagonale
    Header("Test Diagonale(3)");
    image D = Diagonale(3);
    printf("Affiche : "); Affiche(D);
    printf("\nAttendu ~ ***ZooZoo*ZooZoo**ZooZoo*ZooZ\n");
    FreeImage(D);

    // 9 : SimplifieProfP
    Header("Test SimplifieProfP p=2");
    const char *s3="*(*ZZZZ)(*Zo(*Z(*Z(*ZZZZ)(*ZZZZ)(*ZZZZ))ZZ)o)(*ZoZ(*ZoZ(*oooo)))(*oo(*oooo)o)";
    const char *p3=s3;
    image C = LectureDepuisChaine(&p3);
    printf("Avant : "); Affiche(C); printf("\n");
    SimplifieProfP(&C,2);
    printf("Apres : "); Affiche(C); printf("\n");
    FreeImage(C);

    // 10 : Incluse
    Header("Test Incluse");
    const char *sa="***ooooZoZoZ**ooZZoo*ZooZ";
    const char *sb="**oZZZ*ooZo*ZZZZ*ZoZ*ZZZo";
    const char *pa=sa, *pb=sb;
    image IA = LectureDepuisChaine(&pa);
    image IB = LectureDepuisChaine(&pb);
    printf("Incluse=%d (attendu 0)\n", Incluse(IA,IB));
    FreeImage(IA); FreeImage(IB);

    // 11 : CompteSousImagesGrises
    Header("Test CompteSousImagesGrises");
    const char *sg="*Z*oZooo*Zooo";
    const char *pg=sg;
    image G = LectureDepuisChaine(&pg);
    printf("Affiche : "); Affiche(G); printf("\n");
    printf("Grises=%d (attendu 1)\n", CompteSousImagesGrises(G));
    FreeImage(G);

    // 12 : Labyrinthe (deux exemples du sujet)
    Header("Test Labyrinthe");
    const char *strue =
        "***ooZo**ZZoooZZ*Zoo*ZooZZ "
        "***ooZZoZZ*o*ooZoo*Zooo*oZ*oooZo*Z*oZoZoo "
        "*Z**ooZoooZZ*oooZ "
        "**oZZZZ*oooZ*oZoo";
    const char *sfalse =
        "***ooZo**ZZoooZZ*Zoo*ZooZZ "
        "***ooZZoZZ*o*ooZoo*Zooo*oZ*ZooZo*Z*oZoZoo "
        "*Z**ooZoooZZ*oooZ "
        "**oZZZZ*oooZ*oZoo";

    const char *pt=strue, *pf=sfalse;
    image LT = LectureDepuisChaine(&pt);
    image LF = LectureDepuisChaine(&pf);
    printf("Labyrinthe(true)=%d (attendu 1)\n", Labyrinthe(LT));
    printf("Labyrinthe(false)=%d (attendu 0)\n", Labyrinthe(LF));
    FreeImage(LT); FreeImage(LF);

    printf("\n===== FIN TESTS =====\n");
#else
    // Mode lecture clavier si tu veux :
    image X = Lecture();
    Affiche(X); printf("\n");
    ProfAffiche(X);
    FreeImage(X);
#endif

    return 0;
}
