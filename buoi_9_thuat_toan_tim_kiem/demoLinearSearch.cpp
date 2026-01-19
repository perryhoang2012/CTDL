#include <iostream>
using namespace std;


void initArray(int* a, int& n){
    *(a + 0) = 10;
    *(a + 1) = 35;
    *(a + 2) = 12;
    *(a + 3) = 18;
    *(a + 4) = 16;
    *(a + 5) = 20;
    *(a + 6) = 50;
    *(a + 7) = 32;

    n = 8;
}

void initArray2(int* a, int& n){
    *(a + 0) = 10;
    *(a + 1) = 12;
    *(a + 2) = 16;
    *(a + 3) = 18;
    *(a + 4) = 20;
    *(a + 5) = 32;
    *(a + 6) = 35;
    *(a + 7) = 50;

    n = 8;
}

void printArray(int* a, int n){
    for(int i = 0; i < n; i++){
        cout << *(a + i) << endl;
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
    int* a = new int[100];
    int n = 0;

    initArray(a, n);

    printArray(a, n);

    int* b = new int[100];
    int nb = 0;

    initArray2(b, nb);

    printArray(b, nb);

    cout << "Tim gia tri " << 18 << " trong mang a" << endl;
    cout << "Ket qua la: "<< (linearSearch(a, n, 18) ? "co" : "khong co") << endl;
    cout << "Tim gia tri " << 78 << " trong mang a" << endl;
    cout << "Ket qua la: "<< (linearSearch(a, n, 78) ? "co" : "khong co") << endl;

    cout << "Tim gia tri " << 18 << " trong mang b" << endl;
    cout << "Ket qua la: "<< (binarySearch(b, nb, 18) ? "co" : "khong co") << endl;
    cout << "Tim gia tri " << 35 << " trong mang b" << endl;
    cout << "Ket qua la: "<< (binarySearch(b, nb, 35) ? "co" : "khong co") << endl;
    cout << "Tim gia tri " << 78 << " trong mang b" << endl;
    cout << "Ket qua la: "<< (binarySearch(b, nb, 78) ? "co" : "khong co") << endl;

    cout << "Test version 2" << endl;
    cout << "Tim gia tri " << 18 << " trong mang b" << endl;
    cout << "Ket qua la: "<< (binarySearch2(b, nb, 18) ? "co" : "khong co") << endl;
    cout << "Tim gia tri " << 35 << " trong mang b" << endl;
    cout << "Ket qua la: "<< (binarySearch2(b, nb, 35) ? "co" : "khong co") << endl;
    cout << "Tim gia tri " << 78 << " trong mang b" << endl;
    cout << "Ket qua la: "<< (binarySearch2(b, nb, 78) ? "co" : "khong co") << endl;
    return 0;
};