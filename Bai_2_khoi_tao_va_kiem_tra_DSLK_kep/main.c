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
int main()
{
    DList L;
    initList(&L);
    if(emptyList(L))
        printf("Danh sach rong");
    else
        printf("Danh sach khong rong");
    return 0;
}
