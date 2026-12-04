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
void del_Head(DList *L) {
    Node *pp;
    if(emptyList(*L)) return;
    else {
        pp = L->pHead;
        L->pHead = pp->next;

        if(L->pHead != NULL)
            L->pHead->prev = NULL;
        free(pp);
        L->spt--;
        if(L->pHead == NULL)
            L->pTail = NULL;
    }
}
void del_After(DList *L, Node *q) {
    Node *pp;
    if(NULL == q || q->next == NULL) return;
    else {
        pp = q->next;
        q->next = pp->next;
        if(pp->next != NULL)
            pp->next->prev = q;
        free(pp);
        L->spt--;
        if(L->pTail == NULL || pp == L->pTail)
            L->pTail = q;
    }
}
void del_K(DList *L, char K[30]) {
    Node *pp = L->pHead, *q;
    while(pp != NULL && strstr(pp->infor.hoten, K) == NULL)
        pp = pp->next;
    if(NULL == pp) return;
    else {
        if(pp == L->pHead)
            del_Head(L);
        else {
            q = pp->prev;
            del_After(L, q);
        }
    }
}
void processList(DList L) {
    Node *pp = L.pHead;
    printf("\n%-25s %10s %8s %8s %8s\n", "Ho ten", "Ma SV", "Diem 1", "Diem 2", "Diem 3");
    while(pp != NULL) {
        xuattl(pp->infor);
        pp = pp->next;
    }
}
int main() {
    DList L;
    Data x;
    char K[30];
    int n, i, chon;
    initList(&L);
    printf("Nhap so sinh vien: ");
    scanf("%d", &n);
    for(i = 0; i < n; i++) {
        printf("\nNhap sinh vien thu %d:\n", i + 1);
        nhaptt(&x);
        insert_Tail(&L, x);
    }
    do {
        printf("\n=menu=");
        printf("\n1. Xoa phan tu dau danh sach");
        printf("\n2. Xoa phan tu sau q");
        printf("\n3. Xoa sinh vien theo ten K");
        printf("\n4. In danh sach");
        printf("\n0. Thoat");
        printf("\nNhap lua chon: ");
        scanf("%d", &chon);
        if(chon == 1) {
            del_Head(&L);
            printf("\nDanh sach sau khi xoa:\n");
            processList(L);
        }
        else if(chon == 2) {
            int ma;
            Node *q = NULL;
            printf("Nhap ma sinh vien q: ");
            scanf("%d", &ma);
            Node *pp = L.pHead;
            while(pp != NULL) {
                if(pp->infor.masv == ma) {
                    q = pp;
                    break;
                }
                pp = pp->next;
            }
            if(q == NULL)
                printf("\nKhong tim thay q");
            else
                del_After(&L, q);
            printf("\nDanh sach sau khi xoa:\n");
            processList(L);
        }
        else if(chon == 3) {
            printf("Nhap ten sinh vien can xoa: ");
            scanf(" %29[^\n]", K);
            del_K(&L, K);
            printf("\nDanh sach sau khi xoa:\n");
            processList(L);
        }
        else if(chon == 4) {
            processList(L);
        }
    } while(chon != 0);
    return 0;
}
