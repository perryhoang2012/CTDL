#include <cstdlib>
#include <iostream>
#include <time.h>
using namespace std;


void initArray(int a[], int& n){
    n = 30 + rand() % 21; 
    for(int i = 0; i < n; i++){
        a[i] = 100 + rand() % 900;
    }
}

void initArray2(int a[], int& n){
    n = 30 + rand() % 21;

    a[0] = 100 + rand() % 31; 

    for (int i = 1; i < n; i++) {
        int delta = 1 + rand() % 15; 
        a[i] = a[i - 1] + delta;
    }
}

void printArray(int a[], int n){
    cout << "Mang co " << n << " phan tu: " << endl;
    for(int i = 0; i < n; i++){
        cout << a[i] << endl;
    }
}


bool linearSearch(int* a, int n, int value){
    for(int i = 0; i < n; i++){
        if(*(a + i) == value){
            return true;
        }
    }
    return false;
}


bool binarySearch(int a[], int n, int value){
    int left = 0;
    int right = n - 1;

    while(left <= right){
        int m = (left + right) / 2;
        if(a[m] == value){
            return true;
        } 
        if (value < a[m]){ // value nhỏ hơn giá trị tại vị trí m
            right = m - 1;
        } else { // value lớn hơn giá trị tại vị trí m
            left = m + 1;
        }
    }
    return false;
};



bool binarySearch2(int*a , int& n, int value){
    int left = 0;
    int right = n - 1;

    while(left <= right){
        int m = (left + right) / 2;
        if(*(a + m) == value){
            return true;
        } 
        if (value < *(a + m)){ // value nhỏ hơn giá trị tại vị trí m
            right = m - 1;
        } else { // value lớn hơn giá trị tại vị trí m
            left = m + 1;
        }
    }
    return false;
};

bool binarySearch3(int*a , int& n, int value){
    int left = 0;
    int right = n - 1;


    while(left <= right){
        int m =  left + ((right - left) / (*(a + right) - *(a + left))) * (value - *(a + left));
        if(*(a + m) == value){
            return true;
        } 
        if (value < *(a + m)){ // value nhỏ hơn giá trị tại vị trí m
            right = m - 1;
        } else { // value lớn hơn giá trị tại vị trí m
            left = m + 1;
        }
    }
    return false;
}


int main(){
    srand(time(0));
    int a[100];
    int n = 0;

    initArray(a, n);
    printArray(a, n);

     int b[100];
     int nb = 0;
     initArray2(b, nb);
     printArray(b, nb);


    cout << "Tim gia tri " << 180 << " trong mang a" << endl;
    cout << "Ket qua la: "<< (linearSearch(a, n, 180) ? "co" : "khong co") << endl;
    cout << "Tim gia tri " << 200 << " trong mang a" << endl;
    cout << "Ket qua la: "<< (linearSearch(a, n, 200) ? "co" : "khong co") << endl;

    cout << "Tim gia tri " << 180 << " trong mang b" << endl;
    cout << "Ket qua la: "<< (binarySearch(b, nb, 180) ? "co" : "khong co") << endl;
    cout << "Tim gia tri " << 200 << " trong mang b" << endl;
    cout << "Ket qua la: "<< (binarySearch(b, nb, 200) ? "co" : "khong co") << endl;

    return 0;
}