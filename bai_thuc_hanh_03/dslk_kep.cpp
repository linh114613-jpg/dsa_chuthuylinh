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
    struct tagNode* next, * prev;
} Node;
typedef struct {
    Node* pHead;
    Node* pTail;
    int spt;
} DList;

/////////////////////////////////////
void initList(DList* L) {
    L->pHead = NULL;
    L->pTail = NULL;
    L->spt = 0;
}

/////////////////////////////////////
int emptyList(DList L) {
    return (L.spt == 0);
}

/////////////////////////////////////
// 1. Chèn phần tử vào đầu danh sách kép
void insert_Head(DList* L, Data x) {
    Node* pp = (Node*)malloc(sizeof(Node));
    pp->infor = x;
    pp->next = NULL;
    pp->prev = NULL;
    if (emptyList(*L)) {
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

/////////////////////////////////////
// 2. Chèn phần tử vào cuối danh sách kép
void insert_Tail(DList* L, Data x) {
    Node* pp = (Node*)malloc(sizeof(Node));
    pp->infor = x;
    pp->next = NULL;
    pp->prev = NULL;
    if (emptyList(*L)) {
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

/////////////////////////////////////
// Tìm kiếm phần tử theo mã SV
Node* searchNode(DList L, int maSV) {
    Node* pp = L.pHead;
    while (pp != NULL) {
        if (pp->infor.masv == maSV)
            return pp;
        pp = pp->next;
    }
    return NULL;
}

/////////////////////////////////////
// 3. Chèn phần tử vào sau phần tử q trong danh sách kép
void insert_After(DList* L, Node* q, Data x) {
    if (q == NULL) return;
    Node* pp = (Node*)malloc(sizeof(Node));
    pp->infor = x;
    pp->next = q->next;
    if (q->next != NULL) {
        q->next->prev = pp;
    }
    q->next = pp;
    pp->prev = q;

    if (q == L->pTail) {
        L->pTail = pp;
    }
    L->spt++;
}

/////////////////////////////////////
// 4. Chèn tăng dần theo mã SV
void chen_tang(DList* L, Data x) {
    Node* pp = L->pHead;
    while (pp != NULL && pp->infor.masv < x.masv) {
        pp = pp->next;
    }
    if (pp == L->pHead) {
        insert_Head(L, x);
    }
    else if (pp == NULL) {
        insert_Tail(L, x);
    }
    else {
        insert_After(L, pp->prev, x);
    }
}

/////////////////////////////////////
// 5. Xóa phần tử ở đầu danh sách kép
void del_Head(DList* L) {
    Node* pp;
    if (emptyList(*L)) return;
    else {
        pp = L->pHead;
        L->pHead = pp->next;
        if (L->pHead != NULL) {
            L->pHead->prev = NULL;
        }
        free(pp);
        L->spt--;
        if (L->pHead == NULL) {
            L->pTail = NULL;
        }
    }
}

/////////////////////////////////////
// 6. Xóa phần tử ở sau phần tử q trong danh sách kép
void del_After(DList* L, Node* q) {
    Node* pp;
    if (q == NULL) return;
    else {
        pp = q->next;
        if (pp != NULL) {
            q->next = pp->next;
            if (pp->next != NULL) {
                pp->next->prev = q;
            }
            if (pp == L->pTail) {
                L->pTail = q;
            }
            free(pp);
            L->spt--;
        }
    }
}

/////////////////////////////////////
// 7. Xóa phần tử có khóa K (theo mã SV)
void del_K(DList* L, int id) {
    Node* pp = L->pHead;
    while (pp != NULL && pp->infor.masv != id) {
        pp = pp->next;
    }
    if (pp == NULL) return;
    else {
        if (pp == L->pHead) {
            del_Head(L);
        }
        else {
            Node* q = pp->prev;
            del_After(L, q);
        }
    }
}

/////////////////////////////////////
// 8. Tách danh sách thành 2 danh sách
void tach(DList L, DList* L1, DList* L2) {
    initList(L1);
    initList(L2);
    Node* pp = L.pHead;
    while (pp != NULL) {
        if (pp->infor.d1 < 5.0) {
            insert_Head(L1, pp->infor);
        }
        else {
            insert_Head(L2, pp->infor);
        }
        pp = pp->next;
    }
}

///////////////////////////////////////
void nhap(Data* x) {
    printf("Nhap ma sv (<=0 de huy): ");
    scanf("%d", &(x->masv));
    if (x->masv > 0) {
        printf("Nhap ho ten: ");
        scanf(" %[^\n]", x->hoten);
        printf("Nhap diem mon 1: ");
        scanf("%f", &(x->d1));
        printf("Nhap diem mon 2: ");
        scanf("%f", &(x->d2));
        printf("Nhap diem mon 3: ");
        scanf("%f", &(x->d3));
    }
}

void in(Data x) {
    printf("Ten: %-15s | Ma: %-5d | Diem: %.2f - %.2f - %.2f\n",
        x.hoten, x.masv, x.d1, x.d2, x.d3);
}

// 9. Duyệt danh sách kép từ đầu về cuối
void processList(DList L) {
    Node* pp = L.pHead;
    if (pp == NULL) {
        printf("Danh sach dang trong!\n");
        return;
    }
    while (pp != NULL) {
        in(pp->infor);
        pp = pp->next;
    }
}

/////////////////////////////////////////
int main() {
    DList L;
    int kt = 0;
    Data x;
    initList(&L);

    do {
        printf("\n========= MENU DSLK KEP SINH VIEN =========");
        printf("\n1: Them nut vao dau danh sach");
        printf("\n2: Them nut vao cuoi danh sach");
        printf("\n3: Them nut vao sau mot nut khac");
        printf("\n4: Chen tang (them SV vao vi tri sap xep theo Ma SV)");
        printf("\n5: Xoa phan tu o dau danh sach");
        printf("\n6: Xoa phan tu phia sau mot Ma SV");
        printf("\n7: Xoa phan tu co Ma SV (Khoa K)");
        printf("\n8: Tach danh sach (Theo diem mon 1 < 5.0)");
        printf("\n9: Duyet ds (In danh sach)");
        printf("\n0: Thoat");
        printf("\n===========================================");
        printf("\nMoi ban chon: ");
        int chon;
        scanf("%d", &chon);

        switch (chon) {
        case 1:
            printf("\n--- Them SV vao DAU ---\n");
            nhap(&x);
            if (x.masv > 0) insert_Head(&L, x);
            break;

        case 2:
            printf("\n--- Them SV vao CUOI ---\n");
            nhap(&x);
            if (x.masv > 0) insert_Tail(&L, x);
            break;

        case 3: {
            int maSV;
            printf("\nNhap Ma SV cua sinh vien ban muon them vao SAU: ");
            scanf("%d", &maSV);
            Node* q = searchNode(L, maSV);
            if (q != NULL) {
                printf("--- Nhap thong tin SV moi ---\n");
                nhap(&x);
                if (x.masv > 0) insert_After(&L, q, x);
            }
            else {
                printf("Khong tim thay sinh vien co Ma SV: %d\n", maSV);
            }
            break;
        }

        case 4:
            printf("\n--- Chen them SV (Sap xep theo Ma SV tang dan) ---\n");
            nhap(&x);
            if (x.masv > 0) chen_tang(&L, x);
            break;

        case 5:
            del_Head(&L);
            printf("\nDa xoa sinh vien o dau danh sach.\n");
            break;

        case 6: {
            int maSVSearch;
            printf("\nNhap Ma SV ma ban muon xoa sinh vien dung NGAY SAU no: ");
            scanf("%d", &maSVSearch);
            Node* q_del = searchNode(L, maSVSearch);
            if (q_del != NULL) {
                if (q_del->next == NULL) {
                    printf("Day da la sinh vien cuoi cung, khong co phan tu phia sau de xoa.\n");
                }
                else {
                    del_After(&L, q_del);
                    printf("Da xoa thanh cong.\n");
                }
            }
            else {
                printf("Khong tim thay Ma SV nay.\n");
            }
            break;
        }

        case 7: {
            int maSVDel;
            printf("\nNhap Ma SV can xoa: ");
            scanf("%d", &maSVDel);
            del_K(&L, maSVDel);
            printf("Da thuc thi lenh xoa.\n");
            break;
        }

        case 8: {
            DList L1, L2;
            tach(L, &L1, &L2);
            printf("\n--- Danh sach L1 (Diem mon 1 < 5.0) ---\n");
            processList(L1);
            printf("\n--- Danh sach L2 (Diem mon 1 >= 5.0) ---\n");
            processList(L2);
            while (L1.pHead != NULL) del_Head(&L1);
            while (L2.pHead != NULL) del_Head(&L2);
            break;
        }

        case 9:
            printf("\n--- DANH SACH SINH VIEN HIEN TAI ---\n");
            processList(L);
            break;

        case 0:
            printf("Bye bye!\n");
            while (L.pHead != NULL) {
                del_Head(&L);
            }
            kt = 1;
            break;

        default:
            printf("Lua chon khong hop le!\n");
            break;
        }
    } while (kt == 0);

    return 0;
}
