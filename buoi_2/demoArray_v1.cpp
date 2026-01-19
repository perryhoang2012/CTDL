#include <iostream>
using namespace std;

void printArray(int* a, int n) {
    for (int i = 0; i < n; i++) {
        cout << *(a + i) << endl;
    }
}

void initDataArray(int* b, int& m) {
    *b = 5; // gán giá trị vào địa chỉ (vùng nhớ)
    *(b + 1) = 3;
    *(b + 2) = 7;
    *(b + 3) = 5;
    *(b + 4) = 9;
    *(b + 5) = 1;
}

int main() {

    // int a[10] = {5,3,7,5,9,1};
    // int n = 6;

    int* b = new int[10];
    int m = 6;

    initDataArray(b, m);

    // printArray(a, n);
    printArray(b, m);

    delete[] b;
    b = nullptr;

    int a[] = {1,3,5,7,9,2,4,6,8};

    cout << *(a + 3) + *(a + 7) << endl;
    return 0;
}

