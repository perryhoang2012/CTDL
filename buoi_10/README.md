# 📚 Buổi 10: Thuật Toán Sắp Xếp (Sorting Algorithms)

## 🎯 Mục tiêu buổi học

- Hiểu và cài đặt thuật toán Selection Sort
- Hiểu và cài đặt thuật toán Insertion Sort
- So sánh hiệu suất các thuật toán sắp xếp
- Đo thời gian thực thi

---

## 📖 1. Selection Sort (Sắp xếp chọn)

### 1.1 Ý tưởng

1. Tìm phần tử **nhỏ nhất** trong mảng
2. **Đổi chỗ** với phần tử đầu tiên
3. Lặp lại với phần còn lại của mảng

### 1.2 Thuật toán

```
SelectionSort(a[], n):
    FOR i = 0 TO n-2:
        m = i                    // Giả sử a[i] là nhỏ nhất

        FOR j = i+1 TO n-1:      // Tìm vị trí phần tử nhỏ nhất
            IF a[j] < a[m]:
                m = j

        IF m != i:               // Nếu tìm được phần tử nhỏ hơn
            SWAP(a[i], a[m])     // Đổi chỗ
```

### 1.3 Cài đặt

```cpp
void selectionSort(int a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int m = i;  // Vị trí phần tử nhỏ nhất tạm thời

        // Tìm vị trí phần tử nhỏ nhất trong đoạn [i+1, n-1]
        for (int j = i + 1; j < n; j++) {
            if (a[j] < a[m]) {
                m = j;
            }
        }

        // Đổi chỗ nếu tìm được phần tử nhỏ hơn
        if (m != i) {
            swap(a[i], a[m]);
        }
    }
}
```

### 1.4 Minh họa từng bước

```
Mảng ban đầu: [5, 7, 8, 2, 3, 9, 4, 1, 6]

Lượt 1 (i=0): Tìm min trong [5,7,8,2,3,9,4,1,6] → min = 1 ở vị trí 7
              Đổi a[0] với a[7]
              Kết quả: [1, 7, 8, 2, 3, 9, 4, 5, 6]

Lượt 2 (i=1): Tìm min trong [7,8,2,3,9,4,5,6] → min = 2 ở vị trí 3
              Đổi a[1] với a[3]
              Kết quả: [1, 2, 8, 7, 3, 9, 4, 5, 6]

Lượt 3 (i=2): Tìm min trong [8,7,3,9,4,5,6] → min = 3 ở vị trí 4
              Đổi a[2] với a[4]
              Kết quả: [1, 2, 3, 7, 8, 9, 4, 5, 6]

Lượt 4 (i=3): Tìm min trong [7,8,9,4,5,6] → min = 4 ở vị trí 6
              Đổi a[3] với a[6]
              Kết quả: [1, 2, 3, 4, 8, 9, 7, 5, 6]

... tiếp tục ...

Kết quả cuối: [1, 2, 3, 4, 5, 6, 7, 8, 9]
```

### 1.5 Độ phức tạp

| Trường hợp | Số phép so sánh | Số phép đổi chỗ | Độ phức tạp |
| ---------- | --------------- | --------------- | ----------- |
| Tốt nhất   | n(n-1)/2        | 0               | O(n²)       |
| Xấu nhất   | n(n-1)/2        | n-1             | O(n²)       |
| Trung bình | n(n-1)/2        | n-1             | O(n²)       |

### 1.6 Đặc điểm

- ✅ **Đơn giản**, dễ hiểu
- ✅ **Ít hoán đổi** (tối đa n-1 lần)
- ❌ Luôn là O(n²) ngay cả với mảng đã sắp xếp
- ❌ **Không ổn định** (unstable) - thứ tự tương đối có thể thay đổi

---

## 📖 2. Insertion Sort (Sắp xếp chèn)

### 2.1 Ý tưởng

1. Xem phần tử đầu tiên là "đã sắp xếp"
2. Lấy phần tử tiếp theo, **chèn vào đúng vị trí** trong phần đã sắp xếp
3. Lặp lại cho đến khi hết mảng

**Giống như:** Sắp xếp bài tú lơ khơ trên tay

### 2.2 Thuật toán

```
InsertionSort(a[], n):
    FOR i = 1 TO n-1:
        item = a[i]              // Phần tử cần chèn
        j = i - 1

        WHILE j >= 0 AND a[j] > item:
            a[j+1] = a[j]        // Dịch phải để tạo chỗ trống
            j = j - 1

        a[j+1] = item            // Chèn vào vị trí đúng
```

### 2.3 Cài đặt

```cpp
void insertionSort(int a[], int n) {
    for (int i = 1; i < n; i++) {
        int item = a[i];  // Lưu phần tử cần chèn
        int j;

        // Tìm vị trí chèn và dịch các phần tử lớn hơn sang phải
        for (j = i - 1; j >= 0; j--) {
            if (a[j] < item) {
                break;             // Tìm được vị trí chèn
            }
            a[j + 1] = a[j];      // Dịch sang phải
        }

        a[j + 1] = item;          // Chèn vào vị trí đúng
    }
}
```

### 2.4 Minh họa từng bước

```
Mảng ban đầu: [5, 7, 8, 2, 3, 9, 4, 1, 6]
              [sorted | unsorted]

Lượt 1 (i=1): item = 7
              [5] đã sắp xếp
              7 > 5 → không cần dịch
              Kết quả: [5, 7 | 8, 2, 3, 9, 4, 1, 6]

Lượt 2 (i=2): item = 8
              [5, 7] đã sắp xếp
              8 > 7 → không cần dịch
              Kết quả: [5, 7, 8 | 2, 3, 9, 4, 1, 6]

Lượt 3 (i=3): item = 2
              [5, 7, 8] đã sắp xếp
              2 < 8 → dịch 8 sang phải: [5, 7, _, 8]
              2 < 7 → dịch 7 sang phải: [5, _, 7, 8]
              2 < 5 → dịch 5 sang phải: [_, 5, 7, 8]
              Chèn 2 vào đầu
              Kết quả: [2, 5, 7, 8 | 3, 9, 4, 1, 6]

Lượt 4 (i=4): item = 3
              3 < 8, 7, 5 → dịch sang phải
              3 > 2 → dừng
              Chèn 3 sau 2
              Kết quả: [2, 3, 5, 7, 8 | 9, 4, 1, 6]

... tiếp tục ...

Kết quả cuối: [1, 2, 3, 4, 5, 6, 7, 8, 9]
```

### 2.5 Độ phức tạp

| Trường hợp            | Số phép so sánh | Số phép dịch chuyển | Độ phức tạp |
| --------------------- | --------------- | ------------------- | ----------- |
| Tốt nhất (đã sắp xếp) | n-1             | 0                   | **O(n)**    |
| Xấu nhất (ngược)      | n(n-1)/2        | n(n-1)/2            | O(n²)       |
| Trung bình            | n(n-1)/4        | n(n-1)/4            | O(n²)       |

### 2.6 Đặc điểm

- ✅ **Nhanh với mảng gần sắp xếp** - O(n)
- ✅ **Ổn định** (stable) - giữ thứ tự tương đối
- ✅ **Hiệu quả với mảng nhỏ**
- ✅ **Online** - có thể sắp xếp khi dữ liệu đến
- ❌ Chậm với mảng lớn ngẫu nhiên

---

## 📖 3. Đo Thời Gian Thực Thi

### 3.1 Sử dụng `clock()` từ thư viện `<ctime>`

```cpp
#include <ctime>

void timeSelectionSort(int a[], int n) {
    clock_t start = clock();          // Bắt đầu đo
    selectionSort(a, n);
    clock_t end = clock();            // Kết thúc đo

    double time = (double)(end - start) / CLOCKS_PER_SEC;
    cout << "Thoi gian thuc hien: " << time << " giay" << endl;
}

void timeInsertionSort(int a[], int n) {
    clock_t start = clock();
    insertionSort(a, n);
    clock_t end = clock();

    double time = (double)(end - start) / CLOCKS_PER_SEC;
    cout << "Thoi gian thuc hien: " << time << " giay" << endl;
}
```

### 3.2 Giải thích

- `clock()`: Trả về số "ticks" CPU từ khi chương trình bắt đầu
- `CLOCKS_PER_SEC`: Số ticks trong 1 giây
- `(end - start) / CLOCKS_PER_SEC`: Thời gian tính bằng giây

---

## 📖 4. Ví Dụ Sử Dụng Hoàn Chỉnh

```cpp
#include <iostream>
#include <ctime>
using namespace std;

void selectionSort(int a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int m = i;
        for (int j = i + 1; j < n; j++) {
            if (a[j] < a[m])
                m = j;
        }
        if (m != i) {
            swap(a[i], a[m]);
        }
    }
}

void insertionSort(int a[], int n) {
    for (int i = 1; i < n; i++) {
        int item = a[i];
        int j;
        for (j = i - 1; j >= 0; j--) {
            if (a[j] < item)
                break;
            a[j + 1] = a[j];
        }
        a[j + 1] = item;
    }
}

void inMang(int a[], int n) {
    for (int i = 0; i < n; i++) {
        cout << a[i] << " ";
    }
    cout << endl << endl;
}

int main() {
    int a[] = {5, 7, 8, 2, 3, 9, 4, 1, 6};
    int n = 9;

    cout << "Mang ban dau: ";
    inMang(a, n);

    // Test Selection Sort
    cout << "Selection Sort:" << endl;
    clock_t start = clock();
    selectionSort(a, n);
    clock_t end = clock();
    cout << "Thoi gian: " << (double)(end - start) / CLOCKS_PER_SEC << " giay" << endl;

    cout << "Mang sau Selection Sort: ";
    inMang(a, n);

    // Reset mảng để test Insertion Sort
    int b[] = {5, 7, 8, 2, 3, 9, 4, 1, 6};

    cout << "Insertion Sort:" << endl;
    start = clock();
    insertionSort(b, n);
    end = clock();
    cout << "Thoi gian: " << (double)(end - start) / CLOCKS_PER_SEC << " giay" << endl;

    cout << "Mang sau Insertion Sort: ";
    inMang(b, n);

    return 0;
}
```

**Kết quả:**

```
Mang ban dau: 5 7 8 2 3 9 4 1 6

Selection Sort:
Thoi gian: 0.000001 giay
Mang sau Selection Sort: 1 2 3 4 5 6 7 8 9

Insertion Sort:
Thoi gian: 0.000001 giay
Mang sau Insertion Sort: 1 2 3 4 5 6 7 8 9
```

---

## 📖 5. So Sánh Selection Sort và Insertion Sort

| Tiêu chí         | Selection Sort         | Insertion Sort       |
| ---------------- | ---------------------- | -------------------- |
| Ý tưởng          | Chọn nhỏ nhất, đổi chỗ | Chèn vào đúng vị trí |
| Tốt nhất         | O(n²)                  | **O(n)**             |
| Xấu nhất         | O(n²)                  | O(n²)                |
| Trung bình       | O(n²)                  | O(n²)                |
| Số hoán đổi      | Ít (max n-1)           | Nhiều                |
| Ổn định          | Không                  | **Có**               |
| Mảng gần sắp xếp | Không tối ưu           | **Rất tốt**          |
| Bộ nhớ           | O(1)                   | O(1)                 |

---

## 📖 6. Các Thuật Toán Sắp Xếp Khác (Tham khảo)

| Thuật toán     | Best       | Average    | Worst      | Ổn định |
| -------------- | ---------- | ---------- | ---------- | ------- |
| Bubble Sort    | O(n)       | O(n²)      | O(n²)      | Có      |
| Selection Sort | O(n²)      | O(n²)      | O(n²)      | Không   |
| Insertion Sort | O(n)       | O(n²)      | O(n²)      | Có      |
| Merge Sort     | O(n log n) | O(n log n) | O(n log n) | Có      |
| Quick Sort     | O(n log n) | O(n log n) | O(n²)      | Không   |
| Heap Sort      | O(n log n) | O(n log n) | O(n log n) | Không   |

---

## 📝 Tóm Tắt Các Hàm

| Hàm                       | Chức năng              | Độ phức tạp      |
| ------------------------- | ---------------------- | ---------------- |
| `selectionSort(a, n)`     | Sắp xếp chọn           | O(n²)            |
| `insertionSort(a, n)`     | Sắp xếp chèn           | O(n²), O(n) best |
| `inMang(a, n)`            | In mảng                | O(n)             |
| `timeSelectionSort(a, n)` | Đo thời gian Selection | -                |
| `timeInsertionSort(a, n)` | Đo thời gian Insertion | -                |

---

## 🔑 Các Điểm Cần Nhớ

### Selection Sort:

1. Tìm **phần tử nhỏ nhất** trong phần chưa sắp xếp
2. **Đổi chỗ** với phần tử đầu tiên của phần chưa sắp xếp
3. Luôn là **O(n²)**, kể cả mảng đã sắp xếp

### Insertion Sort:

1. Duyệt từ phần tử thứ 2
2. **Chèn** vào vị trí đúng trong phần đã sắp xếp
3. **O(n)** với mảng đã sắp xếp (best case)
4. **Ổn định** - giữ thứ tự tương đối của các phần tử bằng nhau

---

## ⚠️ Lưu Ý Quan Trọng

1. **Selection Sort** phù hợp khi chi phí hoán đổi cao
2. **Insertion Sort** phù hợp với mảng nhỏ hoặc gần sắp xếp
3. **Với mảng lớn**, nên dùng Quick Sort, Merge Sort, hoặc Heap Sort
4. **Đo thời gian** với mảng nhỏ có thể không chính xác do overhead
5. **swap(a, b)** là hàm có sẵn trong thư viện `<algorithm>`

---

## 🎯 Bài Tập Tự Luyện

1. Sửa Selection Sort để sắp xếp **giảm dần**
2. Sửa Insertion Sort để sắp xếp **giảm dần**
3. Đếm số phép so sánh và hoán đổi trong mỗi thuật toán
4. So sánh thời gian chạy với mảng 10000, 50000, 100000 phần tử
5. Cài đặt **Bubble Sort** và so sánh với 2 thuật toán trên
6. Kiểm tra tính ổn định của thuật toán với các phần tử trùng
