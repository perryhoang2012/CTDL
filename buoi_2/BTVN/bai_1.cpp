#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <climits>
using namespace std;

// Yêu cầu 1: Tạo mảng gồm n phần tử ngẫu nhiên [8;15],
// giá trị phần tử không trùng nhau và thỏa điều kiện [-369; 369]
void createRandomArray(int*& a, int& n) {
    // Tạo số lượng phần tử ngẫu nhiên từ 8 đến 15
    srand(time(0));
    n = 8 + rand() % (15 - 8 + 1); // rand() % (15 - 8 + 1) = rand() % 8 -> 0-7, cộng 8 -> 8-15

    // Cấp phát động cho mảng
    a = new int[n];

    // Tạo các giá trị ngẫu nhiên không trùng nhau trong [-369, 369]
    for (int i = 0; i < n; i++) {
        int value;
        bool isDuplicate;

        do {
            // Tạo giá trị ngẫu nhiên trong [-369, 369]
            value = -369 + rand() % (369 - (-369) + 1); // -369 đến 369
            isDuplicate = false;

            // Kiểm tra xem giá trị đã tồn tại chưa
            for (int j = 0; j < i; j++) {
                if (*(a + j) == value) {
                    isDuplicate = true;
                    break;
                }
            }
        } while (isDuplicate);

        *(a + i) = value;
    }
}

// Yêu cầu 2: Tạo mảng đối xứng theo phương pháp tự động
// Số lượng [8;15], giá trị mảng [-51;78]
void createSymmetricArray(int*& a, int& n) {
    // Tạo số lượng phần tử ngẫu nhiên từ 8 đến 15
    srand(time(0));
    n = 8 + rand() % (15 - 8 + 1);

    // Cấp phát động cho mảng
    a = new int[n];

    // Tính số phần tử cần tạo (nửa đầu + phần tử giữa nếu lẻ)
    int half = n / 2;

    // Tạo nửa đầu mảng với giá trị ngẫu nhiên [-51, 78]
    for (int i = 0; i < half; i++) {
        *(a + i) = -51 + rand() % (78 - (-51) + 1); // -51 đến 78
    }

    // Nếu số lượng phần tử lẻ, tạo phần tử giữa
    if (n % 2 == 1) {
        *(a + half) = -51 + rand() % (78 - (-51) + 1);
    }

    // Tạo nửa sau đối xứng với nửa đầu
    for (int i = 0; i < half; i++) {
        *(a + n - 1 - i) = *(a + i);
    }
}

// Yêu cầu 3: Tạo mảng số thực có các giá trị cụ thể
void createFloatArray(double*& a, int& n) {
    n = 10;
    a = new double[n];

    *(a + 0) = 0.8;
    *(a + 1) = 5.6;
    *(a + 2) = 9.1;
    *(a + 3) = 7.3;
    *(a + 4) = 10.0;
    *(a + 5) = 5.9;
    *(a + 6) = 7.2;
    *(a + 7) = 9.3;
    *(a + 8) = 8.0;
    *(a + 9) = 8.7;
}

// Yêu cầu 4: Xuất mảng (in) ra màn hình
void printArray(int* a, int n) {
    cout << "Mang co " << n << " phan tu: ";
    for (int i = 0; i < n; i++) {
        cout << *(a + i);
        if (i < n - 1) {
            cout << " ";
        }
    }
    cout << endl;
}

void printArray(double* a, int n) {
    cout << "Mang co " << n << " phan tu: ";
    for (int i = 0; i < n; i++) {
        cout << *(a + i);
        if (i < n - 1) {
            cout << " ";
        }
    }
    cout << endl;
}

// Yêu cầu 5: Kiểm tra mảng có toàn dương
bool checkAllPositive(int* a, int n) {
    for (int i = 0; i < n; i++) {
        if (*(a + i) <= 0) {
            return false;
        }
    }
    return true;
}

bool checkAllPositive(double* a, int n) {
    for (int i = 0; i < n; i++) {
        if (*(a + i) <= 0) {
            return false;
        }
    }
    return true;
}

// Yêu cầu 6: Kiểm tra mảng có đối xứng
bool isSymmetric(int* a, int n) {
    for (int i = 0; i < n / 2; i++) {
        if (*(a + i) != *(a + n - 1 - i)) {
            return false;
        }
    }
    return true;
}

// Yêu cầu 7: Kiểm tra mảng có tăng dần
bool isAscending(int* a, int n) {
    for (int i = 0; i < n - 1; i++) {
        if (*(a + i) >= *(a + i + 1)) {
            return false;
        }
    }
    return true;
}

// Yêu cầu 8: Kiểm tra 1 mảng có phải là con của 1 mảng
bool isSubArray(int* a, int n, int* b, int m) {
    // Kiểm tra xem mảng a có phải là mảng con của mảng b không
    if (n > m) {
        return false; // Mảng con không thể lớn hơn mảng cha
    }

    if (n == 0) {
        return true; // Mảng rỗng là mảng con của mọi mảng
    }

    // Duyệt qua từng vị trí trong mảng b
    for (int i = 0; i <= m - n; i++) {
        bool found = true;
        // Kiểm tra xem từ vị trí i, có khớp với mảng a không
        for (int j = 0; j < n; j++) {
            if (*(b + i + j) != *(a + j)) {
                found = false;
                break;
            }
        }
        if (found) {
            return true;
        }
    }
    return false;
}

// Hàm kiểm tra số nguyên tố
bool isPrime(int x) {
    if (x < 2) {
        return false;
    }
    if (x == 2) {
        return true;
    }
    if (x % 2 == 0) {
        return false;
    }
    for (int i = 3; i * i <= x; i += 2) {
        if (x % i == 0) {
            return false;
        }
    }
    return true;
}

// Hàm kiểm tra số chính phương
bool isPerfectSquare(int x) {
    if (x < 0) {
        return false;
    }
    int sqrtX = (int)sqrt(x);
    return sqrtX * sqrtX == x;
}

// Yêu cầu 9: Kiểm tra trong mảng có chứa số nguyên tố, số chính phương
bool containsPrime(int* a, int n) {
    for (int i = 0; i < n; i++) {
        if (isPrime(*(a + i))) {
            return true;
        }
    }
    return false;
}

bool containsPerfectSquare(int* a, int n) {
    for (int i = 0; i < n; i++) {
        if (isPerfectSquare(*(a + i))) {
            return true;
        }
    }
    return false;
}

// Yêu cầu 10: Tìm một giá trị có trong mảng
int findValue(int* a, int n, int value) {
    for (int i = 0; i < n; i++) {
        if (*(a + i) == value) {
            return i; // Trả về vị trí tìm thấy
        }
    }
    return -1; // Không tìm thấy
}

// Yêu cầu 11: Tìm các số nguyên tố có trong mảng
void findPrimes(int* a, int n, int*& result, int& count) {
    // Đếm số lượng số nguyên tố
    count = 0;
    for (int i = 0; i < n; i++) {
        if (isPrime(*(a + i))) {
            count++;
        }
    }

    // Cấp phát động cho mảng kết quả
    if (count > 0) {
        result = new int[count];
        int index = 0;
        for (int i = 0; i < n; i++) {
            if (isPrime(*(a + i))) {
                *(result + index) = *(a + i);
                index++;
            }
        }
    } else {
        result = nullptr;
    }
}

// Yêu cầu 12: Tìm các số chính phương có trong mảng
void findPerfectSquares(int* a, int n, int*& result, int& count) {
    // Đếm số lượng số chính phương
    count = 0;
    for (int i = 0; i < n; i++) {
        if (isPerfectSquare(*(a + i))) {
            count++;
        }
    }

    // Cấp phát động cho mảng kết quả
    if (count > 0) {
        result = new int[count];
        int index = 0;
        for (int i = 0; i < n; i++) {
            if (isPerfectSquare(*(a + i))) {
                *(result + index) = *(a + i);
                index++;
            }
        }
    } else {
        result = nullptr;
    }
}

// Yêu cầu 13: Tìm số lần xuất hiện của một phần tử trong mảng
int countOccurrences(int* a, int n, int value) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        if (*(a + i) == value) {
            count++;
        }
    }
    return count;
}

// Yêu cầu 14: Đếm số lần xuất hiện 1 phần tử x bất kỳ
// (Tương tự yêu cầu 13, có thể dùng lại hàm countOccurrences)

// Yêu cầu 15: Trả về các số âm trong mảng
void findNegativeNumbers(int* a, int n, int*& result, int& count) {
    // Đếm số lượng số âm
    count = 0;
    for (int i = 0; i < n; i++) {
        if (*(a + i) < 0) {
            count++;
        }
    }

    // Cấp phát động cho mảng kết quả
    if (count > 0) {
        result = new int[count];
        int index = 0;
        for (int i = 0; i < n; i++) {
            if (*(a + i) < 0) {
                *(result + index) = *(a + i);
                index++;
            }
        }
    } else {
        result = nullptr;
    }
}

// Yêu cầu 16: Tìm các số dương trong mảng và tính tổng của chúng
int sumPositiveNumbers(int* a, int n) {
    int sum = 0;
    for (int i = 0; i < n; i++) {
        if (*(a + i) > 0) {
            sum += *(a + i);
        }
    }
    return sum;
}

// Yêu cầu 17: Đảo ngược các phần tử trong mảng
void reverseArray(int* a, int n) {
    for (int i = 0; i < n / 2; i++) {
        int temp = *(a + i);
        *(a + i) = *(a + n - 1 - i);
        *(a + n - 1 - i) = temp;
    }
}

// Yêu cầu 18: Tìm tất cả các cặp phần tử có tổng bằng một số nguyên K cho trước
void findPairsWithSum(int* a, int n, int K, int*& result, int& count) {
    // Đếm số cặp
    count = 0;
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (*(a + i) + *(a + j) == K) {
                count++;
            }
        }
    }

    // Cấp phát động cho mảng kết quả (mỗi cặp 2 phần tử)
    if (count > 0) {
        result = new int[count * 2];
        int index = 0;
        for (int i = 0; i < n - 1; i++) {
            for (int j = i + 1; j < n; j++) {
                if (*(a + i) + *(a + j) == K) {
                    *(result + index) = *(a + i);
                    *(result + index + 1) = *(a + j);
                    index += 2;
                }
            }
        }
    } else {
        result = nullptr;
    }
}

// Hàm tìm phần tử lớn nhất trong mảng
int findMax(int* a, int n) {
    int max = *(a + 0);
    for (int i = 1; i < n; i++) {
        if (*(a + i) > max) {
            max = *(a + i);
        }
    }
    return max;
}

// Hàm tìm phần tử nhỏ nhất trong mảng
int findMin(int* a, int n) {
    int min = *(a + 0);
    for (int i = 1; i < n; i++) {
        if (*(a + i) < min) {
            min = *(a + i);
        }
    }
    return min;
}

// Yêu cầu 19: Tìm phần tử có giá trị lớn thứ 2 và nhỏ thứ 2 trong mảng
int findSecondLargest(int* a, int n) {
    if (n < 2) {
        return -1; // Không có phần tử thứ 2
    }

    int max = findMax(a, n);
    int secondMax = INT_MIN;
    bool found = false;

    for (int i = 0; i < n; i++) {
        if (*(a + i) < max && (*(a + i) > secondMax || !found)) {
            secondMax = *(a + i);
            found = true;
        }
    }

    return found ? secondMax : -1;
}

int findSecondSmallest(int* a, int n) {
    if (n < 2) {
        return -1; // Không có phần tử thứ 2
    }

    int min = findMin(a, n);
    int secondMin = INT_MAX;
    bool found = false;

    for (int i = 0; i < n; i++) {
        if (*(a + i) > min && (*(a + i) < secondMin || !found)) {
            secondMin = *(a + i);
            found = true;
        }
    }

    return found ? secondMin : -1;
}

// Hàm đảo ngược số (ví dụ: 12 -> 21, 123 -> 321)
int reverseNumber(int x) {
    if (x < 0) {
        x = -x; // Xử lý số âm
    }
    int reversed = 0;
    while (x > 0) {
        reversed = reversed * 10 + x % 10;
        x /= 10;
    }
    return reversed;
}

// Yêu cầu 20: In ra các cặp phần tử có giá trị đảo ngược nhau
void findReversedPairs(int* a, int n, int*& result, int& count) {
    // Đếm số cặp
    count = 0;
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            int reversed1 = reverseNumber(*(a + i));
            int reversed2 = reverseNumber(*(a + j));
            // Kiểm tra nếu a[i] là đảo ngược của a[j] hoặc ngược lại
            if (*(a + i) == reversed2 || *(a + j) == reversed1) {
                count++;
            }
        }
    }

    // Cấp phát động cho mảng kết quả (mỗi cặp 2 phần tử)
    if (count > 0) {
        result = new int[count * 2];
        int index = 0;
        for (int i = 0; i < n - 1; i++) {
            for (int j = i + 1; j < n; j++) {
                int reversed1 = reverseNumber(*(a + i));
                int reversed2 = reverseNumber(*(a + j));
                if (*(a + i) == reversed2 || *(a + j) == reversed1) {
                    *(result + index) = *(a + i);
                    *(result + index + 1) = *(a + j);
                    index += 2;
                }
            }
        }
    } else {
        result = nullptr;
    }
}

int main() {
    // Test yêu cầu 1: Tạo mảng ngẫu nhiên không trùng nhau
    cout << "=== YEU CAU 1: Tao mang ngau nhien khong trung nhau ===" << endl;
    int* arr1 = nullptr;
    int n1;
    createRandomArray(arr1, n1);
    printArray(arr1, n1);
    cout << "Kiem tra mang toan duong: " << (checkAllPositive(arr1, n1) ? "Mang toan duong" : "Mang khong toan duong") << endl;
    delete[] arr1;
    arr1 = nullptr;
    cout << endl;

    // Test yêu cầu 2: Tạo mảng đối xứng
    cout << "=== YEU CAU 2: Tao mang doi xung ===" << endl;
    int* arr2 = nullptr;
    int n2;
    createSymmetricArray(arr2, n2);
    printArray(arr2, n2);
    cout << "Kiem tra mang toan duong: " << (checkAllPositive(arr2, n2) ? "Mang toan duong" : "Mang khong toan duong") << endl;
    delete[] arr2;
    arr2 = nullptr;
    cout << endl;

    // Test yêu cầu 3: Tạo mảng số thực
    cout << "=== YEU CAU 3: Tao mang so thuc ===" << endl;
    double* arr3 = nullptr;
    int n3;
    createFloatArray(arr3, n3);
    printArray(arr3, n3);
    cout << "Kiem tra mang toan duong: " << (checkAllPositive(arr3, n3) ? "Mang toan duong" : "Mang khong toan duong") << endl;
    delete[] arr3;
    arr3 = nullptr;
    cout << endl;

    // Test yêu cầu 6: Kiểm tra mảng có đối xứng
    cout << "=== YEU CAU 6: Kiem tra mang co doi xung ===" << endl;
    int* arr6 = nullptr;
    int n6;
    createSymmetricArray(arr6, n6);
    printArray(arr6, n6);
    cout << "Ket qua: " << (isSymmetric(arr6, n6) ? "Mang doi xung" : "Mang khong doi xung") << endl;

    // Test với mảng không đối xứng
    int* arr6b = new int[5];
    arr6b[0] = 1; arr6b[1] = 2; arr6b[2] = 3; arr6b[3] = 4; arr6b[4] = 5;
    printArray(arr6b, 5);
    cout << "Ket qua: " << (isSymmetric(arr6b, 5) ? "Mang doi xung" : "Mang khong doi xung") << endl;
    delete[] arr6;
    delete[] arr6b;
    arr6 = nullptr;
    arr6b = nullptr;
    cout << endl;

    // Test yêu cầu 7: Kiểm tra mảng có tăng dần
    cout << "=== YEU CAU 7: Kiem tra mang co tang dan ===" << endl;
    int* arr7 = new int[5];
    arr7[0] = 1; arr7[1] = 3; arr7[2] = 5; arr7[3] = 7; arr7[4] = 9;
    printArray(arr7, 5);
    cout << "Ket qua: " << (isAscending(arr7, 5) ? "Mang tang dan" : "Mang khong tang dan") << endl;

    int* arr7b = new int[5];
    arr7b[0] = 5; arr7b[1] = 3; arr7b[2] = 1; arr7b[3] = 7; arr7b[4] = 9;
    printArray(arr7b, 5);
    cout << "Ket qua: " << (isAscending(arr7b, 5) ? "Mang tang dan" : "Mang khong tang dan") << endl;
    delete[] arr7;
    delete[] arr7b;
    arr7 = nullptr;
    arr7b = nullptr;
    cout << endl;

    // Test yêu cầu 8: Kiểm tra mảng con
    cout << "=== YEU CAU 8: Kiem tra mang con ===" << endl;
    int* arr8a = new int[3];
    arr8a[0] = 2; arr8a[1] = 3; arr8a[2] = 4;
    int* arr8b = new int[6];
    arr8b[0] = 1; arr8b[1] = 2; arr8b[2] = 3; arr8b[3] = 4; arr8b[4] = 5; arr8b[5] = 6;
    cout << "Mang A: ";
    printArray(arr8a, 3);
    cout << "Mang B: ";
    printArray(arr8b, 6);
    cout << "Ket qua: " << (isSubArray(arr8a, 3, arr8b, 6) ? "A la mang con cua B" : "A khong la mang con cua B") << endl;

    int* arr8c = new int[2];
    arr8c[0] = 7; arr8c[1] = 8;
    cout << "Mang C: ";
    printArray(arr8c, 2);
    cout << "Ket qua: " << (isSubArray(arr8c, 2, arr8b, 6) ? "C la mang con cua B" : "C khong la mang con cua B") << endl;
    delete[] arr8a;
    delete[] arr8b;
    delete[] arr8c;
    arr8a = nullptr;
    arr8b = nullptr;
    arr8c = nullptr;
    cout << endl;

    // Test yêu cầu 9: Kiểm tra mảng có chứa số nguyên tố, số chính phương
    cout << "=== YEU CAU 9: Kiem tra mang co chua so nguyen to, so chinh phuong ===" << endl;
    int* arr9 = new int[8];
    arr9[0] = 2; arr9[1] = 4; arr9[2] = 6; arr9[3] = 7; arr9[4] = 9; arr9[5] = 11; arr9[6] = 16; arr9[7] = 20;
    printArray(arr9, 8);
    cout << "Co chua so nguyen to: " << (containsPrime(arr9, 8) ? "Co" : "Khong") << endl;
    cout << "Co chua so chinh phuong: " << (containsPerfectSquare(arr9, 8) ? "Co" : "Khong") << endl;
    delete[] arr9;
    arr9 = nullptr;
    cout << endl;

    // Test yêu cầu 10: Tìm một giá trị có trong mảng
    cout << "=== YEU CAU 10: Tim mot gia tri co trong mang ===" << endl;
    int* arr10 = new int[6];
    arr10[0] = 10; arr10[1] = 20; arr10[2] = 30; arr10[3] = 40; arr10[4] = 50; arr10[5] = 60;
    printArray(arr10, 6);
    int valueToFind = 30;
    int pos = findValue(arr10, 6, valueToFind);
    if (pos != -1) {
        cout << "Tim thay " << valueToFind << " tai vi tri: " << pos << endl;
    } else {
        cout << "Khong tim thay " << valueToFind << " trong mang" << endl;
    }
    valueToFind = 25;
    pos = findValue(arr10, 6, valueToFind);
    if (pos != -1) {
        cout << "Tim thay " << valueToFind << " tai vi tri: " << pos << endl;
    } else {
        cout << "Khong tim thay " << valueToFind << " trong mang" << endl;
    }
    delete[] arr10;
    arr10 = nullptr;
    cout << endl;

    // Test yêu cầu 11: Tìm các số nguyên tố có trong mảng
    cout << "=== YEU CAU 11: Tim cac so nguyen to co trong mang ===" << endl;
    int* arr11 = new int[8];
    arr11[0] = 2; arr11[1] = 4; arr11[2] = 5; arr11[3] = 6; arr11[4] = 7; arr11[5] = 9; arr11[6] = 11; arr11[7] = 13;
    printArray(arr11, 8);
    int* primes = nullptr;
    int primeCount = 0;
    findPrimes(arr11, 8, primes, primeCount);
    if (primeCount > 0) {
        cout << "Cac so nguyen to trong mang: ";
        printArray(primes, primeCount);
        delete[] primes;
        primes = nullptr;
    } else {
        cout << "Khong co so nguyen to nao trong mang" << endl;
    }
    delete[] arr11;
    arr11 = nullptr;
    cout << endl;

    // Test yêu cầu 12: Tìm các số chính phương có trong mảng
    cout << "=== YEU CAU 12: Tim cac so chinh phuong co trong mang ===" << endl;
    int* arr12 = new int[8];
    arr12[0] = 1; arr12[1] = 4; arr12[2] = 5; arr12[3] = 9; arr12[4] = 10; arr12[5] = 16; arr12[6] = 20; arr12[7] = 25;
    printArray(arr12, 8);
    int* squares = nullptr;
    int squareCount = 0;
    findPerfectSquares(arr12, 8, squares, squareCount);
    if (squareCount > 0) {
        cout << "Cac so chinh phuong trong mang: ";
        printArray(squares, squareCount);
        delete[] squares;
        squares = nullptr;
    } else {
        cout << "Khong co so chinh phuong nao trong mang" << endl;
    }
    delete[] arr12;
    arr12 = nullptr;
    cout << endl;

    // Test yêu cầu 13: Tìm số lần xuất hiện của một phần tử
    cout << "=== YEU CAU 13: Tim so lan xuat hien cua mot phan tu ===" << endl;
    int* arr13 = new int[8];
    arr13[0] = 2; arr13[1] = 5; arr13[2] = 2; arr13[3] = 7; arr13[4] = 2; arr13[5] = 9; arr13[6] = 5; arr13[7] = 2;
    printArray(arr13, 8);
    int value = 2;
    int occurrences = countOccurrences(arr13, 8, value);
    cout << "So lan xuat hien cua " << value << ": " << occurrences << endl;
    value = 5;
    occurrences = countOccurrences(arr13, 8, value);
    cout << "So lan xuat hien cua " << value << ": " << occurrences << endl;
    delete[] arr13;
    arr13 = nullptr;
    cout << endl;

    // Test yêu cầu 14: Đếm số lần xuất hiện 1 phần tử x bất kỳ
    cout << "=== YEU CAU 14: Dem so lan xuat hien 1 phan tu x bat ky ===" << endl;
    int* arr14 = new int[7];
    arr14[0] = 3; arr14[1] = 7; arr14[2] = 3; arr14[3] = 3; arr14[4] = 9; arr14[5] = 7; arr14[6] = 3;
    printArray(arr14, 7);
    int x = 3;
    cout << "So lan xuat hien cua " << x << ": " << countOccurrences(arr14, 7, x) << endl;
    delete[] arr14;
    arr14 = nullptr;
    cout << endl;

    // Test yêu cầu 15: Trả về các số âm trong mảng
    cout << "=== YEU CAU 15: Tra ve cac so am trong mang ===" << endl;
    int* arr15 = new int[8];
    arr15[0] = -5; arr15[1] = 3; arr15[2] = -2; arr15[3] = 7; arr15[4] = -1; arr15[5] = 9; arr15[6] = -8; arr15[7] = 4;
    printArray(arr15, 8);
    int* negatives = nullptr;
    int negCount = 0;
    findNegativeNumbers(arr15, 8, negatives, negCount);
    if (negCount > 0) {
        cout << "Cac so am trong mang: ";
        printArray(negatives, negCount);
        delete[] negatives;
        negatives = nullptr;
    } else {
        cout << "Khong co so am nao trong mang" << endl;
    }
    delete[] arr15;
    arr15 = nullptr;
    cout << endl;

    // Test yêu cầu 16: Tìm các số dương và tính tổng
    cout << "=== YEU CAU 16: Tim cac so duong va tinh tong ===" << endl;
    int* arr16 = new int[8];
    arr16[0] = -5; arr16[1] = 3; arr16[2] = -2; arr16[3] = 7; arr16[4] = -1; arr16[5] = 9; arr16[6] = -8; arr16[7] = 4;
    printArray(arr16, 8);
    int sum = sumPositiveNumbers(arr16, 8);
    cout << "Tong cac so duong: " << sum << endl;
    delete[] arr16;
    arr16 = nullptr;
    cout << endl;

    // Test yêu cầu 17: Đảo ngược các phần tử trong mảng
    cout << "=== YEU CAU 17: Dao nguoc cac phan tu trong mang ===" << endl;
    int* arr17 = new int[6];
    arr17[0] = 1; arr17[1] = 2; arr17[2] = 3; arr17[3] = 4; arr17[4] = 5; arr17[5] = 6;
    cout << "Mang truoc khi dao nguoc: ";
    printArray(arr17, 6);
    reverseArray(arr17, 6);
    cout << "Mang sau khi dao nguoc: ";
    printArray(arr17, 6);
    delete[] arr17;
    arr17 = nullptr;
    cout << endl;

    // Test yêu cầu 18: Tìm các cặp phần tử có tổng bằng K
    cout << "=== YEU CAU 18: Tim cac cap phan tu co tong bang K ===" << endl;
    int* arr18 = new int[7];
    arr18[0] = 1; arr18[1] = 5; arr18[2] = 3; arr18[3] = 7; arr18[4] = 2; arr18[5] = 6; arr18[6] = 4;
    printArray(arr18, 7);
    int K = 8;
    int* pairs = nullptr;
    int pairCount = 0;
    findPairsWithSum(arr18, 7, K, pairs, pairCount);
    if (pairCount > 0) {
        cout << "Cac cap co tong bang " << K << ": ";
        for (int i = 0; i < pairCount * 2; i += 2) {
            cout << "(" << *(pairs + i) << ", " << *(pairs + i + 1) << ") ";
        }
        cout << endl;
        delete[] pairs;
        pairs = nullptr;
    } else {
        cout << "Khong co cap nao co tong bang " << K << endl;
    }
    delete[] arr18;
    arr18 = nullptr;
    cout << endl;

    // Test yêu cầu 19: Tìm phần tử lớn thứ 2 và nhỏ thứ 2
    cout << "=== YEU CAU 19: Tim phan tu lon thu 2 va nho thu 2 ===" << endl;
    int* arr19 = new int[8];
    arr19[0] = 5; arr19[1] = 2; arr19[2] = 8; arr19[3] = 1; arr19[4] = 9; arr19[5] = 3; arr19[6] = 7; arr19[7] = 4;
    printArray(arr19, 8);
    int secondLargest = findSecondLargest(arr19, 8);
    int secondSmallest = findSecondSmallest(arr19, 8);
    if (secondLargest != -1) {
        cout << "Phan tu lon thu 2: " << secondLargest << endl;
    } else {
        cout << "Khong tim thay phan tu lon thu 2" << endl;
    }
    if (secondSmallest != -1) {
        cout << "Phan tu nho thu 2: " << secondSmallest << endl;
    } else {
        cout << "Khong tim thay phan tu nho thu 2" << endl;
    }
    delete[] arr19;
    arr19 = nullptr;
    cout << endl;

    // Test yêu cầu 20: In ra các cặp phần tử có giá trị đảo ngược nhau
    cout << "=== YEU CAU 20: In ra cac cap phan tu co gia tri dao nguoc nhau ===" << endl;
    int* arr20 = new int[8];
    arr20[0] = 12; arr20[1] = 21; arr20[2] = 34; arr20[3] = 43; arr20[4] = 56; arr20[5] = 65; arr20[6] = 78; arr20[7] = 99;
    printArray(arr20, 8);
    int* reversedPairs = nullptr;
    int reversedPairCount = 0;
    findReversedPairs(arr20, 8, reversedPairs, reversedPairCount);
    if (reversedPairCount > 0) {
        cout << "Cac cap phan tu dao nguoc nhau: ";
        for (int i = 0; i < reversedPairCount * 2; i += 2) {
            cout << "(" << *(reversedPairs + i) << ", " << *(reversedPairs + i + 1) << ") ";
        }
        cout << endl;
        delete[] reversedPairs;
        reversedPairs = nullptr;
    } else {
        cout << "Khong co cap phan tu dao nguoc nhau nao" << endl;
    }
    delete[] arr20;
    arr20 = nullptr;
    cout << endl;

    return 0;
}
