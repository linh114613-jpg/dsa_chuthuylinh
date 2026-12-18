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
    struct tagNode *link;
} Node;

typedef struct {
    Node *pHead;  
    Node *pTail;
    int spt;
} LList;

/////////////////////////////////////
void initList(LList *L) {
    L->pHead = NULL;
    L->pTail = NULL;
    L->spt = 0;
}

/////////////////////////////////////
int emptyList(LList L) {
    return (L.spt == 0); 
}

/////////////////////////////////////
// 1. Thêm vào d?u
void insert_Head(LList *L, Data x) {
    Node *pp = (Node*) malloc(sizeof(Node));
    pp->infor = x;
    pp->link = NULL;
    if(emptyList(*L)) {
        L->pHead = pp;
        L->pTail = pp;
    } else {
        pp->link = L->pHead;
        L->pHead = pp;
    }
    L->spt++;
}

/////////////////////////////////////
// 2. Thêm vào cu?i
void insert_Tail(LList *L, Data x) {
    Node *pp = (Node*) malloc(sizeof(Node));
    pp->infor = x;
    pp->link = NULL;
    if(emptyList(*L)) {
        L->pHead = pp;
        L->pTail = pp;
    } else {
        L->pTail->link = pp;
        L->pTail = pp;
    }
    L->spt++;
}

/////////////////////////////////////
// Tìm ki?m ph?n t? (H? tr? ch?c nang 3 và 6)
Node* searchNode(LList L, int maSV) {
    Node *pp = L.pHead;
    while(pp != NULL) {
        if(pp->infor.masv == maSV)
            return pp;
        pp = pp->link;
    }
    return NULL;
}

/////////////////////////////////////
// 3. Thêm vào sau ph?n t? q
void insert_After(LList *L, Node *q, Data x) {
    if(q == NULL) return;
    Node *pp = (Node*) malloc(sizeof(Node));
    pp->infor = x;
    pp->link = q->link;
    q->link = pp;
    if(L->pTail == q) {
        L->pTail = pp;
    }
    L->spt++;
}

/////////////////////////////////////
// 4. Chèn tang d?n theo mã SV 
void chen_tang(LList *L, Data x) {
    Node *pp = L->pHead, *q = NULL;
    while (pp != NULL && pp->infor.masv < x.masv) {
        q = pp;
        pp = pp->link;
    }
    if (pp == L->pHead) {
        insert_Head(L, x);
    } else {
        insert_After(L, q, x);
    }
}

/////////////////////////////////////
// 5. Xóa ph?n t? ? d?u
void del_Head(LList *L) {
    Node *pp;
    if (emptyList(*L)) return;
    else {
        pp = L->pHead;
        L->pHead = pp->link;
        free(pp);
        L->spt--;
        if(L->pHead == NULL) 
            L->pTail = NULL;
    }
}

/////////////////////////////////////
// 6. Xóa ph?n t? sau nút q
void del_After(LList *L, Node *q) {
    Node *pp;
    if (q == NULL) return;
    else {
        pp = q->link;
        if(pp != NULL) {
            if (pp == L->pTail) {
                L->pTail = q;
            }
            q->link = pp->link;
            free(pp);
            L->spt--;
        }
    }
}

/////////////////////////////////////
// 7. Xóa ph?n t? có khóa K (theo mã SV)
void del_K(LList *L, int id) {
    Node *pp = L->pHead, *q = NULL;
    while (pp != NULL && pp->infor.masv != id) {
        q = pp;
        pp = pp->link;
    }
    if (pp == NULL) return;
    else {
        if (pp == L->pHead) {
            del_Head(L);
        } else {
            del_After(L, q);
        }
    }
}

/////////////////////////////////////
// 8. Tách danh sách thành 2 danh sách
void tach(LList L, LList *L1, LList *L2) {
    initList(L1);
    initList(L2);
    Node *pp = L.pHead;
    while (pp != NULL) {
        if (pp->infor.d1 < 5.0) {
            insert_Head(L1, pp->infor);
        } else {
            insert_Head(L2, pp->infor);
        }
        pp = pp->link;
    }
}

///////////////////////////////////////
void nhap(Data *x){
    printf("Nhap ma sv (<=0 de huy): ");
    scanf("%d", &(x->masv));
    if(x->masv > 0){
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

void in(Data x){
    printf("Ten: %-15s | Ma: %-5d | Diem: %.2f - %.2f - %.2f\n", 
            x.hoten, x.masv, x.d1, x.d2, x.d3);
}

// 9. Duy?t danh sách
void processList(LList L){
    Node *pp = L.pHead;
    if(pp == NULL) {
        printf("Danh sach dang trong!\n");
        return;
    }
    while( pp != NULL ){
        in(pp->infor); 
        pp = pp->link;
    }
}

void SelectionSort(LList L){
	Node *vtmin;
	Node *i, *j;
	for(i = L.pHead; i->link != NULL; i= i->link){
		vtmin = i;
		for(j = i->link; j != NULL; j= j->link){
			if(j->infor.masv < vtmin -> infor.masv)
				vtmin = j;
		}
		if(vtmin != i){
			Data tg = vtmin->infor;
			vtmin->infor = i->infor;
			i->infor= tg;
		}
	}
	
}

/////////////////////////////////////////
int main(){
    LList L;
    int kt = 0;
    Data x;
    initList(&L); 
    
    do {
        printf("\n========= MENU DSLK DON SINH VIEN =========");
        printf("\n1: Them nut vao dau danh sach");
        printf("\n2: Them nut vao cuoi danh sach");
        printf("\n3: Them nut vao sau mot nut khac");
        printf("\n4: Chen tang (them SV vao vi tri sap xep theo Ma SV)");
        printf("\n5: Xoa phan tu o dau danh sach");
        printf("\n6: Xoa phan tu phia sau mot Ma SV");
        printf("\n7: Xoa phan tu co Ma SV (Khoa K)");
        printf("\n8: Tach danh sach (Theo diem mon 1 < 5.0)");
        printf("\n9: Duyet ds (In danh sach)");
        printf("\n10: Sap xep ds(Theo masv)");
        printf("\n0: Thoat");
        printf("\n===========================================");
        printf("\nMoi ban chon: ");
        int chon;
        scanf("%d", &chon);
        
        switch(chon) {
            case 1: 
                printf("\n--- Them SV vao DAU ---\n");
                nhap(&x);
                if(x.masv > 0) insert_Head(&L, x);
                break;
                
            case 2: 
                printf("\n--- Them SV vao CUOI ---\n");
                nhap(&x);
                if(x.masv > 0) insert_Tail(&L, x);
                break;
                
            case 3: {
                int maSV;
                printf("\nNhap Ma SV cua sinh vien ban muon them vao SAU: ");
                scanf("%d", &maSV);
                Node *q = searchNode(L, maSV);
                if(q != NULL) {
                    printf("--- Nhap thong tin SV moi ---\n");
                    nhap(&x);
                    if(x.masv > 0) insert_After(&L, q, x);
                } else {
                    printf("Khong tim thay sinh vien co Ma SV: %d\n", maSV);
                }
                break;
            }
                
            case 4:
                printf("\n--- Chen them SV (Sap xep theo Ma SV tang dan) ---\n");
                nhap(&x);
                if(x.masv > 0) chen_tang(&L, x);
                break;
                
            case 5:
                del_Head(&L);
                printf("\nDa xoa sinh vien o dau danh sach.\n");
                break;
                
            case 6: {
                int maSVSearch;
                printf("\nNhap Ma SV ma ban muon xoa sinh vien dung NGAY SAU no: ");
                scanf("%d", &maSVSearch);
                Node *q_del = searchNode(L, maSVSearch);
                if(q_del != NULL) {
                    if (q_del->link == NULL) {
                        printf("Day da la sinh vien cuoi cung, khong co phan tu phia sau de xoa.\n");
                    } else {
                        del_After(&L, q_del);
                        printf("Da xoa thanh cong.\n");
                    }
                } else {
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
                LList L1, L2;
                tach(L, &L1, &L2);
                printf("\n--- Danh sach L1 (Diem mon 1 < 5.0) ---\n");
                processList(L1);
                printf("\n--- Danh sach L2 (Diem mon 1 >= 5.0) ---\n");
                processList(L2);
                while(L1.pHead != NULL) del_Head(&L1);
                while(L2.pHead != NULL) del_Head(&L2);
                break;
            }
                
            case 9: 
                printf("\n--- DANH SACH SINH VIEN HIEN TAI ---\n");
                processList(L);
                break;
				
			case 10:
                SelectionSort(L);
                break;
                
            case 0: 
                printf("Bye bye!\n");
                while(L.pHead != NULL) {
                    del_Head(&L);
                }
                kt = 1;
                break;
                
            default:
                printf("Lua chon khong hop le!\n");
                break;
        }
    } while(kt == 0); 
    
    return 0;
}
