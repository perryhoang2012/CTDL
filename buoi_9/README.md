# 📚 Buổi 9: Thuật Toán Tìm Kiếm (Searching Algorithms)

## 🎯 Mục tiêu buổi học

- Hiểu và cài đặt thuật toán Tìm kiếm tuyến tính (Linear Search)
- Hiểu và cài đặt thuật toán Tìm kiếm nhị phân (Binary Search)
- So sánh hiệu suất các thuật toán tìm kiếm
- Tìm kiếm nội suy (Interpolation Search)

---

## 📖 1. Tìm Kiếm Tuyến Tính (Linear Search)

### 1.1 Ý tưởng

Duyệt **tuần tự từ đầu đến cuối** mảng, so sánh từng phần tử với giá trị cần tìm.

### 1.2 Thuật toán

```
LinearSearch(a[], n, value):
    FOR i = 0 TO n-1:
        IF a[i] == value:
            RETURN true
    RETURN false
```

### 1.3 Cài đặt

```cpp
bool linearSearch(int* a, int n, int value) {
    for (int i = 0; i < n; i++) {
        if (*(a + i) == value) {
            return true;   // Tìm thấy
        }
    }
    return false;          // Không tìm thấy
}
```

### 1.4 Minh họa

```
Mảng: [10, 35, 12, 18, 16, 20, 50, 32]
Tìm 18:

Bước 1: So sánh 10 với 18 → Không khớp
Bước 2: So sánh 35 với 18 → Không khớp
Bước 3: So sánh 12 với 18 → Không khớp
Bước 4: So sánh 18 với 18 → KHỚP! Trả về true

Số phép so sánh: 4
```

### 1.5 Độ phức tạp

| Trường hợp | Số phép so sánh        | Độ phức tạp |
| ---------- | ---------------------- | ----------- |
| Tốt nhất   | 1 (tìm thấy ở đầu)     | O(1)        |
| Xấu nhất   | n (cuối hoặc không có) | O(n)        |
| Trung bình | n/2                    | O(n)        |

### 1.6 Ưu/Nhược điểm

| Ưu điểm                        | Nhược điểm        |
| ------------------------------ | ----------------- |
| Đơn giản, dễ cài đặt           | Chậm với mảng lớn |
| Không yêu cầu sắp xếp          | Tìm kiếm O(n)     |
| Hoạt động với mọi kiểu dữ liệu | -                 |

---

## 📖 2. Tìm Kiếm Nhị Phân (Binary Search)

### 2.1 Điều kiện tiên quyết

**Mảng phải được sắp xếp** (tăng dần hoặc giảm dần)

### 2.2 Ý tưởng

1. So sánh giá trị cần tìm với **phần tử giữa**
2. Nếu bằng → Tìm thấy
3. Nếu nhỏ hơn → Tìm trong **nửa trái**
4. Nếu lớn hơn → Tìm trong **nửa phải**
5. Lặp lại cho đến khi tìm thấy hoặc khoảng tìm kiếm rỗng

### 2.3 Thuật toán

```
BinarySearch(a[], n, value):
    left = 0
    right = n - 1

    WHILE left <= right:
        m = (left + right) / 2

        IF a[m] == value:
            RETURN true
        ELSE IF value < a[m]:
            right = m - 1       // Tìm nửa trái
        ELSE:
            left = m + 1        // Tìm nửa phải

    RETURN false
```

### 2.4 Cài đặt (Cách 1: Dùng a[])

```cpp
bool binarySearch(int a[], int n, int value) {
    int left = 0;
    int right = n - 1;

    while (left <= right) {
        int m = (left + right) / 2;

        if (a[m] == value) {
            return true;          // Tìm thấy
        }
        if (value < a[m]) {
            right = m - 1;        // Tìm nửa trái
        } else {
            left = m + 1;         // Tìm nửa phải
        }
    }

    return false;                 // Không tìm thấy
}
```

### 2.5 Cài đặt (Cách 2: Dùng con trỏ)

```cpp
bool binarySearch2(int* a, int& n, int value) {
    int left = 0;
    int right = n - 1;

    while (left <= right) {
        int m = (left + right) / 2;

        if (*(a + m) == value) {
            return true;
        }
        if (value < *(a + m)) {
            right = m - 1;        // value < a[m]
        } else {
            left = m + 1;         // value > a[m]
        }
    }

    return false;
}
```

### 2.6 Minh họa

```
Mảng đã sắp xếp: [10, 12, 16, 18, 20, 32, 35, 50]
Index:             0   1   2   3   4   5   6   7
Tìm 35:

Bước 1:  left=0, right=7
         m = (0+7)/2 = 3
         a[3] = 18
         35 > 18 → left = 3+1 = 4

Bước 2:  left=4, right=7
         m = (4+7)/2 = 5
         a[5] = 32
         35 > 32 → left = 5+1 = 6

Bước 3:  left=6, right=7
         m = (6+7)/2 = 6
         a[6] = 35
         35 == 35 → Tìm thấy!

Số phép so sánh: 3 (so với Linear Search cần 7)
```

### 2.7 Độ phức tạp

| Trường hợp | Số phép so sánh | Độ phức tạp |
| ---------- | --------------- | ----------- |
| Tốt nhất   | 1 (ở giữa)      | O(1)        |
| Xấu nhất   | log₂(n)         | O(log n)    |
| Trung bình | log₂(n)         | O(log n)    |

### 2.8 So sánh với Linear Search

| n         | Linear Search | Binary Search |
| --------- | ------------- | ------------- |
| 16        | 16            | 4             |
| 256       | 256           | 8             |
| 1,024     | 1,024         | 10            |
| 1,000,000 | 1,000,000     | 20            |

---

## 📖 3. Tìm Kiếm Nội Suy (Interpolation Search)

### 3.1 Ý tưởng

Thay vì chọn phần tử giữa, **ước lượng vị trí** dựa trên giá trị cần tìm và phân bố dữ liệu.

### 3.2 Công thức

```
m = left + ((right - left) / (a[right] - a[left])) * (value - a[left])
```

### 3.3 Cài đặt

```cpp
bool binarySearch3(int* a, int& n, int value) {
    int left = 0;
    int right = n - 1;

    while (left <= right) {
        // Tránh chia cho 0
        if (*(a + right) == *(a + left)) {
            if (*(a + left) == value) return true;
            else return false;
        }

        // Công thức nội suy
        int m = left + ((right - left) / (*(a + right) - *(a + left)))
                     * (value - *(a + left));

        // Kiểm tra giới hạn
        if (m < left || m > right) {
            return false;
        }

        if (*(a + m) == value) {
            return true;
        }
        if (value < *(a + m)) {
            right = m - 1;
        } else {
            left = m + 1;
        }
    }

    return false;
}
```

### 3.4 Khi nào dùng Interpolation Search?

- Dữ liệu phân bố **đều** (uniform distribution)
- Kích thước mảng lớn
- Trong trường hợp tốt: O(log log n)

---

## 📖 4. Bài Tập Thực Hành

### 4.1 Tạo mảng ngẫu nhiên

```cpp
void initArray(int a[], int& n) {
    srand(time(0));
    n = 30 + rand() % 21;  // Random từ 30 đến 50 phần tử

    for (int i = 0; i < n; i++) {
        a[i] = 100 + rand() % 900;  // Random từ 100 đến 999
    }
}
```

### 4.2 Tạo mảng sắp xếp tăng dần (cho Binary Search)

```cpp
void initArray2(int a[], int& n) {
    srand(time(0));
    n = 30 + rand() % 21;

    a[0] = 100 + rand() % 31;  // Giá trị đầu: 100-130

    for (int i = 1; i < n; i++) {
        int delta = 1 + rand() % 15;  // Khoảng cách: 1-15
        a[i] = a[i - 1] + delta;       // Tăng dần
    }
}
```

### 4.3 In mảng

```cpp
void printArray(int a[], int n) {
    cout << "Mang co " << n << " phan tu: " << endl;
    for (int i = 0; i < n; i++) {
        cout << a[i] << endl;
    }
}
```

---

## 📖 5. Ví Dụ Sử Dụng Hoàn Chỉnh

```cpp
int main() {
    // Mảng không sắp xếp → dùng Linear Search
    int* a = new int[100];
    int n = 0;
    initArray(a, n);
    printArray(a, n);

    // Mảng đã sắp xếp → dùng Binary Search
    int* b = new int[100];
    int nb = 0;
    initArray2(b, nb);
    printArray(b, nb);

    // Test Linear Search
    cout << "\n=== LINEAR SEARCH ===" << endl;
    cout << "Tim 180 trong mang a: "
         << (linearSearch(a, n, 180) ? "co" : "khong co") << endl;
    cout << "Tim 200 trong mang a: "
         << (linearSearch(a, n, 200) ? "co" : "khong co") << endl;

    // Test Binary Search
    cout << "\n=== BINARY SEARCH ===" << endl;
    cout << "Tim 180 trong mang b: "
         << (binarySearch(b, nb, 180) ? "co" : "khong co") << endl;
    cout << "Tim 200 trong mang b: "
         << (binarySearch(b, nb, 200) ? "co" : "khong co") << endl;

    delete[] a;
    delete[] b;

    return 0;
}
```

---

## 📖 6. So Sánh Tổng Hợp Các Thuật Toán

| Thuật toán           | Yêu cầu sắp xếp | Best Case | Average      | Worst Case |
| -------------------- | --------------- | --------- | ------------ | ---------- |
| Linear Search        | Không           | O(1)      | O(n)         | O(n)       |
| Binary Search        | Có              | O(1)      | O(log n)     | O(log n)   |
| Interpolation Search | Có + đều        | O(1)      | O(log log n) | O(n)       |

---

## 📝 Tóm Tắt Các Hàm

| Hàm                          | Chức năng              | Yêu cầu          | Độ phức tạp  |
| ---------------------------- | ---------------------- | ---------------- | ------------ |
| `linearSearch(a, n, value)`  | Tìm tuyến tính         | Không            | O(n)         |
| `binarySearch(a, n, value)`  | Tìm nhị phân           | Mảng sắp xếp     | O(log n)     |
| `binarySearch2(a, n, value)` | Tìm nhị phân (con trỏ) | Mảng sắp xếp     | O(log n)     |
| `binarySearch3(a, n, value)` | Tìm nội suy            | Mảng sắp xếp đều | O(log log n) |

---

## 🔑 Các Điểm Cần Nhớ

1. **Linear Search** - Dùng khi mảng nhỏ hoặc không sắp xếp
2. **Binary Search** - Dùng khi mảng đã sắp xếp
3. **Điều kiện vòng lặp:** `left <= right` (không phải `<`)
4. **Công thức giữa:** `m = (left + right) / 2`
5. **Cập nhật biên:**
   - Nếu value < a[m] → `right = m - 1`
   - Nếu value > a[m] → `left = m + 1`

---

## ⚠️ Lưu Ý Quan Trọng

1. **Binary Search yêu cầu mảng đã sắp xếp** - Không hoạt động đúng nếu mảng chưa sắp xếp
2. **Tránh tràn số** - Với mảng rất lớn, dùng `m = left + (right - left) / 2` thay vì `(left + right) / 2`
3. **Interpolation Search** có thể rơi vào vòng lặp vô hạn nếu dữ liệu không phù hợp
4. **Kiểm tra giới hạn** khi dùng Interpolation Search

---

## 🎯 Bài Tập Tự Luyện

1. Viết hàm tìm kiếm trả về **vị trí** thay vì true/false
2. Viết hàm tìm **tất cả vị trí** của giá trị trong mảng
3. Sửa Binary Search để tìm phần tử **nhỏ nhất >= value**
4. Sửa Binary Search để tìm phần tử **lớn nhất <= value**
5. Đo thời gian chạy của Linear Search và Binary Search với các kích thước mảng khác nhau
