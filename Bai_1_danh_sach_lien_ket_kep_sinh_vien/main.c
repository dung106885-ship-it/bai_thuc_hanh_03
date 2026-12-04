#include<stdio.h>
#include<stdlib.h>
typedef struct {
    char hoten[30];
    int masv;
    float d1, d2, d3;
}Data;
typedef struct tagNode
{
    Data infor;
    struct tagNode *next, *prev;
}Node;
typedef struct
{
    Node *pHead;
    Node *pTail;
    int spt;
}DList;
void initList(DList *L)
{
    L->pHead = NULL;
    L->pTail = NULL;
    L->spt = 0;
}
int emptyList(DList L)
{
    return (L.spt == 0);
}
void nhap(Data *x)
{
    printf("Nhap ho ten: ");
    scanf(" %29[^\n]", x->hoten);
    printf("Nhap ma sv: ");
    scanf("%d", &(x->masv));
    printf("Nhap diem mon 1: ");
    scanf("%f", &(x->d1));
    printf("Nhap diem mon 2: ");
    scanf("%f", &(x->d2));
    printf("Nhap diem mon 3: ");
    scanf("%f", &(x->d3));
}
void in(Data x)
{
    printf("Ten: %s, Ma: %d, Diem 1: %.2f, Diem 2: %.2f, Diem 3: %.2f\n",
        x.hoten, x.masv, x.d1, x.d2, x.d3);
}
void insert_Head(DList *L, Data x)
{
    Node *pp;
    pp = (Node*) malloc(sizeof(Node));
    pp->infor = x;
    pp->prev = NULL;
    pp->next = NULL;
    if(emptyList(*L)){
        L->pHead = pp;
        L->pTail = pp;
    }
    else {
        pp->next = L->pHead;
        L->pHead->prev = pp;
        L->pHead = pp;
    }
    L->spt++;
}
void insert_Tail(DList *L, Data x)
{
    Node *pp;
    pp = (Node*) malloc(sizeof(Node));
    pp->infor = x;
    pp->next = NULL;
    pp->prev = NULL;
    if(emptyList(*L)){
        L->pHead = pp;
        L->pTail = pp;
    }
    else {
        pp->prev = L->pTail;
        L->pTail->next = pp;
        L->pTail = pp;
    }
    L->spt++;
}
void xuattl(Data x)
{
    in(x);
}
void processList(DList L)
{
    Node *pp = L.pHead;
    int d = 0;
    while(pp != NULL){
        if(pp->infor.d1 < 4 || pp->infor.d2 < 4 || pp->infor.d3 < 4)
        {
            d++;
            xuattl(pp->infor);
        }
        pp = pp->next;
    }
    printf("\nSo sv phai hoc lai la %d", d);
}
void processList_Reverse(DList L)
{
    Node *pp = L.pTail;
    while(pp != NULL){
        in(pp->infor);
        pp = pp->prev;
    }
}
int main()
{
    DList L;
    int kt = 0;
    Data x;
    initList(&L);
    do{
        printf("\nChuong trinh lam viec voi DSLK kep SV\n");
        printf("\n1: Them nut vao dau danh sach");
        printf("\n2: Them nut vao cuoi danh sach");
        printf("\n3: Duyet ds sinh vien phai hoc lai");
        printf("\n4: Duyet ds tu cuoi ve dau");
        printf("\n0: Thoat");
        printf("\nMoi ban chon: ");
        int chon;
        scanf("%d", &chon);
        switch(chon){
            case 1:
                nhap(&x);
                insert_Head(&L, x);
                break;
            case 2:
                nhap(&x);
                insert_Tail(&L, x);
                break;
            case 3:
                processList(L);
                break;
            case 4:
                processList_Reverse(L);
                break;
            case 0:
                printf("Bye bye\n");
                kt = 1;
                break;
        }
    }while(kt == 0);
    return 0;
}
