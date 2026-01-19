# 📚 Buổi 6: Ngăn Xếp (Stack) và Bài Toán Tháp Hà Nội

## 🎯 Mục tiêu buổi học

- Hiểu cấu trúc và nguyên lý hoạt động của Stack
- Cài đặt Stack bằng danh sách liên kết
- Ứng dụng Stack: Đổi số thập phân sang nhị phân
- Giải bài toán Tháp Hà Nội (Tower of Hanoi)

---

## 📖 1. Khái Niệm Ngăn Xếp (Stack)

### 1.1 Định nghĩa

**Ngăn xếp (Stack)** là cấu trúc dữ liệu hoạt động theo nguyên tắc **LIFO** (Last In First Out):

- Phần tử vào sau ra trước
- Chỉ thao tác ở một đầu gọi là **đỉnh (Top)**

### 1.2 Minh họa Stack

```
   Thêm vào (Push)    Lấy ra (Pop)
         ↓                 ↑
    +--------+
    |   30   | ← Top (đỉnh)
    +--------+
    |   20   |
    +--------+
    |   10   |
    +--------+
```

### 1.3 So sánh Stack và Queue

| Tiêu chí      | Stack (LIFO)         | Queue (FIFO)          |
| ------------- | -------------------- | --------------------- |
| Nguyên tắc    | Vào sau ra trước     | Vào trước ra trước    |
| Thêm          | Push (đỉnh)          | Enqueue (cuối)        |
| Lấy           | Pop (đỉnh)           | Dequeue (đầu)         |
| Ví dụ thực tế | Chồng đĩa, undo/redo | Xếp hàng, hàng đợi in |

### 1.4 Ứng dụng của Stack

- **Undo/Redo** trong các ứng dụng
- **Function call stack** trong lập trình
- **Đánh giá biểu thức** (postfix, prefix)
- **Kiểm tra ngoặc đóng mở**
- **Duyệt cây DFS** (Depth-First Search)
- **Đổi cơ số**

---

## 📖 2. Cài Đặt Stack Bằng Danh Sách Liên Kết

### 2.1 Định nghĩa Node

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

### 2.2 Định nghĩa Stack

```cpp
struct Stack {
    Node* pTop;  // Con trỏ đến đỉnh stack
};

void initStack(Stack& s) {
    s.pTop = NULL;  // Stack rỗng
}
```

**Chú ý:** Stack chỉ cần 1 con trỏ `pTop` (khác với List có pHead và pTail)

---

## 📖 3. Các Thao Tác Cơ Bản Trên Stack

### 3.1 Kiểm tra Stack rỗng

```cpp
bool isEmpty(const Stack& s) {
    return s.pTop == nullptr;
}
```

### 3.2 Thao tác Push (Đẩy vào đỉnh)

```cpp
void pushStack(Stack& s, Node* p) {
    if (s.pTop != NULL) {
        p->pNext = s.pTop;  // Node mới trỏ đến đỉnh cũ
    }
    s.pTop = p;             // Cập nhật đỉnh mới
}
```

**Minh họa Push:**

```
Trước:     pTop -> [20] -> [10] -> NULL

Push(30):  pTop -> [30] -> [20] -> [10] -> NULL
                    ↑
               Node mới

Các bước:
1. p->pNext = s.pTop (30 trỏ đến 20)
2. s.pTop = p (pTop trỏ đến 30)
```

**Độ phức tạp: O(1)**

### 3.3 Thao tác Pop (Lấy ra từ đỉnh)

```cpp
void popStack(Stack& s) {
    if (s.pTop == NULL) {
        return;  // Stack rỗng
    }

    Node* p = s.pTop;        // Lưu địa chỉ node đỉnh
    s.pTop = p->pNext;       // Di chuyển pTop xuống node tiếp theo
    delete p;                // Giải phóng node cũ
}
```

**Minh họa Pop:**

```
Trước:     pTop -> [30] -> [20] -> [10] -> NULL
                    ↑
                    p (sẽ bị xóa)

Sau:       pTop -> [20] -> [10] -> NULL
           30 đã được lấy ra và xóa
```

**Độ phức tạp: O(1)**

### 3.4 Pop với trả về kết quả (bool)

```cpp
bool popStack(Stack& s) {
    if (s.pTop == nullptr) {
        return false;  // Không thể pop từ stack rỗng
    }

    Node* p = s.pTop;
    s.pTop = p->pNext;
    delete p;
    return true;
}
```

### 3.5 In Stack

```cpp
void printStack(Stack s) {
    cout << "Stack s = pTop << ";
    for (Node* p = s.pTop; p != NULL; p = p->pNext) {
        cout << p->data << "  ";
    }
    cout << ">>" << endl;
}
```

**Kết quả:** `Stack s = pTop << 30  20  10  >>`

### 3.6 Xóa toàn bộ Stack

```cpp
void clearStack(Stack& s) {
    while (!isEmpty(s)) {
        popStack(s);
    }
}
```

---

## 📖 4. Ứng Dụng: Đổi Số Thập Phân Sang Nhị Phân

### 4.1 Thuật toán

1. Chia số cho 2, lưu số dư vào Stack
2. Lặp lại cho đến khi thương = 0
3. Pop từ Stack để lấy kết quả (ngược lại thứ tự đẩy vào)

### 4.2 Minh họa: Đổi 100 sang nhị phân

```
100 / 2 = 50, dư 0  → Push(0)
50 / 2 = 25, dư 0   → Push(0)
25 / 2 = 12, dư 1   → Push(1)
12 / 2 = 6, dư 0    → Push(0)
6 / 2 = 3, dư 0     → Push(0)
3 / 2 = 1, dư 1     → Push(1)
1 / 2 = 0, dư 1     → Push(1)

Stack: pTop << 1  1  0  0  1  0  0 >>
Kết quả: 1100100₂
```

### 4.3 Code cài đặt

```cpp
int main() {
    Stack s;
    initStack(s);

    int val = 100;
    while (val != 0) {
        pushStack(s, initNode(val % 2));  // Push số dư
        val = val / 2;                    // Lấy thương
    }

    printStack(s);  // In kết quả nhị phân

    return 0;
}
```

**Kết quả:** `Stack s = pTop << 1  1  0  0  1  0  0 >>`

---

## 📖 5. Bài Toán Tháp Hà Nội (Tower of Hanoi)

### 5.1 Mô tả bài toán

- Có 3 cột: A (nguồn), B (phụ), C (đích)
- Có n đĩa với kích thước khác nhau, ban đầu ở cột A
- **Mục tiêu:** Di chuyển tất cả đĩa từ A sang C
- **Quy tắc:**
  1. Mỗi lần chỉ di chuyển 1 đĩa
  2. Không được đặt đĩa lớn lên đĩa nhỏ

### 5.2 Minh họa

```
Trạng thái ban đầu:
    |          |          |
   [1]         |          |
  [--2--]      |          |
 [---3---]     |          |
─────────────────────────────────
   Cột A     Cột B     Cột C

Trạng thái kết thúc:
    |          |          |
    |          |         [1]
    |          |       [--2--]
    |          |      [---3---]
─────────────────────────────────
   Cột A     Cột B     Cột C
```

### 5.3 Cài đặt bằng 3 Stack

```cpp
struct Stack {
    Node* pTop;
};

void initStack(Stack& s) {
    s.pTop = nullptr;
}

bool isEmpty(const Stack& s) {
    return s.pTop == nullptr;
}

void pushStack(Stack& s, Node* p) {
    if (s.pTop != nullptr) {
        p->pNext = s.pTop;
    }
    s.pTop = p;
}

bool popStack(Stack& s) {
    if (s.pTop == nullptr) {
        return false;
    }
    Node* p = s.pTop;
    s.pTop = p->pNext;
    delete p;
    return true;
}

void clearStack(Stack& s) {
    while (!isEmpty(s)) {
        popStack(s);
    }
}

void printStack(const Stack& s) {
    cout << "pTop << ";
    for (Node* p = s.pTop; p != nullptr; p = p->pNext) {
        cout << p->data << "  ";
    }
    cout << ">>" << endl;
}
```

### 5.4 Hàm di chuyển đĩa với kiểm tra luật

```cpp
bool moveDisk(Stack& from, Stack& to) {
    // Kiểm tra cột nguồn rỗng
    if (isEmpty(from)) {
        cout << "Cot nguon dang rong, khong di chuyen duoc!\n";
        return false;
    }

    int disk = from.pTop->data;  // Đĩa cần di chuyển

    // Kiểm tra luật: không được đặt đĩa lớn lên đĩa nhỏ
    if (!isEmpty(to) && disk > to.pTop->data) {
        cout << "Khong the dat dia to (" << disk
             << ") len dia nho (" << to.pTop->data << ")!\n";
        return false;
    }

    // Di chuyển hợp lệ
    pushStack(to, initNode(disk));  // Thêm vào cột đích
    popStack(from);                  // Xóa khỏi cột nguồn
    return true;
}
```

### 5.5 Chương trình chính với menu tương tác

```cpp
int main() {
    Stack s;   // Cột A
    Stack s2;  // Cột B
    Stack s3;  // Cột C

    initStack(s);
    initStack(s2);
    initStack(s3);

    int dem = 0;  // Đếm số lần di chuyển

    while (true) {
        cout << "--- Tower of Hanoi ---" << endl;
        cout << "\t0. Init" << endl;
        cout << "\t1. A -> B" << endl;
        cout << "\t2. B -> A" << endl;
        cout << "\t3. B -> C" << endl;
        cout << "\t4. C -> B" << endl;
        cout << "\t5. C -> A" << endl;
        cout << "\t6. A -> C" << endl;
        cout << "\t7. Clear all..." << endl;
        cout << "\t8. Exit" << endl;
        cout << "=========================" << endl;
        cout << "A Tower: "; printStack(s);
        cout << "B Tower: "; printStack(s2);
        cout << "C Tower: "; printStack(s3);
        cout << "So lan di chuyen: " << dem << endl;
        cout << "------------------------" << endl;
        cout << "Nhap lua chon: ";

        int choice;
        cin >> choice;

        switch (choice) {
            case 0: {
                // Khởi tạo đĩa
                clearStack(s);
                clearStack(s2);
                clearStack(s3);

                int soDia;
                cout << "Nhap so dia: ";
                cin >> soDia;

                // Thêm đĩa từ lớn đến nhỏ (đĩa lớn ở dưới)
                while (soDia >= 1) {
                    pushStack(s, initNode(soDia));
                    soDia--;
                }
                dem = 0;
                break;
            }
            case 1: if (moveDisk(s, s2)) dem++; break;   // A -> B
            case 2: if (moveDisk(s2, s)) dem++; break;   // B -> A
            case 3: if (moveDisk(s2, s3)) dem++; break;  // B -> C
            case 4: if (moveDisk(s3, s2)) dem++; break;  // C -> B
            case 5: if (moveDisk(s3, s)) dem++; break;   // C -> A
            case 6: if (moveDisk(s, s3)) dem++; break;   // A -> C
            case 7: {
                clearStack(s);
                clearStack(s2);
                clearStack(s3);
                dem = 0;
                break;
            }
            case 8: {
                clearStack(s);
                clearStack(s2);
                clearStack(s3);
                return 0;
            }
            default:
                cout << "Lua chon khong hop le" << endl;
        }
    }

    return 0;
}
```

---

## 📖 6. Giải Bài Toán Tháp Hà Nội (Tối ưu)

### 6.1 Công thức số bước tối thiểu

Số bước tối thiểu để di chuyển n đĩa: **2ⁿ - 1**

| Số đĩa | Số bước tối thiểu |
| ------ | ----------------- |
| 1      | 1                 |
| 2      | 3                 |
| 3      | 7                 |
| 4      | 15                |
| 5      | 31                |
| n      | 2ⁿ - 1            |

### 6.2 Thuật toán đệ quy (lý thuyết)

```
HanoiTower(n, nguon, phu, dich):
    if n == 1:
        Di chuyển đĩa từ nguon sang dich
    else:
        HanoiTower(n-1, nguon, dich, phu)  // Chuyển n-1 đĩa từ nguồn sang phụ
        Di chuyển đĩa lớn nhất từ nguon sang dich
        HanoiTower(n-1, phu, nguon, dich)  // Chuyển n-1 đĩa từ phụ sang đích
```

---

## 📝 Tóm Tắt Các Hàm Stack

| Hàm                  | Chức năng      | Độ phức tạp |
| -------------------- | -------------- | ----------- |
| `initStack(s)`       | Tạo stack rỗng | O(1)        |
| `isEmpty(s)`         | Kiểm tra rỗng  | O(1)        |
| `pushStack(s, p)`    | Đẩy vào đỉnh   | O(1)        |
| `popStack(s)`        | Lấy ra từ đỉnh | O(1)        |
| `printStack(s)`      | In stack       | O(n)        |
| `clearStack(s)`      | Xóa toàn bộ    | O(n)        |
| `moveDisk(from, to)` | Di chuyển đĩa  | O(1)        |

---

## 🔑 Các Điểm Cần Nhớ

1. **Stack hoạt động theo LIFO** - Last In First Out
2. **Chỉ cần 1 con trỏ pTop** để quản lý stack
3. **Push và Pop đều là O(1)** - rất hiệu quả
4. **Stack rỗng** khi pTop = NULL
5. **Bài toán Tháp Hà Nội** cần 2ⁿ - 1 bước với n đĩa

---

## ⚠️ Lưu Ý Quan Trọng

1. **Kiểm tra stack rỗng** trước khi Pop
2. **Không truy cập pTop->data** khi stack rỗng
3. **Trong Tháp Hà Nội:** Không đặt đĩa lớn lên đĩa nhỏ
4. **Nhớ giải phóng bộ nhớ** khi xóa stack
