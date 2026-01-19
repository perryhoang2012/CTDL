#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <cfloat>
#include <iomanip>
using namespace std;

// Yêu cầu 1: Tạo giá trị ngẫu nhiên thuộc đoạn [-39; 79]
// Số lượng dòng, cột [4; 12]
void createRandomMatrix(double**& a, int& rows, int& cols) {
    srand(time(0));
    // Tạo số dòng và cột ngẫu nhiên từ 4 đến 12
    rows = 4 + rand() % (12 - 4 + 1);
    cols = 4 + rand() % (12 - 4 + 1);

    // Cấp phát động cho mảng 2 chiều
    a = new double*[rows];
    for (int i = 0; i < rows; i++) {
        *(a + i) = new double[cols];
    }

    // Tạo giá trị ngẫu nhiên trong [-39, 79]
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            // Tạo số thực ngẫu nhiên trong [-39, 79]
            *(*(a + i) + j) = -39.0 + (rand() % (79 - (-39) + 1)) + (rand() % 100) / 100.0;
        }
    }
}

// Yêu cầu 2: Xuất (in) mảng 2 chiều theo dạng ma trận
void printMatrix(double** a, int rows, int cols) {
    cout << "Ma tran " << rows << "x" << cols << ":" << endl;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << setw(8) << fixed << setprecision(2) << *(*(a + i) + j) << " ";
        }
        cout << endl;
    }
}

// Yêu cầu 3: Kiểm tra mảng có toàn âm
bool checkAllNegative(double** a, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (*(*(a + i) + j) >= 0) {
                return false;
            }
        }
    }
    return true;
}

// Hàm kiểm tra số nguyên tố (cho số nguyên)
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

// Yêu cầu 4: Đếm các số nguyên tố có trong mảng
// Xét phần nguyên của số thực
int countPrimes(double** a, int rows, int cols) {
    int count = 0;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            int intPart = (int)abs(*(*(a + i) + j)); // Lấy phần nguyên (dương)
            if (isPrime(intPart)) {
                count++;
            }
        }
    }
    return count;
}

// Yêu cầu 5: Tìm phần tử lớn nhất của mảng
double findMax(double** a, int rows, int cols) {
    double max = *(*(a + 0) + 0);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (*(*(a + i) + j) > max) {
                max = *(*(a + i) + j);
            }
        }
    }
    return max;
}

// Yêu cầu 6: Tìm phần tử chẵn nhỏ nhất của mảng
// Xét chẵn dựa vào phần nguyên
double findMinEven(double** a, int rows, int cols) {
    double minEven = DBL_MAX;
    bool found = false;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            int intPart = (int)abs(*(*(a + i) + j)); // Lấy phần nguyên (dương)
            if (intPart % 2 == 0 && intPart != 0) { // Số chẵn (không tính 0)
                if (*(*(a + i) + j) < minEven || !found) {
                    minEven = *(*(a + i) + j);
                    found = true;
                }
            }
        }
    }

    return found ? minEven : DBL_MAX; // Trả về DBL_MAX nếu không tìm thấy
}

// Yêu cầu 7: Tìm các phần tử lẻ trong mảng
// Xét lẻ dựa vào phần nguyên
void findOddElements(double** a, int rows, int cols, double*& result, int& count) {
    // Đếm số lượng phần tử lẻ
    count = 0;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            int intPart = (int)abs(*(*(a + i) + j)); // Lấy phần nguyên (dương)
            if (intPart % 2 == 1) {
                count++;
            }
        }
    }

    // Cấp phát động cho mảng kết quả
    if (count > 0) {
        result = new double[count];
        int index = 0;
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                int intPart = (int)abs(*(*(a + i) + j)); // Lấy phần nguyên (dương)
                if (intPart % 2 == 1) {
                    *(result + index) = *(*(a + i) + j);
                    index++;
                }
            }
        }
    } else {
        result = nullptr;
    }
}

// Yêu cầu 8: Tìm phần tử lớn nhất trên từng dòng của mảng
void findMaxInEachRow(double** a, int rows, int cols, double*& result) {
    // Cấp phát động cho mảng kết quả (mỗi dòng một giá trị)
    result = new double[rows];

    for (int i = 0; i < rows; i++) {
        double max = *(*(a + i) + 0);
        for (int j = 1; j < cols; j++) {
            if (*(*(a + i) + j) > max) {
                max = *(*(a + i) + j);
            }
        }
        *(result + i) = max;
    }
}

// Hàm giải phóng bộ nhớ cho mảng 2 chiều
void deleteMatrix(double**& a, int rows) {
    if (a != nullptr) {
        for (int i = 0; i < rows; i++) {
            delete[] *(a + i);
            *(a + i) = nullptr;
        }
        delete[] a;
        a = nullptr;
    }
}

// Hàm in mảng 1 chiều (double)
void printArray(double* a, int n) {
    for (int i = 0; i < n; i++) {
        cout << fixed << setprecision(2) << *(a + i);
        if (i < n - 1) {
            cout << " ";
        }
    }
    cout << endl;
}

int main() {
    // Test yêu cầu 1: Tạo mảng ngẫu nhiên
    cout << "=== YEU CAU 1: Tao mang ngau nhien ===" << endl;
    double** matrix = nullptr;
    int rows, cols;
    createRandomMatrix(matrix, rows, cols);
    cout << "Da tao ma tran " << rows << "x" << cols << endl;
    cout << endl;

    // Test yêu cầu 2: Xuất mảng
    cout << "=== YEU CAU 2: Xuat mang 2 chieu ===" << endl;
    printMatrix(matrix, rows, cols);
    cout << endl;

    // Test yêu cầu 3: Kiểm tra mảng có toàn âm
    cout << "=== YEU CAU 3: Kiem tra mang co toan am ===" << endl;
    bool allNegative = checkAllNegative(matrix, rows, cols);
    cout << "Ket qua: " << (allNegative ? "Mang toan am" : "Mang khong toan am") << endl;
    cout << endl;

    // Test yêu cầu 4: Đếm số nguyên tố
    cout << "=== YEU CAU 4: Dem cac so nguyen to ===" << endl;
    int primeCount = countPrimes(matrix, rows, cols);
    cout << "So luong so nguyen to trong mang: " << primeCount << endl;
    cout << endl;

    // Test yêu cầu 5: Tìm phần tử lớn nhất
    cout << "=== YEU CAU 5: Tim phan tu lon nhat ===" << endl;
    double maxValue = findMax(matrix, rows, cols);
    cout << "Phan tu lon nhat: " << fixed << setprecision(2) << maxValue << endl;
    cout << endl;

    // Test yêu cầu 6: Tìm phần tử chẵn nhỏ nhất
    cout << "=== YEU CAU 6: Tim phan tu chan nho nhat ===" << endl;
    double minEven = findMinEven(matrix, rows, cols);
    if (minEven != DBL_MAX) {
        cout << "Phan tu chan nho nhat: " << fixed << setprecision(2) << minEven << endl;
    } else {
        cout << "Khong tim thay phan tu chan nao" << endl;
    }
    cout << endl;

    // Test yêu cầu 7: Tìm các phần tử lẻ
    cout << "=== YEU CAU 7: Tim cac phan tu le ===" << endl;
    double* oddElements = nullptr;
    int oddCount = 0;
    findOddElements(matrix, rows, cols, oddElements, oddCount);
    if (oddCount > 0) {
        cout << "So luong phan tu le: " << oddCount << endl;
        cout << "Cac phan tu le: ";
        printArray(oddElements, oddCount);
        delete[] oddElements;
        oddElements = nullptr;
    } else {
        cout << "Khong co phan tu le nao" << endl;
    }
    cout << endl;

    // Test yêu cầu 8: Tìm phần tử lớn nhất trên từng dòng
    cout << "=== YEU CAU 8: Tim phan tu lon nhat tren tung dong ===" << endl;
    double* maxInRows = nullptr;
    findMaxInEachRow(matrix, rows, cols, maxInRows);
    cout << "Phan tu lon nhat tren tung dong: ";
    for (int i = 0; i < rows; i++) {
        cout << "Dong " << i + 1 << ": " << fixed << setprecision(2) << *(maxInRows + i);
        if (i < rows - 1) {
            cout << ", ";
        }
    }
    cout << endl;
    delete[] maxInRows;
    maxInRows = nullptr;
    cout << endl;

    // Giải phóng bộ nhớ
    deleteMatrix(matrix, rows);

    return 0;
}

