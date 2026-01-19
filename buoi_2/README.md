# 📚 Buổi 2: Mảng Một Chiều và Mảng Hai Chiều

## 🎯 Mục tiêu buổi học

- Hiểu về mảng động và cách cấp phát bộ nhớ
- Thao tác với mảng một chiều bằng con trỏ
- Các thuật toán cơ bản trên mảng: tìm kiếm, kiểm tra, đếm
- Làm việc với mảng hai chiều (ma trận)
- Quản lý dữ liệu với struct kết hợp mảng

---

## 📖 1. Mảng Động Một Chiều

### 1.1 Cấp phát mảng động

```cpp
// Cấp phát mảng động với n phần tử
int* a = new int[10];  // Mảng 10 phần tử kiểu int
double* b = new double[100];  // Mảng 100 phần tử kiểu double

// QUAN TRỌNG: Giải phóng bộ nhớ khi không dùng nữa
delete[] a;  // Lưu ý: dùng delete[] cho mảng
delete[] b;

// Gán nullptr sau khi delete để tránh dangling pointer
a = nullptr;
b = nullptr;
```

### 1.2 Truy cập phần tử mảng bằng con trỏ

```cpp
int* a = new int[10];
int n = 6;

// Hai cách truy cập tương đương
a[0] = 5;        // Cách thông thường
*(a + 0) = 5;    // Cách dùng con trỏ (tương đương)

*(a + 1) = 3;    // Tương đương a[1] = 3
*(a + 2) = 7;    // Tương đương a[2] = 7
```

**Giải thích:** `*(a + i)` nghĩa là lấy giá trị tại địa chỉ `a` cộng thêm `i` đơn vị (mỗi đơn vị = sizeof(int))

---

## 📖 2. Các Hàm Cơ Bản Trên Mảng

### 2.1 Khởi tạo dữ liệu cho mảng

```cpp
void initDataArray(int* b, int& m) {
    *b = 5;           // b[0] = 5
    *(b + 1) = 3;     // b[1] = 3
    *(b + 2) = 7;     // b[2] = 7
    *(b + 3) = 5;     // b[3] = 5
    *(b + 4) = 9;     // b[4] = 9
    *(b + 5) = 1;     // b[5] = 1
    m = 6;  // Cập nhật số phần tử
}
```

### 2.2 In mảng ra màn hình

```cpp
void printArray(int* a, int n) {
    for (int i = 0; i < n; i++) {
        cout << *(a + i) << " ";
    }
    cout << endl;
}
```

### 2.3 Tạo mảng ngẫu nhiên không trùng lặp

```cpp
void createRandomArray(int*& a, int& n) {
    srand(time(0));
    n = 8 + rand() % (15 - 8 + 1);  // Random từ 8 đến 15 phần tử
    a = new int[n];

    for (int i = 0; i < n; i++) {
        int value;
        bool isDuplicate;

        do {
            value = -369 + rand() % (369 - (-369) + 1);  // Random từ -369 đến 369
            isDuplicate = false;

            // Kiểm tra trùng lặp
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
```

### 2.4 Tạo mảng đối xứng

```cpp
void createSymmetricArray(int*& a, int& n) {
    srand(time(0));
    n = 8 + rand() % 8;  // Random từ 8 đến 15
    a = new int[n];

    int half = n / 2;

    // Tạo nửa đầu
    for (int i = 0; i < half; i++) {
        *(a + i) = -51 + rand() % 130;  // Random từ -51 đến 78
    }

    // Nếu lẻ, tạo phần tử giữa
    if (n % 2 == 1) {
        *(a + half) = -51 + rand() % 130;
    }

    // Đối xứng nửa sau
    for (int i = 0; i < half; i++) {
        *(a + n - 1 - i) = *(a + i);
    }
}
```

---

## 📖 3. Các Thuật Toán Kiểm Tra Trên Mảng

### 3.1 Kiểm tra mảng toàn dương

```cpp
bool checkAllPositive(int* a, int n) {
    for (int i = 0; i < n; i++) {
        if (*(a + i) <= 0) {  // Nếu gặp số không dương
            return false;
        }
    }
    return true;  // Tất cả đều dương
}
```

**Cách hoạt động:**

- Duyệt qua từng phần tử
- Nếu gặp phần tử ≤ 0 → trả về `false` ngay
- Nếu duyệt hết → trả về `true`

### 3.2 Kiểm tra mảng đối xứng

```cpp
bool isSymmetric(int* a, int n) {
    for (int i = 0; i < n / 2; i++) {
        if (*(a + i) != *(a + n - 1 - i)) {
            return false;
        }
    }
    return true;
}
```

**Cách hoạt động:**

- So sánh phần tử thứ `i` với phần tử thứ `n-1-i`
- Chỉ cần duyệt nửa mảng

```
Index:      0   1   2   3   4
Giá trị:    1   2   3   2   1
So sánh:    0↔4, 1↔3 (2 đã ở giữa)
```

### 3.3 Kiểm tra mảng tăng dần

```cpp
bool isAscending(int* a, int n) {
    for (int i = 0; i < n - 1; i++) {
        if (*(a + i) >= *(a + i + 1)) {  // Phần tử sau phải lớn hơn
            return false;
        }
    }
    return true;
}
```

### 3.4 Kiểm tra mảng con

```cpp
bool isSubArray(int* a, int n, int* b, int m) {
    if (n > m) return false;  // Mảng con không thể lớn hơn mảng cha
    if (n == 0) return true;  // Mảng rỗng là con của mọi mảng

    for (int i = 0; i <= m - n; i++) {
        bool found = true;
        for (int j = 0; j < n; j++) {
            if (*(b + i + j) != *(a + j)) {
                found = false;
                break;
            }
        }
        if (found) return true;
    }
    return false;
}
```

---

## 📖 4. Kiểm Tra Số Nguyên Tố và Số Chính Phương

### 4.1 Hàm kiểm tra số nguyên tố

```cpp
bool isPrime(int x) {
    if (x < 2) return false;
    if (x == 2) return true;
    if (x % 2 == 0) return false;  // Loại số chẵn

    for (int i = 3; i * i <= x; i += 2) {  // Chỉ kiểm tra số lẻ
        if (x % i == 0) return false;
    }
    return true;
}
```

**Tối ưu:**

- Chỉ kiểm tra đến √x (vì nếu x = a × b, một trong hai phải ≤ √x)
- Chỉ kiểm tra số lẻ (vì số chẵn > 2 không thể là số nguyên tố)

### 4.2 Hàm kiểm tra số chính phương

```cpp
bool isPerfectSquare(int x) {
    if (x < 0) return false;
    int sqrtX = (int)sqrt(x);
    return sqrtX * sqrtX == x;
}
```

**Số chính phương:** là số có căn bậc hai là số nguyên (1, 4, 9, 16, 25, ...)

### 4.3 Tìm các số nguyên tố trong mảng

```cpp
void findPrimes(int* a, int n, int*& result, int& count) {
    // Bước 1: Đếm số lượng số nguyên tố
    count = 0;
    for (int i = 0; i < n; i++) {
        if (isPrime(*(a + i))) count++;
    }

    // Bước 2: Cấp phát và lưu kết quả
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
```

---

## 📖 5. Các Hàm Tìm Kiếm và Đếm

### 5.1 Tìm vị trí phần tử trong mảng

```cpp
int findValue(int* a, int n, int value) {
    for (int i = 0; i < n; i++) {
        if (*(a + i) == value) {
            return i;  // Trả về vị trí tìm thấy
        }
    }
    return -1;  // Không tìm thấy
}
```

### 5.2 Đếm số lần xuất hiện của phần tử

```cpp
int countOccurrences(int* a, int n, int value) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        if (*(a + i) == value) count++;
    }
    return count;
}
```

### 5.3 Tìm phần tử lớn nhất và nhỏ nhất

```cpp
int findMax(int* a, int n) {
    int max = *(a + 0);
    for (int i = 1; i < n; i++) {
        if (*(a + i) > max) max = *(a + i);
    }
    return max;
}

int findMin(int* a, int n) {
    int min = *(a + 0);
    for (int i = 1; i < n; i++) {
        if (*(a + i) < min) min = *(a + i);
    }
    return min;
}
```

### 5.4 Tìm phần tử lớn thứ 2

```cpp
int findSecondLargest(int* a, int n) {
    if (n < 2) return -1;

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
```

---

## 📖 6. Các Hàm Biến Đổi Mảng

### 6.1 Đảo ngược mảng

```cpp
void reverseArray(int* a, int n) {
    for (int i = 0; i < n / 2; i++) {
        int temp = *(a + i);
        *(a + i) = *(a + n - 1 - i);
        *(a + n - 1 - i) = temp;
    }
}
```

**Minh họa:**

```
Trước: [1, 2, 3, 4, 5]
       ↓
Sau:   [5, 4, 3, 2, 1]

Hoán đổi: 1↔5, 2↔4, 3 giữ nguyên
```

### 6.2 Tính tổng các số dương

```cpp
int sumPositiveNumbers(int* a, int n) {
    int sum = 0;
    for (int i = 0; i < n; i++) {
        if (*(a + i) > 0) sum += *(a + i);
    }
    return sum;
}
```

### 6.3 Tìm các cặp có tổng bằng K

```cpp
void findPairsWithSum(int* a, int n, int K, int*& result, int& count) {
    // Đếm số cặp
    count = 0;
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (*(a + i) + *(a + j) == K) count++;
        }
    }

    // Cấp phát và lưu kết quả (mỗi cặp 2 phần tử)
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
    }
}
```

---

## 📖 7. Mảng Hai Chiều (Ma Trận)

### 7.1 Cấp phát mảng 2 chiều động

```cpp
void createRandomMatrix(double**& a, int& rows, int& cols) {
    srand(time(0));
    rows = 4 + rand() % 9;  // 4 đến 12 dòng
    cols = 4 + rand() % 9;  // 4 đến 12 cột

    // Cấp phát mảng con trỏ (mỗi con trỏ là một dòng)
    a = new double*[rows];
    for (int i = 0; i < rows; i++) {
        *(a + i) = new double[cols];  // Mỗi dòng là một mảng
    }

    // Tạo giá trị ngẫu nhiên
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            *(*(a + i) + j) = -39.0 + (rand() % 119) + (rand() % 100) / 100.0;
        }
    }
}
```

### 7.2 Truy cập phần tử mảng 2 chiều

```cpp
// Hai cách tương đương
a[i][j]          // Cách thông thường
*(*(a + i) + j)  // Cách dùng con trỏ
```

### 7.3 In ma trận

```cpp
void printMatrix(double** a, int rows, int cols) {
    cout << "Ma tran " << rows << "x" << cols << ":" << endl;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << setw(8) << fixed << setprecision(2) << *(*(a + i) + j) << " ";
        }
        cout << endl;
    }
}
```

### 7.4 Tìm phần tử lớn nhất mỗi dòng

```cpp
void findMaxInEachRow(double** a, int rows, int cols, double*& result) {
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
```

### 7.5 Giải phóng bộ nhớ mảng 2 chiều

```cpp
void deleteMatrix(double**& a, int rows) {
    if (a != nullptr) {
        for (int i = 0; i < rows; i++) {
            delete[] *(a + i);      // Xóa từng dòng
            *(a + i) = nullptr;
        }
        delete[] a;                 // Xóa mảng con trỏ
        a = nullptr;
    }
}
```

---

## 📖 8. Quản Lý Nhân Viên (Struct + Mảng)

### 8.1 Định nghĩa struct Nhân viên

```cpp
struct Employee {
    char maNV[20];        // Mã nhân viên
    char hoTen[50];       // Họ tên
    double luongCoBan;    // Lương cơ bản
    int soNgayLam;        // Số ngày làm việc
    double luongThang;    // Lương hằng tháng
};
```

### 8.2 Tính lương nhân viên

```cpp
void calculateSalary(Employee& emp) {
    // Bước 1: Tính lương tháng cơ bản
    emp.luongThang = emp.luongCoBan + emp.soNgayLam * 180000.0;

    // Bước 2: Thưởng 5% nếu lương > 8 triệu
    if (emp.luongThang > 8000000.0) {
        emp.luongThang *= 1.05;
    }

    // Bước 3: Phụ cấp 10% nếu lương cơ bản < 5 triệu
    if (emp.luongCoBan < 5000000.0) {
        emp.luongThang *= 1.10;
    }
}
```

### 8.3 Tìm nhân viên theo mã

```cpp
Employee* findEmployeeByID(Employee* employees, int n, const char* maNV) {
    for (int i = 0; i < n; i++) {
        if (strcmp((employees + i)->maNV, maNV) == 0) {
            return (employees + i);  // Trả về con trỏ đến nhân viên
        }
    }
    return nullptr;  // Không tìm thấy
}
```

### 8.4 Tìm nhân viên lương cao nhất/thấp nhất

```cpp
Employee* findHighestBasicSalary(Employee* employees, int n) {
    if (n == 0) return nullptr;

    Employee* highest = employees;
    for (int i = 1; i < n; i++) {
        if ((employees + i)->luongCoBan > highest->luongCoBan) {
            highest = (employees + i);
        }
    }
    return highest;
}
```

---

## 📝 Tóm Tắt Kiến Thức

| Khái niệm        | Cú pháp           | Ý nghĩa               |
| ---------------- | ----------------- | --------------------- |
| Cấp phát mảng    | `new int[n]`      | Cấp phát n phần tử    |
| Giải phóng mảng  | `delete[] a`      | Giải phóng bộ nhớ     |
| Truy cập phần tử | `*(a + i)`        | Tương đương `a[i]`    |
| Mảng 2 chiều     | `*(*(a + i) + j)` | Tương đương `a[i][j]` |

---

## ⚠️ Lưu Ý Quan Trọng

1. **Luôn dùng `delete[]`** cho mảng (không phải `delete`)
2. **Gán `nullptr`** sau khi delete để tránh lỗi
3. **Kiểm tra giá trị trả về** của các hàm tìm kiếm
4. **Truyền tham chiếu `int& n`** khi muốn thay đổi số phần tử
5. **Truyền tham chiếu con trỏ `int*& a`** khi muốn thay đổi địa chỉ mảng
