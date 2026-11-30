#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct
{
    char hoten[30];
    int msv;
    double d1, d2, d3;
} data;
typedef struct tagnode
{
    data in4;
    struct tagnode *prev;
    struct tagnode *next;
} Node;
typedef struct
{
    Node *pHead;
    Node *pTail;
    int spt;
} LList;
void initList(LList *L)
{
    L->pHead = NULL;
    L->pTail = NULL;
    L->spt = 0;
}
int emptylist(LList L)
{
    return (L.spt == 0);
}
void insert_head(LList *L, data x)
{
    Node *pp;
    pp = (Node *)malloc(sizeof(Node));
    pp->prev = NULL;
    pp->next = NULL;
    pp->in4 = x;
    if (emptylist(*L))
    {
        L->pHead = pp;
        L->pTail = pp;
    }
    else
    {
        pp->next = L->pHead;
        L->pHead->prev = pp;
        L->pHead = pp;
    }
    L->spt++;
}
void insert_tail(LList *L, data x)
{
    Node *pp;
    pp = (Node *)malloc(sizeof(Node));
    pp->prev = NULL;
    pp->next = NULL;
    pp->in4 = x;
    if (emptylist(*L))
    {
        L->pHead = pp;
        L->pTail = pp;
    }
    else
    {
        L->pTail->next = pp;
        pp->prev = L->pTail;
        L->pTail = pp;
    }
    L->spt++;
}
void insert_after(LList *L, Node *q, data x)
{
    Node *pp;
    if (q == NULL)
        return;
    else
    {
        pp = (Node *)malloc(sizeof(Node));
        pp->in4 = x;
        pp->next = q->next;
        pp->prev = q;
        if (q->next != NULL)
            q->next->prev = pp;
        else
            L->pTail = pp;
        q->next = pp;
        L->spt++;
    }
}
void nhap(data *x)
{
    printf("Nhap ma sv: ");
    scanf("%d", &(x->msv));
    if (x->msv > 0)
    {
        printf("Nhap ho ten: ");
        scanf("%s", (x->hoten));
        printf("Nhap diem mon 1: ");
        scanf("%lf", &(x->d1));
        printf("Nhap diem mon 2: ");
        scanf("%lf", &(x->d2));
        printf("Nhap diem mon 3: ");
        scanf("%lf", &(x->d3));
    }
}

void in(data x)
{
    printf("Ten: %s, Ma: %d, Diem 1: %.2f, Diem 2: %.2f, Diem 3: %.2f\n",
           x.hoten, x.msv, x.d1, x.d2, x.d3);
}
void processListprev(LList L)
{
    Node *pp = L.pTail;
    while (pp != NULL)
    {
        in(pp->in4);
        pp = pp->prev;
    }
}
void processListnext(LList L)
{
    Node *pp = L.pHead;
    while (pp != NULL)
    {
        in(pp->in4);
        pp = pp->next;
    }
}
void tachds(LList *L1, LList *L2, LList L)
{
    initList(L1);
    initList(L2);
    Node *pp = L.pHead;
    while (pp != NULL)
    {
        if (pp->in4.d1 < 4 || pp->in4.d2 < 4 || pp->in4.d3 < 4)
        {
            insert_head(L1, pp->in4);
        }
        else
        {
            insert_head(L2, pp->in4);
        }
        pp = pp->next;
    }
}

void ghepds(LList L1, LList L2, LList *L)
{
    initList(L);
    Node *p1 = L1.pHead;
    Node *p2 = L2.pHead;

    if (L1.spt < L2.spt)
    {
        while (p1 != NULL)
        {
            insert_head(L, p1->in4);
            insert_head(L, p2->in4);
            p1 = p1->next;
            p2 = p2->next;
        }
        while (p2 != NULL)
        {
            insert_head(L, p2->in4);
            p2 = p2->next;
        }
    }
    else
    {
        while (p2 != NULL)
        {
            insert_head(L, p1->in4);
            insert_head(L, p2->in4);
            p1 = p1->next;
            p2 = p2->next;
        }
        while (p1 != NULL)
        {
            insert_head(L, p1->in4);
            p1 = p1->next;
        }
    }
}
Node *search(LList L, char name[30])
{
    Node *pp;
    pp = L.pHead;
    while (pp != NULL && !strstr(pp->in4.hoten, name))
    {
        pp = pp->next;
    }
    return pp;
}
void del_head(LList *L)
{
    Node *pp;
    if (emptylist(*L))
        return;
    else
    {
        pp = L->pHead;
        L->pHead = pp->next;
        if (L->pHead == NULL)
            L->pTail = NULL;
        else
            L->pHead->prev = NULL;
        free(pp);
        L->spt--;
    }
}
void del_tail(LList *L)
{
    Node *pp;
    if (emptylist(*L))
        return;
    else
    {
        pp = L->pTail;
        L->pTail = pp->prev;
        if (L->pTail == NULL)
            L->pHead = NULL;
        else
            L->pTail->next = NULL;
        free(pp);
        L->spt--;
    }
}
void del_after(LList *L, Node *q)
{
    Node *pp;
    if (q == NULL || q->next == NULL)
        return;
    else
    {
        pp = q->next;
        if (pp == L->pTail)
            L->pTail = q;
        else
            pp->next->prev = q;
        q->next = pp->next;
        free(pp);
        L->spt--;
    }
}
void del_ten(LList *L, char ten[30])
{
    Node *pp = search(*L, ten);
    if (pp == NULL)
        return;
    else
    {
        if (pp == L->pHead)
            del_head(L);
        else if (pp == L->pTail)
            del_tail(L);
        else
        {
            pp->prev->next = pp->next;
            pp->next->prev = pp->prev;
            free(pp);
            L->spt--;
        }
    }
}

int main()
{
    LList L,L1,L2,L_ghep;
    int kt = 0;
    data x;
    char name[30];
    Node *kq, *q;
    initList(&L);
    initList(&L1);
    initList(&L2);
    initList(&L_ghep);
    do
    {
        printf("\nChuong trinh lam viec voi DSLK kep SV\n");
        printf("\n1: Them nut vao dau danh sach");
        printf("\n2: Them nut vao cuoi danh sach");
        printf("\n3: Them nut vao sau mot nut khac trong danh sach");
        printf("\n4: Xoa nut theo ten");
        printf("\n5: Tim theo ten");
        printf("\n6: Sua thong tin");
        printf("\n7: Tach danh sach (Truot / Dat)");
        printf("\n8: Ghep 2 danh sach da tach");
        printf("\n9: Duyet ds next");
        printf("\n10: Duyet ds prev");
        printf("\n0: Thoat");
        printf("\nMoi ban chon: ");
        int chon;
        scanf("%d", &chon);
        switch (chon)
        {
        case 1:
            printf("Nhap so thong tin sv can them\n");
            nhap(&x);
            if (x.msv > 0)
                insert_head(&L, x);
            break;
        case 2:
            printf("Nhap so thong tin sv can them\n");
            nhap(&x);
            if (x.msv > 0)
                insert_tail(&L, x);
            break;
        case 3:
            printf("Ban muon them sau ai: ");
            scanf("%s", name);
            q = search(L, name);
            if (q == NULL)
            {
                printf("Khong tim thay sv nay\n");
            }
            else
            {
                printf("Nhap so thong tin sv can them\n");
                nhap(&x);
                if (x.msv > 0)
                    insert_after(&L, q, x);
            }
            break;
        case 5:
            printf("Ban muon tim ai: ");
            scanf("%s", name);
            kq = search(L, name);
            if (kq == NULL)
            {
                printf("Khong co nguoi can tim");
            }
            else
                in(kq->in4);
            break;
        case 4:
            printf("Ban muon xoa ai: ");
            scanf("%s", name);
            del_ten(&L, name);
            break;
        case 6:
            printf("Ban muon sua ai: ");
            scanf("%s", name);
            kq = search(L, name);
            if (kq == NULL)
            {
                printf("Khong co nguoi can sua");
            }
            else
            {
                printf("Nhap so thong tin sv can them\n");
                nhap(&x);
                kq->in4 = x;
            }
            break;
        case 7:
            tachds(&L1, &L2, L);
            printf("\n--- Danh sach SV truot mon (L1) ---\n");
            processListnext(L1);
            printf("\n--- Danh sach SV dat mon (L2) ---\n");
            processListnext(L2);
            break;
        case 8:
            ghepds(L1, L2, &L_ghep);
            printf("\n--- Danh sach sau khi ghep lai ---\n");
            processListnext(L_ghep);
            break;
        case 9:
            processListnext(L);
            break;
        case 10:
            processListprev(L);
            break;
        case 0:
            printf("Bye bye\n");
            kt = 1;
        }
    } while (kt == 0);
}