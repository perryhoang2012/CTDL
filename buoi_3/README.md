# 📚 Buổi 3: Danh Sách Liên Kết Đơn (Singly Linked List)

## 🎯 Mục tiêu buổi học

- Hiểu cấu trúc và nguyên lý hoạt động của danh sách liên kết đơn
- Cài đặt các thao tác cơ bản: thêm, duyệt, tìm kiếm
- So sánh ưu nhược điểm với mảng
- Thao tác với con trỏ trong cấu trúc liên kết

---

## 📖 1. Khái Niệm Danh Sách Liên Kết Đơn

### 1.1 Định nghĩa

**Danh sách liên kết đơn (Singly Linked List)** là cấu trúc dữ liệu gồm các **node** liên kết với nhau, mỗi node chứa:

- **Dữ liệu (data)**: Giá trị cần lưu trữ
- **Con trỏ (pNext)**: Địa chỉ của node tiếp theo

### 1.2 Sơ đồ minh họa

```
 pHead                                           pTail
   ↓                                               ↓
+------+------+    +------+------+    +------+------+
| data | pNext| -> | data | pNext| -> | data | NULL |
|  10  | ───→ |    |  20  | ───→ |    |  30  |      |
+------+------+    +------+------+    +------+------+
   Node 1             Node 2             Node 3
```

### 1.3 So sánh với Mảng

| Tiêu chí            | Mảng     | Danh sách liên kết   |
| ------------------- | -------- | -------------------- |
| Cấp phát bộ nhớ     | Liên tục | Rời rạc              |
| Kích thước          | Cố định  | Linh hoạt            |
| Thêm/Xóa đầu        | O(n)     | O(1)                 |
| Truy cập ngẫu nhiên | O(1)     | O(n)                 |
| Bộ nhớ              | Ít hơn   | Cần thêm cho con trỏ |

---

## 📖 2. Cài Đặt Cấu Trúc Dữ Liệu

### 2.1 Định nghĩa Node

```cpp
struct Node {
    int data;       // Dữ liệu của node
    Node* pNext;    // Con trỏ đến node tiếp theo
};
```

**Giải thích:**

- `data`: Lưu giá trị (có thể là int, float, struct,...)
- `pNext`: Lưu địa chỉ của node kế tiếp, nếu là node cuối thì `pNext = NULL`

### 2.2 Hàm khởi tạo Node

```cpp
Node* initNode(int value) {
    Node* p = new Node;    // Cấp phát bộ nhớ cho node mới
    p->data = value;       // Gán giá trị
    p->pNext = NULL;       // Chưa liên kết với node nào
    return p;              // Trả về địa chỉ node mới
}
```

**Cách hoạt động:**

1. Cấp phát vùng nhớ mới cho Node
2. Gán giá trị vào trường `data`
3. Đặt `pNext = NULL` (node độc lập)
4. Trả về con trỏ đến node vừa tạo

### 2.3 Định nghĩa List (Danh sách)

```cpp
struct List {
    Node* pHead;    // Con trỏ đến node đầu tiên
    Node* pTail;    // Con trỏ đến node cuối cùng
};
```

**Tại sao cần cả pHead và pTail?**

- `pHead`: Để duyệt từ đầu, thêm vào đầu nhanh
- `pTail`: Để thêm vào cuối nhanh O(1)

### 2.4 Hàm khởi tạo List rỗng

```cpp
void initList(List& l) {
    l.pHead = NULL;
    l.pTail = NULL;
}
```

---

## 📖 3. Các Thao Tác Thêm Node

### 3.1 Thêm node vào đầu danh sách (addHead)

```cpp
void addHead(List& l, Node* p) {
    if (l.pHead == NULL && l.pTail == NULL) {
        // Trường hợp 1: Danh sách rỗng
        l.pHead = p;
        l.pTail = p;
    } else {
        // Trường hợp 2: Danh sách có phần tử
        p->pNext = l.pHead;  // Node mới trỏ đến node đầu cũ
        l.pHead = p;         // Cập nhật pHead
    }
}
```

**Minh họa thêm đầu:**

```
Trước: pHead -> [20] -> [30] -> NULL
Thêm 10 vào đầu:
       pHead -> [10] -> [20] -> [30] -> NULL

Các bước:
1. p->pNext = l.pHead (10 trỏ đến 20)
2. l.pHead = p (pHead trỏ đến 10)
```

**Độ phức tạp: O(1)**

### 3.2 Thêm node vào cuối danh sách (addTail)

```cpp
void addTail(List& l, Node* p) {
    if (l.pTail == NULL && l.pHead == NULL) {
        // Trường hợp 1: Danh sách rỗng
        l.pTail = p;
        l.pHead = p;
    } else {
        // Trường hợp 2: Danh sách có phần tử
        l.pTail->pNext = p;  // Node cuối cũ trỏ đến node mới
        l.pTail = p;         // Cập nhật pTail
    }
}
```

**Minh họa thêm cuối:**

```
Trước: pHead -> [10] -> [20] -> NULL <- pTail
Thêm 30 vào cuối:
       pHead -> [10] -> [20] -> [30] -> NULL
                                 ↑
                              pTail

Các bước:
1. l.pTail->pNext = p (20 trỏ đến 30)
2. l.pTail = p (pTail trỏ đến 30)
```

**Độ phức tạp: O(1)** (nhờ có pTail)

---

## 📖 4. Các Thao Tác Duyệt Danh Sách

### 4.1 Duyệt bằng vòng lặp For

```cpp
void printListFor(List& l) {
    for (Node* p = l.pHead; p != NULL; p = p->pNext) {
        cout << p->data << endl;
    }
}
```

**Giải thích:**

- Bắt đầu từ `l.pHead`
- Điều kiện: `p != NULL` (chưa đến cuối)
- Mỗi bước: `p = p->pNext` (di chuyển sang node tiếp theo)

### 4.2 Duyệt bằng vòng lặp While

```cpp
void printListWhile(List& l) {
    Node* p = l.pHead;         // Khởi tạo con trỏ duyệt
    while (p != NULL) {
        cout << p->data << endl;
        p = p->pNext;          // Di chuyển sang node tiếp theo
    }
}
```

**Sơ đồ duyệt:**

```
pHead -> [10] -> [20] -> [30] -> NULL
          ↑
          p (bắt đầu)

pHead -> [10] -> [20] -> [30] -> NULL
                  ↑
                  p (sau p = p->pNext)

pHead -> [10] -> [20] -> [30] -> NULL
                          ↑
                          p (tiếp tục)

pHead -> [10] -> [20] -> [30] -> NULL
                                  ↑
                                  p = NULL (kết thúc)
```

---

## 📖 5. Các Thao Tác Tìm Kiếm

### 5.1 Tìm xem giá trị có tồn tại không

```cpp
bool timGiaTri(List& l, int value) {
    for (Node* p = l.pHead; p != NULL; p = p->pNext) {
        if (p->data == value) {
            return true;   // Tìm thấy
        }
    }
    return false;          // Không tìm thấy
}
```

### 5.2 Tìm và trả về địa chỉ node

```cpp
int* timDiaChiNode(List& l, int value) {
    for (Node* p = l.pHead; p != NULL; p = p->pNext) {
        if (p->data == value) {
            return &(p->data);  // Trả về địa chỉ của data
        }
    }
    return NULL;  // Không tìm thấy
}
```

### 5.3 Tìm node trước node cuối

```cpp
Node* timNodeTruocNodeCuoi(List& l) {
    for (Node* p = l.pHead; p != NULL; p = p->pNext) {
        if (p->pNext == l.pTail) {  // Node tiếp theo là node cuối
            return p;
        }
    }
    return NULL;  // Danh sách có ≤ 1 phần tử
}
```

**Ứng dụng:** Cần thiết khi muốn xóa node cuối

---

## 📖 6. Ví Dụ Sử Dụng Hoàn Chỉnh

```cpp
int main() {
    // Tạo các node riêng lẻ
    Node* p1 = initNode(10);
    Node* p2 = initNode(79);
    Node* p3 = initNode(39);
    Node* p4 = initNode(36);
    Node* p5 = initNode(16);

    // Khởi tạo danh sách rỗng
    List l;
    initList(l);

    // Thêm các node vào danh sách
    addHead(l, p1);   // List: 10
    addHead(l, p2);   // List: 79 -> 10
    addTail(l, p3);   // List: 79 -> 10 -> 39
    addTail(l, p4);   // List: 79 -> 10 -> 39 -> 36
    addTail(l, p5);   // List: 79 -> 10 -> 39 -> 36 -> 16

    // Thêm trực tiếp không cần biến trung gian
    addTail(l, initNode(66));  // List: 79 -> 10 -> 39 -> 36 -> 16 -> 66
    addHead(l, initNode(22));  // List: 22 -> 79 -> 10 -> 39 -> 36 -> 16 -> 66

    // In danh sách
    cout << "Print List:" << endl;
    printListFor(l);

    // Tìm kiếm
    int target = 39;
    cout << "Gia tri " << target << " "
         << (timGiaTri(l, target) ? "co" : "khong co")
         << " trong list" << endl;

    // Tìm node trước node cuối
    Node* prev = timNodeTruocNodeCuoi(l);
    if (prev != NULL) {
        cout << "Node truoc node cuoi: " << prev->data << endl;
    }

    return 0;
}
```

**Kết quả:**

```
Print List:
22
79
10
39
36
16
66
Gia tri 39 co trong list
Node truoc node cuoi: 16
```

---

## 📝 Tóm Tắt Các Hàm Quan Trọng

| Hàm                       | Chức năng           | Độ phức tạp |
| ------------------------- | ------------------- | ----------- |
| `initNode(value)`         | Tạo node mới        | O(1)        |
| `initList(l)`             | Tạo list rỗng       | O(1)        |
| `addHead(l, p)`           | Thêm vào đầu        | O(1)        |
| `addTail(l, p)`           | Thêm vào cuối       | O(1)        |
| `printListFor(l)`         | In danh sách        | O(n)        |
| `timGiaTri(l, value)`     | Tìm giá trị         | O(n)        |
| `timNodeTruocNodeCuoi(l)` | Tìm node trước cuối | O(n)        |

---

## 🔑 Các Điểm Cần Nhớ

1. **Node cuối cùng** có `pNext = NULL`
2. **Danh sách rỗng** có `pHead = pTail = NULL`
3. **Danh sách 1 phần tử** có `pHead = pTail` (trỏ cùng node)
4. **Khi thêm node**, luôn kiểm tra danh sách rỗng trước
5. **Sử dụng `->` ** để truy cập thành phần qua con trỏ

---

## ⚠️ Lưu Ý Quan Trọng

1. **Không bao giờ để mất pHead** - mất pHead = mất toàn bộ list
2. **Kiểm tra NULL** trước khi truy cập `pNext`
3. **Cập nhật cả pHead và pTail** khi thao tác với danh sách rỗng
4. **Nhớ giải phóng bộ nhớ** khi không dùng list nữa (sẽ học ở buổi sau)
