#include <__config>
#include <iostream>
using namespace std;

typedef int* ptr;


int main() {

    int x = 10;

    int* p = &x;

    ptr p2 = &x;
    ptr null  = nullptr;

    null = &x;
    // con trỏ là kiểu dữ liệu đặc biệt để lưu trữ địa chỉ của 1 biến khác,
    // lưu địa chỉ của biến x trong bộ nhớ RAM vào p, và p là con trỏ

    cout << "Gia tri cua x = " << *p << endl;
    cout << "Dia chi cua x = " << p << endl;
    cout << "Gia tri cua p = " << p << endl;
    cout << "Dia chi cua p = " << &p << endl;
    cout << "Gia tri cua p2 = " << p2 << endl;
    cout << "Dia chi cua p2 = " << &p2 << endl;
    cout << "Gia tri cua null = " << *null << endl;
   return 0;
}

