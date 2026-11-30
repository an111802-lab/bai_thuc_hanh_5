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
    struct tagnode *link;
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
    Node *pp = (Node *)malloc(sizeof(Node));
    pp->in4 = x;
    pp->link = NULL;
    if (emptylist(*L))
    {
        L->pHead = pp;
        L->pTail = pp;
        pp->link = pp;
    }
    else
    {
        pp->link = L->pHead;
        L->pTail->link = pp;
        L->pHead = pp;
    }
    L->spt++;
}


void insert_tail(LList *L, data x)
{
    Node *pp = (Node *)malloc(sizeof(Node));
    pp->in4 = x;
    pp->link = NULL;
    if (emptylist(*L))
    {
        L->pHead = pp;
        L->pTail = pp;
        pp->link = pp;
    }
    else
    {
        pp->link = L->pHead;
        L->pTail->link = pp;
        L->pTail = pp;
    }
    L->spt++;
}

void insert_after(LList *L, Node *q, data x)
{
    if (q == NULL)
        return;
    Node *pp = (Node *)malloc(sizeof(Node));
    pp->in4 = x;
    pp->link = q->link;
    q->link = pp;
    if (q == L->pTail)
    {
        L->pTail = pp;
        pp->link = L->pHead;
    }
    L->spt++;
}

void nhap(data *x)
{
    printf("Nhap ma sv: ");
    scanf("%d", &(x->msv));
    if (x->msv > 0)
    {
        printf("Nhap ho ten: ");
        scanf(" %[^\n]", x->hoten);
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

void processList(LList L)
{
    if (emptylist(L))
    {
        printf("Danh sach rong!\n");
        return;
    }
    Node *pp = L.pHead;
    do
    {
        in(pp->in4);
        pp = pp->link;
    } while (pp != L.pHead);
}
void tachds(LList *L1, LList *L2, LList L)
{
    initList(L1);
    initList(L2);
    if (emptylist(L))
    {
        printf("Danh sach rong!\n");
        return;
    }
    Node *pp = L.pHead;
    do
    {
        if (pp->in4.d1 < 4 || pp->in4.d2 < 4 || pp->in4.d3 < 4)
        {
            insert_head(L1, pp->in4);
        }
        else
        {
            insert_head(L2, pp->in4);
        }
        pp = pp->link;
    } while (pp != L.pHead);
}


void ghepds(LList L1, LList L2, LList *L)
{
    initList(L);
    Node *p1 = L1.pHead;
    Node *p2 = L2.pHead;

    if (L1.spt < L2.spt)
    {
        if (!emptylist(L1))
        {
            do
            {
                insert_head(L, p1->in4);
                insert_head(L, p2->in4);
                p1 = p1->link;
                p2 = p2->link;
            } while (p1 != L1.pHead);
        }
   
        do
        {
            insert_head(L, p2->in4);
            p2 = p2->link;
        } while (p2 != L2.pHead);
    }
    else
    {
        if (!emptylist(L2))
        {
            do
            {
                insert_head(L, p1->in4);
                insert_head(L, p2->in4);
                p1 = p1->link;
                p2 = p2->link;
            } while (p2 != L2.pHead);
        }
   
        if (L1.spt > L2.spt)
        {
            do
            {
                insert_head(L, p1->in4);
                p1 = p1->link;
            } while (p1 != L1.pHead);
        }
    }
}
Node *search(LList L, char name[30])
{
    if (emptylist(L))
        return NULL;
    Node *pp = L.pHead;
    do
    {
        if (strstr(pp->in4.hoten, name))
            return pp;
        pp = pp->link;
    } while (pp != L.pHead);
    return NULL;
}

void del_head(LList *L)
{
    if (emptylist(*L))
        return;
    Node *pp = L->pHead;
    if (L->pHead == L->pTail)
    {
        L->pHead = NULL;
        L->pTail = NULL;
    }
    else
    {
        L->pTail->link = pp->link;
        L->pHead = pp->link;
    }
    free(pp);
    L->spt--;
}

void del_after(LList *L, Node *q)
{
    if (q == NULL || L->pHead == L->pTail)
        return;
    Node *pp = q->link;
    if (pp == L->pTail)
    {
        L->pTail = q;
    }
    q->link = pp->link;
    free(pp);
    L->spt--;
}

void del_ten(LList *L, char ten[30])
{
    if (emptylist(*L))
        return;
    Node *pp = L->pHead;
    Node *q = NULL;
    do
    {
        if (strstr(pp->in4.hoten, ten))
            break;
        q = pp;
        pp = pp->link;
    } while (pp != L->pHead);

    if (q != NULL && pp == L->pHead)
    {
        printf("Khong tim thay sinh vien can xoa!\n");
        return;
    }
    if (pp == L->pHead)
        del_head(L);
    else
        del_after(L, q);
}

int main()
{
    LList L, L1, L2, L_ghep;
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
        printf("\nChuong trinh lam viec voi DSLK vong SV\n");
        printf("\n1: Them nut vao dau danh sach");
        printf("\n2: Them nut vao cuoi danh sach");
        printf("\n3: Them nut vao sau mot nut khac trong danh sach");
        printf("\n4: Xoa nut theo ten");
        printf("\n5: Tim theo ten");
        printf("\n6: Sua thong tin");
        printf("\n7: Tach danh sach (Truot / Dat)");
        printf("\n8: Ghep 2 danh sach da tach");
        printf("\n9: Duyet ds");
        printf("\n0: Thoat");
        printf("\nMoi ban chon: ");
        int chon;
        scanf("%d", &chon);

        switch (chon)
        {
        case 1:
            printf("Nhap thong tin sv can them:\n");
            nhap(&x);
            if (x.msv > 0)
                insert_head(&L, x);
            break;
        case 2:
            printf("Nhap thong tin sv can them:\n");
            nhap(&x);
            if (x.msv > 0)
                insert_tail(&L, x);
            break;
        case 3:
            printf("Nhap ten sv dung truoc: ");
            scanf(" %[^\n]", name);
            q = search(L, name);
            if (q == NULL)
            {
                printf("Khong tim thay sv nay trong danh sach!\n");
            }
            else
            {
                printf("Nhap thong tin sv can them:\n");
                nhap(&x);
                if (x.msv > 0)
                    insert_after(&L, q, x);
            }
            break;
        case 4:
            printf("Ban muon xoa ai: ");
            scanf(" %[^\n]", name);
            del_ten(&L, name);
            break;
        case 5:
            printf("Ban muon tim ai: ");
            scanf(" %[^\n]", name);
            kq = search(L, name);
            if (kq == NULL)
                printf("Khong co nguoi can tim!\n");
            else
                in(kq->in4);
            break;
        case 6:
            printf("Ban muon sua ai: ");
            scanf(" %[^\n]", name);
            kq = search(L, name);
            if (kq == NULL)
            {
                printf("Khong co nguoi can sua!\n");
            }
            else
            {
                printf("Nhap thong tin sv moi:\n");
                nhap(&x);
                kq->in4 = x;
            }
            break;
        case 7:
            tachds(&L1, &L2, L);
            printf("\n--- Danh sach SV truot mon (L1) ---\n");
            processList(L1);
            printf("\n--- Danh sach SV dat mon (L2) ---\n");
            processList(L2);
            break;
        case 8:
            ghepds(L1, L2, &L_ghep);
            printf("\n--- Danh sach sau khi ghep xen ke ---\n");
            processList(L_ghep);
            break;
        case 9:
            processList(L);
            break;
        case 0:
            printf("Bye bye\n");
            kt = 1;
            break;
        }
    } while (kt == 0);

    return 0;
}