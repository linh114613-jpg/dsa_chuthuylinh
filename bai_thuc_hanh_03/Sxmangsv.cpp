#include <stdio.h>
#include <string.h>
typedef struct{
	char ten[30];
	int ma;
	float d1, d2, d3;
	
}SV;

void Nhap(SV a[], int n){
	for(int i = 0; i < n; i++){
		printf("Nhap vao phan tu mang: ");
		scanf("%d%s%f%f%f", &a[i].ma, a[i].ten, &a[i].d1, &a[i].d2,&a[i].d3);
	}
}
void Xuat(SV a[], int n){
	for(int i = 0; i < n; i++){
		float dtb = (a[i].d1 + a[i].d2 + a[i].d3)/3;
		printf("%d %s %f % f %f %f\n", a[i].ma, a[i].ten, a[i].d1, a[i].d2, a[i].d3,dtb);
	}
}
void Swap(SV &a, SV &b){
	SV temp = a;
	a = b;
	b = temp;
}
void SelectionSort(SV a[], int n){
	int vtmin;
	for(int i=0; i < n-1; i++){
		vtmin = i;
		for(int j = i+1; j < n; j++){
			if(strcmp(a[j].ten, a[vtmin].ten )< 0 || (strcmp(a[j].ten, a[vtmin].ten) == 0 && a[j].ma < a[vtmin].ma))
				vtmin = j;
		}
		if(vtmin != i)
			Swap(a[vtmin], a[i]);
	}
	
}

int main(){
	int n;
	printf("Nhap vao so phan tu cua mang: ");
	scanf("%d", &n);
	SV a[n];
	Nhap(a, n);
	SelectionSort(a, n);
	Xuat(a, n);
}
