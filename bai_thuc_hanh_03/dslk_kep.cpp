#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char hoten[30];
    int masv;
    float d1, d2, d3;
} Data;

typedef struct tagNode {
    Data infor;
    struct tagNode *next, *prev;
} Node;

typedef struct {
    Node *pHead;
    Node *pTail;
    int spt;
} LList;

//T?o danh sách r?ng
void initList(LList *L) {
    L->pHead = NULL;
    L->pTail = NULL;
    L->spt = 0;
}

int emptyList(LList L) {
    return (L.spt == 0);
}
int fullList(LList L) {
    return (L.spt == 50);
}
////gi?i phóng danh sách
//void freeList(LList *L) {
//    Node *temp;
//    while (L->pHead != NULL) {
//        temp = L->pHead;
//        L->pHead = temp->link;
//        free(temp);
//    }
//    L->pTail = NULL;
//    L->spt = 0;
//}
//
//int emptyList(LList L) {
//    return (L.spt == 0);
//}

//chèn vào d?u danh sách
void insert_Head(LList *L, Data x) {
    Node *pp; 
	pp = (Node*) malloc(sizeof(Node));
    pp->infor = x;
    pp->next = NULL;
    pp->prev = NULL;
    if(emptyList(*L)){
        L->pHead = pp;
        L->pTail = pp;
    } else {
    	L->pHead->prev = pp;
        pp->next = L->pHead;
        
    }
    L->spt++;
}

//chèn vào cu?i danh sách
void insert_Tail(LList *L, Data x) {
    Node *pp;
	pp = (Node *)malloc(sizeof(Node));
    pp->infor = x;
    pp->next = NULL;
    pp->prev = NULL;
    if (emptyList(*L)) {
        L->pHead = pp;
        L->pTail = pp;
    } else {
        L->pTail->next = pp;
        pp->prev=L->pTail;
        L->pTail = pp;
    }
    L->spt++;
}

////tìm ki?m theo (msv)
//Node *searchNode(LList L, int masv) {
//    Node *pp = L.pHead;
//    while (pp != NULL) {
//        if (pp->infor.masv == masv) return pp;
//        pp = pp->link;
//    }
//    return NULL;
//}
//
////chèn vào sau v? trí mu?n chèn
//void insert_After(LList *L, Node *q, Data x) {
//    if (q == NULL) return;
//    Node *pp = (Node *)malloc(sizeof(Node));
//    if (pp == NULL) return;
//    pp->infor = x;
//    pp->link = q->link;
//    q->link = pp;              /* sua: truoc day la "==" */
//    if (L->pTail == q) L->pTail = pp;
//    L->spt++;
//}
//hàm nh?p
void nhap(Data *x) {
    printf("Nhap ma sv: ");
    scanf("%d", &(x->masv));
    if (x->masv > 0) {
        printf("Nhap ho ten sinh vien: ");
        scanf(" %29[^\n]", x->hoten);
        printf("Nhap diem mon 1: ");
        scanf("%f", &(x->d1));
        printf("Nhap diem mon 2: ");
        scanf("%f", &(x->d2));
        printf("Nhap diem mon 3: ");
        scanf("%f", &(x->d3));
    }
}
//hàm in
void in(Data x) {
    printf("Ten: %s, Ma: %d, Diem 1: %.2f, Diem 2: %.2f, Diem 3: %.2f\n",
           x.hoten, x.masv, x.d1, x.d2, x.d3);
}
//
void processListXuoi(LList L) {
    Node *pp = L.pHead;
    while (pp != NULL) {
        in(pp->infor);
        pp = pp->next;
    }
}

void processListNguoc(LList L) {
    Node *pp = L.pTail;
    while (pp != NULL) {
        in(pp->infor);
        pp = pp->prev;
    }
}

////chèn tang
//void chen_tang(LList *L, Data x) {
//    Node *pp = L->pHead, *q = NULL;
//    while (pp != NULL && pp->infor.masv < x.masv) {
//        q = pp;
//        pp = pp->link;
//    }
//    if (q == NULL) insert_Head(L, x);
//    else insert_After(L, q, x);
//}
//
////tách sinh viên theo di?m
//void tach(LList L, LList *L1, LList *L2) {
//    initList(L1);
//    initList(L2);
//    Node *pp = L.pHead;
//    while (pp != NULL) {
//        if (pp->infor.d1 < 4 || pp->infor.d2 < 4 || pp->infor.d3 < 4)
//            insert_Tail(L1, pp->infor);
//        else
//            insert_Tail(L2, pp->infor);
//        pp = pp->link;
//    }
//}
//
////ghép danh sách
//void ghep(LList L1, LList L2, LList *L) {
//    initList(L);
//    Node *p1 = L1.pHead;
//    Node *p2 = L2.pHead;
//    while (p1 != NULL && p2 != NULL) {
//        insert_Tail(L, p1->infor);
//        insert_Tail(L, p2->infor);
//        p1 = p1->link;
//        p2 = p2->link;
//    }
//    while (p1 != NULL) {
//        insert_Tail(L, p1->infor);
//        p1 = p1->link;
//    }
//    while (p2 != NULL) {
//        insert_Tail(L, p2->infor);
//        p2 = p2->link;
//    }
//}
//
////xoá ph?n t? ? d?u ds
//void del_Head(LList *L) {
//    if (emptyList(*L)) return;
//    Node *pp = L->pHead;
//    L->pHead = pp->link;
//    free(pp);
//    L->spt--;
//    if (L->pHead == NULL) L->pTail = NULL;
//}
//
////xoá ph?n t? ? sau 1 ph?n t? trong ds
//void del_After(LList *L, Node *q) {
//    if (q == NULL || q->link == NULL) return;
//    Node *pp = q->link;
//    q->link = pp->link;
//    if (pp == L->pTail) L->pTail = q;
//    free(pp);
//    L->spt--;
//}
//
////xoá theo msv
//int del_K(LList *L, int msv) {
//    Node *pp = L->pHead, *q = NULL;
//    while (pp != NULL && pp->infor.masv != msv) {
//        q = pp;
//        pp = pp->link;
//    }
//    if (pp == NULL) return 0;
//    if (q == NULL) del_Head(L);
//    else del_After(L, q);
//    return 1;
//}
//
////s?p x?p tang d?n theo msv
//void SapXep(LList *L) {
//    Node *i, *j;
//    for (i = L->pHead; i != NULL; i = i->link)
//        for (j = i->link; j != NULL; j = j->link)
//            if (i->infor.masv > j->infor.masv) {
//                Data t = i->infor;
//                i->infor = j->infor;
//                j->infor = t;
//            }
//}

int main() {
    LList L;
	int kt = 0;
	Data x;
	initList(&L); //tao ra 1 ds rong
    do {
        printf("\nChuong trinh lam viec voi DSLK don SV\n");
        printf("\n1 : Them nut vao dau danh sach");
        printf("\n2 : Them nut vao cuoi danh sach");
//        printf("\n3 : Them nut vao sau mot nut khac");
//        printf("\n4 : Them nut vao ds da sap tang (theo ma sv)");
//        printf("\n5 : Tach danh sach");
//        printf("\n6 : Tach roi ghep xen ke L1, L2 thanh ds moi");
//        printf("\n7 : Xoa nut dau danh sach");
//        printf("\n8 : Xoa nut sau mot nut khac");
        printf("\n9 : Duyet dau danh sach");
        printf("\n10 : Duyet cuoi danh sach");
//        printf("\n10: Xoa sinh vien theo ma sv");
//        printf("\n11: Tim kiem sinh vien theo ma sv");
//        printf("\n12: Sap xep danh sach tang theo ma sv");
        printf("\n0 : Thoat");
        printf("\nMoi ban chon: ");
        
        int chon, msv;
	    scanf("%d", &chon);
	   
	    
        switch (chon) {
        case 1:
            printf("Nhap thong tin sv can them vao dau danh sach:\n");
            nhap(&x);
            if (x.masv > 0) insert_Head(&L, x);
            break;

        case 2:
            printf("Nhap thong tin sv can them vao cuoi danh sach:\n");
            nhap(&x);
            if (x.masv > 0) insert_Tail(&L, x);
            break;

//        case 3: {
//            if (emptyList(L)) {
//                printf("Danh sach dang trong\n");
//                break;
//            }
//            printf("Nhap msv ban muon them vao sau: ");
//            scanf("%d", &msv);
//            Node *q = searchNode(L, msv);
//            if (q != NULL) {
//                printf("Nhap thong tin sinh vien muon them:\n");
//                nhap(&x);
//                if (x.masv > 0) insert_After(&L, q, x);
//            } else {
//                printf("Khong tim thay sinh vien co ma %d.\n", msv);
//            }
//            break;
//        }
//
//        case 4:
//            printf("Nhap thong tin sinh vien duoc them vao:\n");
//            nhap(&x);
//            if (x.masv > 0) chen_tang(&L, x);
//            break;
//
//        case 5: {
//            LList L1, L2;
//            tach(L, &L1, &L2);
//            printf("L1 (co it nhat 1 mon < 4): %d sv\n", L1.spt);
//            processList(L1);
//            printf("L2 (tat ca cac mon >= 4): %d sv\n", L2.spt);
//            processList(L2);
//            freeList(&L1);
//            freeList(&L2);
//            break;
//        }
//
//        case 6: {
//            LList L1, L2, L3;
//            tach(L, &L1, &L2);
//            ghep(L1, L2, &L3);
//            printf("Danh sach sau khi ghep xen ke (%d sv):\n", L3.spt);
//            processList(L3);
//            freeList(&L1);
//            freeList(&L2);
//            freeList(&L3);
//            break;
//        }
//
//        case 7:
//            if (emptyList(L)) printf("Danh sach dang trong\n");
//            else {
//                del_Head(&L);
//                printf("Da xoa nut dau.\n");
//            }
//            break;
//
//        case 8: {
//            if (emptyList(L)) {
//                printf("Danh sach dang trong\n");
//                break;
//            }
//            printf("Nhap msv cua nut dung truoc nut can xoa: ");
//            scanf("%d", &msv);
//            Node *q = searchNode(L, msv);
//            if (q == NULL) 
//			printf("Khong tim thay sinh vien co ma %d.\n", msv);
//            else if (q->link == NULL) 
//			printf("Khong co nut nao sau nut nay.\n");
//            else {
//                del_After(&L, q);
//                printf("Da xoa nut sau sinh vien %d.\n", msv);
//            }
//            break;
//        }

        case 9:
            printf("Danh sach sinh vien la:\n");
            processListXuoi(L);
            break;
            
        case 10:
        	printf("Danh sach sinh vien la:\n");
            processListNguoc(L);
            break;
        

//        case 10:
//            if (emptyList(L)) {
//                printf("Danh sach dang trong\n");
//                break;
//            }
//            printf("Nhap msv can xoa: ");
//            scanf("%d", &msv);
//            if (del_K(&L, msv)) printf("Da xoa sinh vien %d.\n", msv);
//            else printf("Khong tim thay sinh vien co ma %d.\n", msv);
//            break;
//
//        case 11: {
//            printf("Nhap msv can tim: ");
//            scanf("%d", &msv);
//            Node *q = searchNode(L, msv);
//            if (q != NULL) in(q->infor);
//            else printf("Khong tim thay sinh vien co ma %d.\n", msv);
//            break;
//        }
//
//        case 12:
//            SapXep(&L);
//            printf("Da sap xep danh sach tang theo ma sv.\n");
//            break;

        case 0:
            printf("Goodbye...See you again.\n");
            kt = 1;
            break;
        }

//        default:
//            printf("Lua chon khong hop le! Vui long chon lai.\n");
//            break;
       // }
    } while (kt == 0);

//    freeList(&L);
//    return 0;
}
