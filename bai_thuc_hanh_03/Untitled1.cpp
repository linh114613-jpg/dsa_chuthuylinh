#include <stdio.h>
void Nhap(int arr[], int n){
	for(int i = 0; i < n; i++){
		printf("Nhap vao phan tu mang: ");
		scanf("%d", &arr[i]);
	}
}
void Xuat(int arr[], int n){
	for(int i = 0; i < n; i++){
		printf("%d ", arr[i]);
	}
}
void Swap(int &a, int &b){
	int temp = a;
	a = b;
	b = temp;
}
void SelectionSort(int arr[], int n){
	int vtmin;
	for(int i=0; i < n-1; i++){
		vtmin = i;
		for(int j = i+1; j < n; j++){
			if(arr[j] < arr[vtmin])
				vtmin = j;
		}
		if(vtmin != i)
			Swap(arr[vtmin], arr[i]);
	}
	
}

int main(){
	int n;
	printf("Nhap vao so phan tu cua mang: ");
	scanf("%d", &n);
	int arr[n];
	Nhap(arr, n);
	SelectionSort(arr, n);
	Xuat(arr, n);
}
