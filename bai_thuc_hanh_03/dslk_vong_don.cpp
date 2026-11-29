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
    struct tagNode* link;
} Node;

typedef struct {
    Node* pHead;
    Node* pTail;
    int spt;
} CLList;

/////////////////////////////////////
void initList(CLList* L) {
    L->pHead = NULL;
    L->pTail = NULL;
    L->spt = 0;
}

/////////////////////////////////////
int emptyList(CLList L) {
    return (L.spt == 0);
}

/////////////////////////////////////
// 1. Thêm vào đầu danh sách vòng đơn (theo đúng code slide)
void insert_Head(CLList* L, Data x) {
    Node* pp = (Node*)malloc(sizeof(Node));
    pp->infor = x;
    if (emptyList(*L)) {
        L->pHead = pp;
        L->pTail = pp;
        pp->link = pp;
    }
    else {
        pp->link = L->pHead;
        L->pHead = pp;
        L->pTail->link = L->pHead;
    }
    L->spt++;
}

/////////////////////////////////////
// 2. Thêm vào cuối danh sách vòng đơn
void insert_Tail(CLList* L, Data x) {
    Node* pp = (Node*)malloc(sizeof(Node));
    pp->infor = x;
    if (emptyList(*L)) {
        L->pHead = pp;
        L->pTail = pp;
        pp->link = pp;
    }
    else {
        pp->link = L->pHead;
        L->pTail->link = pp;
        L->pTail = pp;
    }
    L->spt++;
}

/////////////////////////////////////
// Tìm kiếm phần tử theo mã SV
Node* searchNode(CLList L, int maSV) {
    if (emptyList(L)) return NULL;
    Node* pp = L.pHead;
    do {
        if (pp->infor.masv == maSV)
            return pp;
        pp = pp->link;
    } while (pp != L.pHead);
    return NULL;
}

/////////////////////////////////////
// 3. Thêm vào sau một nút q
void insert_After(CLList* L, Node* q, Data x) {
    if (q == NULL) return;
    Node* pp = (Node*)malloc(sizeof(Node));
    pp->infor = x;
    pp->link = q->link;
    q->link = pp;
    if (q == L->pTail) {
        L->pTail = pp;
    }
    L->spt++;
}

/////////////////////////////////////
// 4. Chèn tăng dần theo mã SV
void chen_tang(CLList* L, Data x) {
    if (emptyList(*L) || x.masv <= L->pHead->infor.masv) {
        insert_Head(L, x);
        return;
    }
    if (x.masv >= L->pTail->infor.masv) {
        insert_Tail(L, x);
        return;
    }

    Node* pp = L->pHead;
    Node* q = NULL;
    do {
        q = pp;
        pp = pp->link;
    } while (pp != L->pHead && pp->infor.masv < x.masv);

    insert_After(L, q, x);
}

/////////////////////////////////////
// 5. Xóa phần tử ở đầu danh sách vòng đơn
void del_Head(CLList* L) {
    if (emptyList(*L)) return;
    Node* pp = L->pHead;

    if (L->pHead == L->pTail) {
        L->pHead = NULL;
        L->pTail = NULL;
    }
    else {
        L->pHead = pp->link;
        L->pTail->link = L->pHead;
    }
    free(pp);
    L->spt--;
}

/////////////////////////////////////
// 6. Xóa phần tử ở sau nút q
void del_After(CLList* L, Node* q) {
    if (q == NULL || emptyList(*L)) return;
    if (L->pHead == L->pTail) return;

    Node* pp = q->link;
    if (pp == L->pHead) {
        del_Head(L);
        return;
    }

    q->link = pp->link;
    if (pp == L->pTail) {
        L->pTail = q;
    }
    free(pp);
    L->spt--;
}

/////////////////////////////////////
// 7. Xóa phần tử có khóa K (theo mã SV)
void del_K(CLList* L, int id) {
    if (emptyList(*L)) return;
    Node* pp = L->pHead;
    Node* q = L->pTail;

    do {
        if (pp->infor.masv == id) {
            if (pp == L->pHead) {
                del_Head(L);
            }
            else {
                del_After(L, q);
            }
            return;
        }
        q = pp;
        pp = pp->link;
    } while (pp != L->pHead);
}

/////////////////////////////////////
// 8. Tách danh sách thành 2 danh sách vòng
void tach(CLList L, CLList* L1, CLList* L2) {
    initList(L1);
    initList(L2);
    if (emptyList(L)) return;

    Node* pp = L.pHead;
    do {
        if (pp->infor.d1 < 5.0) {
            insert_Head(L1, pp->infor);
        }
        else {
            insert_Head(L2, pp->infor);
        }
        pp = pp->link;
    } while (pp != L.pHead);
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

// 9. Duyệt danh sách vòng đơn 
void processList(CLList L) {
    if (emptyList(L)) {
        printf("Danh sach dang trong!\n");
        return;
    }
    Node* pp = L.pHead;
    do {
        in(pp->infor);
        pp = pp->link;
    } while (pp != L.pHead);
}

/////////////////////////////////////////
int main() {
    CLList L;
    int kt = 0;
    Data x;
    initList(&L);

    do {
        printf("\n======= MENU DSLK VONG DON SINH VIEN =======");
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
        printf("\n============================================");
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
                if (L.pHead == L.pTail) {
                    printf("Danh sach chi co 1 phan tu, khong co phan tu khac de xoa.\n");
                }
                else if (q_del == L.pTail) {
                    printf("Day la nut cuoi cung (nut ngay sau no trong vong la pHead). Hay chon chuc nang 5 de xoa dau!\n");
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
            CLList L1, L2;
            tach(L, &L1, &L2);
            printf("\n--- Danh sach L1 (Diem mon 1 < 5.0) ---\n");
            processList(L1);
            printf("\n--- Danh sach L2 (Diem mon 1 >= 5.0) ---\n");
            processList(L2);
            while (!emptyList(L1)) del_Head(&L1);
            while (!emptyList(L2)) del_Head(&L2);
            break;
        }

        case 9:
            printf("\n--- DANH SACH SINH VIEN HIEN TAI ---\n");
            processList(L);
            break;

        case 0:
            printf("Bye bye!\n");
            while (!emptyList(L)) {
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
