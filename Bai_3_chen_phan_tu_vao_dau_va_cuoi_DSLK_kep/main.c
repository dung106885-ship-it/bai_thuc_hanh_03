#include<stdio.h>
#include<stdlib.h>
#include<string.h>
typedef struct {
    char hoten[30];
    int masv;
    float d1, d2, d3;
}Data;
typedef struct tagNode {
    Data infor;
    struct tagNode *next, *prev;
}Node;
typedef struct {
    Node *pHead;
    Node *pTail;
    int spt;
}DList;
void initList(DList *L) {
    L->pHead = NULL;
    L->pTail = NULL;
    L->spt = 0;
}
int emptyList(DList L) {
    return (L.spt == 0);
}
void nhaptt(Data *x) {
    printf("Nhap ho ten: ");
    fflush(stdin);
    gets(x->hoten);
    printf("Nhap ma sinh vien: ");
    scanf("%d", &x->masv);
    printf("Nhap diem 1: ");
    scanf("%f", &x->d1);
    printf("Nhap diem 2: ");
    scanf("%f", &x->d2);
    printf("Nhap diem 3: ");
    scanf("%f", &x->d3);
}
void xuattl(Data x) {
    printf("%-25s %10d %8.2f %8.2f %8.2f\n",
           x.hoten, x.masv, x.d1, x.d2, x.d3);
}
void insert_Head(DList *L, Data x) {
    Node *pp;
    pp = (Node*)malloc(sizeof(Node));
    pp->infor = x;
    pp->next = NULL;
    pp->prev = NULL;
    if(emptyList(*L)) {
        L->pHead = pp;
        L->pTail = pp;
    }
    else {
        L->pHead->prev = pp;
        pp->next = L->pHead;
        L->pHead = pp;
    }
    L->spt++;
}
void insert_Tail(DList *L, Data x) {
    Node *pp;
    pp = (Node*)malloc(sizeof(Node));
    pp->infor = x;
    pp->next = NULL;
    pp->prev = NULL;
    if(emptyList(*L)) {
        L->pHead = pp;
        L->pTail = pp;
    }
    else {
        L->pTail->next = pp;
        pp->prev = L->pTail;
        L->pTail = pp;
    }
    L->spt++;
}
void processList(DList L) {
    Node *pp = L.pHead;
    printf("\n%-25s %10s %8s %8s %8s\n",
           "Ho ten", "Ma SV", "Diem 1", "Diem 2", "Diem 3");
    while(pp != NULL) {
        xuattl(pp->infor);
        pp = pp->next;
    }
}
int main() {
    DList L;
    Data x;
    int chon;
    initList(&L);
    do {
        printf("\n1. Chen vao dau danh sach");
        printf("\n2. Chen vao cuoi danh sach");
        printf("\n0. Thoat");
        printf("\nNhap lua chon: ");
        scanf("%d", &chon);
        if(chon == 1) {
            nhaptt(&x);
            insert_Head(&L, x);
        }
        else if(chon == 2) {
            nhaptt(&x);
            insert_Tail(&L, x);
        }
        if(chon == 1 || chon == 2) {
            printf("\nDanh sach sinh vien:\n");
            processList(L);
        }
    } while(chon != 0);
    return 0;
}
