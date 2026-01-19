#include <iostream>
using namespace std;

int main() {

    // cấp phát tĩnh là khi khai báo và sử dụng thì k loại bỏ được. vẫn lưu trong suốt thời gian chạy

    int x = 10;

    int a[99999];

    // cấp phát động
    int* p = new int[99999];
    int* p2 = new int(1111);

    delete[] p;
    delete p2;

    return 0;
}