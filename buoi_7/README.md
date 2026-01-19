# 📚 Buổi 7: Bảng Băm (Hash Table)

## 🎯 Mục tiêu buổi học

- Hiểu khái niệm và nguyên lý hoạt động của Bảng Băm
- Cài đặt Hash Table với phương pháp Chaining (kết nối)
- Thiết kế hàm băm (Hash Function)
- Các thao tác: thêm, tìm kiếm trên Hash Table

---

## 📖 1. Khái Niệm Bảng Băm (Hash Table)

### 1.1 Định nghĩa

**Bảng băm (Hash Table)** là cấu trúc dữ liệu lưu trữ các cặp **key-value**, sử dụng **hàm băm** để ánh xạ key thành chỉ số trong mảng.

### 1.2 Ưu điểm

- **Tìm kiếm rất nhanh:** Trung bình O(1)
- **Thêm/Xóa nhanh:** Trung bình O(1)
- **Hiệu quả với dữ liệu lớn**

### 1.3 Thành phần chính

1. **Mảng Bucket:** Mảng chứa các "ngăn" (bucket)
2. **Hàm băm (Hash Function):** Chuyển key thành index
3. **Giải quyết đụng độ:** Khi 2 key có cùng index

### 1.4 Minh họa Hash Table

```
Hash Function: h(key) = key % 5

Thêm các số: 50, 73, 35, 36, 28

Bucket 0: 50 -> 35 (vì 50%5=0, 35%5=0)
Bucket 1: 36 (vì 36%5=1)
Bucket 2: (rỗng)
Bucket 3: 73 -> 28 (vì 73%5=3, 28%5=3)
Bucket 4: (rỗng)
```

---

## 📖 2. Cài Đặt Hash Table (Phương Pháp Chaining)

### 2.1 Định nghĩa Node (cho danh sách liên kết)

```cpp
struct Node {
    int data;
    Node* pNext;
};

Node* initNode(int value) {
    Node* p = new Node;
    p->data = value;
    p->pNext = NULL;
    return p;
}
```

### 2.2 Định nghĩa Bucket (mỗi ngăn là một danh sách liên kết)

```cpp
struct Bucket {
    Node* pHead;
    Node* pTail;
};

void initBucket(Bucket& b) {
    b.pHead = NULL;
    b.pTail = NULL;
}
```

### 2.3 Định nghĩa Hash Table (Cách 1: Kích thước cố định)

```cpp
const int SIZE = 5;  // Số bucket cố định

struct HashTable {
    Bucket bk[SIZE];  // Mảng các bucket
};

void initHashtable(HashTable& h) {
    for (int i = 0; i < SIZE; i++) {
        initBucket(h.bk[i]);
    }
}
```

### 2.4 Định nghĩa Hash Table (Cách 2: Kích thước động)

```cpp
struct HashTable {
    Bucket* bk;   // Con trỏ đến mảng bucket
    int size;     // Số lượng bucket
};

void initHashtable(HashTable& h, int size) {
    h.bk = new Bucket[size];
    h.size = size;

    for (int i = 0; i < size; i++) {
        initBucket(h.bk[i]);
    }
}
```

### 2.5 Định nghĩa Hash Table (Cách 3: Bucket lồng trong HashTable)

```cpp
const int SIZE = 5;

struct HashTable {
    struct Bucket {
        Node* pHead;
        Node* pTail;
    };
    Bucket bk[SIZE];
    int size;
};

void initHashtable(HashTable& h, int size) {
    for (int i = 0; i < size; i++) {
        h.bk[i].pHead = NULL;
        h.bk[i].pTail = NULL;
    }
    h.size = size;
}
```

---

## 📖 3. Hàm Băm (Hash Function)

### 3.1 Hàm băm cơ bản

```cpp
// Cách 1: Với SIZE cố định
int hashFunc(int value) {
    return abs(value) % SIZE;
}

// Cách 2: Với size động
int hashFunc(HashTable h, int value) {
    return abs(value) % h.size;
}
```

**Công thức phổ biến:** `hash(key) = |key| mod SIZE`

### 3.2 Giải thích

- `abs(value)`: Lấy giá trị tuyệt đối (để xử lý số âm)
- `% SIZE`: Lấy phần dư, đảm bảo kết quả trong [0, SIZE-1]

### 3.3 Ví dụ với SIZE = 5

| Key | Phép tính | Hash (Index) |
| --- | --------- | ------------ |
| 50  | 50 % 5    | 0            |
| 73  | 73 % 5    | 3            |
| 35  | 35 % 5    | 0            |
| 36  | 36 % 5    | 1            |
| 64  | 64 % 5    | 4            |
| 28  | 28 % 5    | 3            |

**Đụng độ (Collision):** 50 và 35 có cùng hash = 0; 73 và 28 có cùng hash = 3

---

## 📖 4. Thêm Phần Tử Vào Hash Table

### 4.1 Thêm node vào Bucket

```cpp
void addNodeBk(Bucket& b, Node* p) {
    if (b.pHead == NULL && b.pTail == NULL) {
        // Bucket rỗng
        b.pHead = p;
        b.pTail = p;
    } else {
        // Bucket có phần tử -> thêm vào cuối
        b.pTail->pNext = p;
        b.pTail = p;
    }
}
```

### 4.2 Thêm giá trị vào Hash Table

```cpp
void addHashtable(HashTable& h, int value) {
    // Bước 1: Tính hash để xác định vị trí bucket
    int key = hashFunc(h, value);

    // Bước 2: Thêm node vào bucket tương ứng
    addNodeBk(h.bk[key], initNode(value));
}
```

**Minh họa thêm giá trị:**

```
Thêm 50: hashFunc(50) = 0 → Bucket[0]: 50
Thêm 73: hashFunc(73) = 3 → Bucket[3]: 73
Thêm 35: hashFunc(35) = 0 → Bucket[0]: 50 -> 35 (đụng độ!)
Thêm 28: hashFunc(28) = 3 → Bucket[3]: 73 -> 28 (đụng độ!)
```

---

## 📖 5. Tìm Kiếm Trong Hash Table

### 5.1 Hàm tìm kiếm

```cpp
bool timGT(HashTable h, int value) {
    // Bước 1: Tính hash để xác định bucket cần tìm
    int i = hashFunc(h, value);

    // Bước 2: Duyệt danh sách liên kết trong bucket đó
    for (Node* p = h.bk[i].pHead; p != NULL; p = p->pNext) {
        if (p->data == value) {
            return true;  // Tìm thấy
        }
    }

    return false;  // Không tìm thấy
}
```

### 5.2 Phân tích độ phức tạp

| Trường hợp                     | Độ phức tạp |
| ------------------------------ | ----------- |
| Tốt nhất (bucket có 1 phần tử) | O(1)        |
| Trung bình                     | O(1 + n/m)  |
| Xấu nhất (tất cả vào 1 bucket) | O(n)        |

Trong đó: n = số phần tử, m = số bucket

### 5.3 Ví dụ tìm kiếm

```
Hash Table với SIZE = 5:
Bucket 0: 50 -> 35 -> 90
Bucket 1: 36 -> 21
Bucket 2: (rỗng)
Bucket 3: 73 -> 28 -> 53 -> 13
Bucket 4: 64

Tìm 53:
1. hashFunc(53) = 53 % 5 = 3
2. Duyệt Bucket[3]: 73 → 28 → 53 ✓ (Tìm thấy!)

Tìm 63:
1. hashFunc(63) = 63 % 5 = 3
2. Duyệt Bucket[3]: 73 → 28 → 53 → 13 → NULL ✗ (Không có!)
```

---

## 📖 6. In Hash Table

### 6.1 In một Bucket

```cpp
void printBK(Bucket bk) {
    for (Node* p = bk.pHead; p != NULL; p = p->pNext) {
        cout << p->data << " ";
    }
    cout << endl;
}
```

### 6.2 In toàn bộ Hash Table

```cpp
void printHashtable(HashTable h) {
    cout << "Hash table. size: " << h.size << endl;
    for (int i = 0; i < h.size; i++) {
        cout << "Bucket: " << i << "       ";
        printBK(h.bk[i]);
    }
}
```

**Kết quả mẫu:**

```
Hash table. size: 5
Bucket: 0       50 35 90
Bucket: 1       36 21
Bucket: 2
Bucket: 3       73 28 53 13
Bucket: 4       64
```

---

## 📖 7. Ví Dụ Sử Dụng Hoàn Chỉnh

```cpp
int main() {
    HashTable h;
    initHashtable(h, 5);

    // Thêm các giá trị: 50, 73, 35, 36, 64, 28, 90, 21, 53, 13
    addHashtable(h, 50);
    addHashtable(h, 73);
    addHashtable(h, 35);
    addHashtable(h, 36);
    addHashtable(h, 64);
    addHashtable(h, 28);
    addHashtable(h, 90);
    addHashtable(h, 21);
    addHashtable(h, 53);
    addHashtable(h, 13);

    // In bảng băm
    printHashtable(h);

    // Tìm kiếm
    cout << "Tim gia tri 53: " << (timGT(h, 53) ? "Co" : "Khong co") << endl;
    cout << "Tim gia tri 63: " << (timGT(h, 63) ? "Co" : "Khong co") << endl;

    return 0;
}
```

**Kết quả:**

```
Hash table. size: 5
Bucket: 0       50 35 90
Bucket: 1       36 21
Bucket: 2
Bucket: 3       73 28 53 13
Bucket: 4       64
Tim gia tri 53: Co
Tim gia tri 63: Khong co
```

---

## 📖 8. So Sánh Các Kích Thước Hash Table

```cpp
int main() {
    // Hash Table với size = 5
    HashTable h;
    initHashtable(h, 5);
    initData(h);
    printHashtable(h);

    // Hash Table với size = 7
    HashTable h2;
    initHashtable(h2, 7);
    initData(h2);
    printHashtable(h2);

    // Hash Table với size = 3
    HashTable h3;
    initHashtable(h3, 3);
    initData(h3);
    printHashtable(h3);

    return 0;
}
```

**Kết quả với size = 7:**

```
Hash table. size: 7
Bucket: 0       35 21
Bucket: 1       50 64
Bucket: 2       (rỗng)
Bucket: 3       73
Bucket: 4       53
Bucket: 5       (rỗng)
Bucket: 6       90 13
```

**Nhận xét:**

- Size lớn hơn → Ít đụng độ hơn → Tìm kiếm nhanh hơn
- Size nhỏ hơn → Nhiều đụng độ → Tìm kiếm chậm hơn
- Cần cân bằng giữa bộ nhớ và hiệu suất

---

## 📖 9. Các Phương Pháp Giải Quyết Đụng Độ

### 9.1 Chaining (Phương pháp được sử dụng trong bài)

- Mỗi bucket là một danh sách liên kết
- Các phần tử có cùng hash được thêm vào cùng danh sách
- **Ưu điểm:** Đơn giản, không giới hạn số phần tử
- **Nhược điểm:** Cần bộ nhớ cho con trỏ

### 9.2 Open Addressing (Địa chỉ mở)

- Khi đụng độ, tìm vị trí trống tiếp theo
- **Linear Probing:** h(k, i) = (h(k) + i) mod m
- **Quadratic Probing:** h(k, i) = (h(k) + i²) mod m
- **Double Hashing:** h(k, i) = (h₁(k) + i·h₂(k)) mod m

---

## 📝 Tóm Tắt Các Hàm Hash Table

| Hàm                      | Chức năng           | Độ phức tạp     |
| ------------------------ | ------------------- | --------------- |
| `initHashtable(h, size)` | Khởi tạo hash table | O(size)         |
| `hashFunc(h, value)`     | Tính hash           | O(1)            |
| `addHashtable(h, value)` | Thêm phần tử        | O(1) trung bình |
| `timGT(h, value)`        | Tìm kiếm            | O(1) trung bình |
| `printHashtable(h)`      | In hash table       | O(n)            |

---

## 🔑 Các Điểm Cần Nhớ

1. **Hàm băm** quyết định vị trí lưu trữ phần tử
2. **Đụng độ** xảy ra khi 2 key có cùng hash
3. **Chaining** giải quyết đụng độ bằng danh sách liên kết
4. **Tìm kiếm O(1)** chỉ khi hàm băm phân bố đều
5. **Chọn SIZE hợp lý** để giảm đụng độ (thường là số nguyên tố)

---

## ⚠️ Lưu Ý Quan Trọng

1. **Dùng `abs()`** để xử lý số âm trong hàm băm
2. **SIZE nên là số nguyên tố** để phân bố đều hơn
3. **Kiểm tra bucket rỗng** trước khi thêm node đầu tiên
4. **Khi tìm kiếm**, chỉ duyệt trong bucket tương ứng, không duyệt toàn bộ
5. **Load factor** (n/m) nên < 0.7 để hiệu suất tốt
