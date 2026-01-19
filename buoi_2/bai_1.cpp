#include <iostream>
using namespace std;

void initDataArray(double* a, int& n) {
    *a = 0.8;
    *(a + 1) = 0.15;
    *(a + 2) = 0.42;
    *(a + 3) = 0.67;
    *(a + 4) = 0.33;
    *(a + 5) = 0.58;
}

void printArray(double* a, int n) {
    for (int i = 0; i < n; i++) {
        cout << *(a + i) << endl;
    }
}

void printArrayInt(int* a, int n) {
    for (int i = 0; i < n; i++) {
        cout << *(a + i) << endl;
    }
}

//kiem tra mang toan duong
//input: mang a, so phan tu n
//output: true neu mang toan duong, false neu mang khong toan duong

bool checkAllPositive(double* a, int n) {
    for (int i = 0; i < n; i++) {
        if (*(a + i) < 0) { //*(a + i) lấy giá trị tại vị trí i của mảng a
            return false;
        }
    }
    return true;
}

//tim so nguyen to trong mang
//input: mang a, so phan tu n
//output: mang cac so nguyen to b, so phan tu cua mang cac so nguyen to m


bool isPrime(int x) {
    if (x < 2) {
        return false;
    }
    for (int i = 2; i <= sqrt(x); i++) {
        if (x % i == 0) {
            return false;
        }
    }
    return true;
}

void findPrimeNumber(int* a, int& n, int* b, int& m) {
    for (int i = 0; i < n; i++) {
        if (isPrime(*(a + i))) {
            *(b + m) = *(a + i);
            m++;
        }
    }
}




int main() {
    double* a = new double[10];
    int n = 10;

    cout << "Test: 3. Tao du lieu cho mang: " << endl;

    initDataArray(a, n);

    cout <<"\t Ket qua: "<< n << " phan tu" << endl;

    cout << "Test: 4. In ra mang: " << endl;
    printArray(a, n);

    cout << "Test: 5. Kiem tra mang toan duong: " << endl;
    cout << "\t Ket qua: " << (checkAllPositive(a, n) ? "Mang toan duong" : "Mang khong toan duong") << endl;


    cout << "Test: 11. Tim cac so nguyen to co trong mang: " << endl;
    int* b = new int[10];
    int m = 10;
    b[0] = 1;
    b[1] = 2;
    b[2] = 3;
    b[3] = 5;
    b[4] = 7;
    b[5] = 11;
    b[6] = 13;
    b[7] = 17;
    b[8] = 19;
    b[9] = 23;

    int* c = new int[10];
    int sl = 0;
    findPrimeNumber(b, m, c, sl);
    cout <<"Ket qua: " << endl;
    printArrayInt(c, sl);

    delete[] a;
    delete[] b;
    delete[] c;

    a = nullptr;
    b = nullptr;
    c = nullptr;
   return 0;

}
