#include<stdio.h>
#include<stdlib.h>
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
    scanf(" %29[^\n]", x->hoten);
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
Node* search(DList L, int k) {
    Node *pp = L.pHead;
    while(pp != NULL) {
        if(pp->infor.masv == k)
            return pp;
        pp = pp->next;
    }
    return NULL;
}
void insert_After(DList *L, Node *q, Data x) {
    Node *pp;
    if(NULL == q) return;
    else {
        pp = (Node*)malloc(sizeof(Node));
        pp->infor = x;
        pp->next = q->next;
        q->next->prev = pp;
        q->next = pp;
        pp->prev = q;
        if(q == L->pTail)
            L->pTail = pp;
        L->spt++;
    }
}
void processList(DList L) {
    Node *pp = L.pHead;
    printf("\n%-25s %10s %8s %8s %8s\n","Ho ten", "Ma SV", "Diem 1", "Diem 2", "Diem 3");
    while(pp != NULL) {
        xuattl(pp->infor);
        pp = pp->next;
    }
}
int main() {
    DList L;
    Data x;
    Node *q;
    int n, i, k;
    initList(&L);
    printf("Nhap so sinh vien ban dau: ");
    scanf("%d", &n);
    for(i = 0; i < n; i++) {
        printf("\nNhap sinh vien thu %d:\n", i + 1);
        nhaptt(&x);
        insert_Head(&L, x);
    }
    printf("\nDanh sach ban dau:\n");
    processList(L);
    printf("\nNhap ma sinh vien q muon chen phia sau: ");
    scanf("%d", &k);
    q = search(L, k);
    if(q == NULL) {
        printf("\nKhong tim thay sinh vien co ma %d", k);
    }
    else {
        printf("\nNhap thong tin sinh vien can chen:\n");
        nhaptt(&x);
        insert_After(&L, q, x);
        printf("\nDanh sach sau khi chen:\n");
        processList(L);
    }
    return 0;
}
