# 📚 Buổi 5: Danh Sách Liên Kết Đôi và Hàng Đợi (Queue)

## 🎯 Mục tiêu buổi học

- Hiểu cấu trúc Danh Sách Liên Kết Đôi (Doubly Linked List)
- Cài đặt Hàng Đợi (Queue) bằng danh sách liên kết
- So sánh danh sách liên kết đơn và đôi
- Ứng dụng thực tế của Queue

---

## 📖 1. Danh Sách Liên Kết Đôi (Doubly Linked List)

### 1.1 Khái niệm

**Danh sách liên kết đôi** là cấu trúc dữ liệu mỗi node có:

- **pPrev**: Con trỏ đến node trước đó
- **data**: Dữ liệu cần lưu
- **pNext**: Con trỏ đến node tiếp theo

### 1.2 Sơ đồ minh họa

```
 pHead                                                    pTail
   ↓                                                        ↓
+------+------+------+    +------+------+------+    +------+------+------+
| NULL | data | next | ↔  | prev | data | next | ↔  | prev | data | NULL |
|      |  10  | ───→ |    | ←─── |  20  | ───→ |    | ←─── |  30  |      |
+------+------+------+    +------+------+------+    +------+------+------+
      Node 1                    Node 2                    Node 3
```

### 1.3 So sánh với Danh Sách Liên Kết Đơn

| Tiêu chí            | Liên kết đơn | Liên kết đôi     |
| ------------------- | ------------ | ---------------- |
| Con trỏ mỗi node    | 1 (pNext)    | 2 (pPrev, pNext) |
| Duyệt ngược         | Không thể    | Có thể           |
| Xóa node cuối       | O(n)         | O(1)             |
| Bộ nhớ              | Ít hơn       | Nhiều hơn        |
| Độ phức tạp cài đặt | Đơn giản     | Phức tạp hơn     |

---

## 📖 2. Cài Đặt Danh Sách Liên Kết Đôi

### 2.1 Định nghĩa Node

```cpp
struct Node {
    Node* pPrev;    // Con trỏ đến node trước
    int data;       // Dữ liệu
    Node* pNext;    // Con trỏ đến node sau
};
```

### 2.2 Hàm khởi tạo Node

```cpp
Node* initNode(int value) {
    Node* p = new Node;
    p->data = value;
    p->pPrev = nullptr;  // Chưa có node trước
    p->pNext = nullptr;  // Chưa có node sau
    return p;
}
```

### 2.3 Định nghĩa List

```cpp
struct List {
    Node* pHead;  // Con trỏ đến node đầu
    Node* pTail;  // Con trỏ đến node cuối
};

void initList(List& list) {
    list.pHead = nullptr;
    list.pTail = nullptr;
}
```

---

## 📖 3. Các Thao Tác Trên Danh Sách Liên Kết Đôi

### 3.1 Thêm node vào đầu

```cpp
void addHead(List& list, Node* p) {
    if (list.pHead == nullptr && list.pTail == nullptr) {
        // Trường hợp 1: Danh sách rỗng
        list.pHead = p;
        list.pTail = p;
    } else {
        // Trường hợp 2: Danh sách có phần tử
        p->pNext = list.pHead;          // Node mới trỏ đến node đầu cũ
        list.pHead->pPrev = p;          // Node đầu cũ trỏ ngược về node mới
        list.pHead = p;                 // Cập nhật pHead
    }
}
```

**Minh họa thêm đầu:**

```
Trước: pHead -> [20] ↔ [30] <- pTail

Thêm 10 vào đầu:
Bước 1: p->pNext = list.pHead
        [10] -> [20] ↔ [30]

Bước 2: list.pHead->pPrev = p
        [10] ↔ [20] ↔ [30]

Bước 3: list.pHead = p
        pHead -> [10] ↔ [20] ↔ [30] <- pTail
```

### 3.2 Thêm node vào cuối

```cpp
void addTail(List& list, Node* p) {
    if (list.pHead == nullptr && list.pTail == nullptr) {
        // Trường hợp 1: Danh sách rỗng
        list.pHead = p;
        list.pTail = p;
    } else {
        // Trường hợp 2: Danh sách có phần tử
        p->pPrev = list.pTail;          // Node mới trỏ ngược về node cuối cũ
        list.pTail->pNext = p;          // Node cuối cũ trỏ đến node mới
        list.pTail = p;                 // Cập nhật pTail
    }
}
```

### 3.3 Duyệt từ đầu đến cuối

```cpp
void printListByForpHeadTopTail(List list) {
    cout << "pHead -> pTail" << endl;
    for (Node* p = list.pHead; p != nullptr; p = p->pNext) {
        cout << p->data << endl;
    }
}
```

### 3.4 Duyệt từ cuối về đầu (ƯU ĐIỂM của danh sách đôi)

```cpp
void printListByForpTailTopHead(List list) {
    cout << "pTail -> pHead" << endl;
    for (Node* p = list.pTail; p != nullptr; p = p->pPrev) {
        cout << p->data << endl;
    }
}
```

**Ưu điểm độc đáo của danh sách đôi:** Có thể duyệt ngược!

---

## 📖 4. Hàng Đợi (Queue)

### 4.1 Khái niệm

**Hàng đợi (Queue)** là cấu trúc dữ liệu hoạt động theo nguyên tắc **FIFO** (First In First Out):

- Phần tử vào trước ra trước
- Thêm vào từ cuối (Rear/Back)
- Lấy ra từ đầu (Front)

### 4.2 Minh họa hoạt động

```
Enqueue (thêm vào):                    Dequeue (lấy ra):

    pFront           pRear                 pFront           pRear
       ↓               ↓                      ↓               ↓
      [10] -> [20] -> [30]                  [20] -> [30]
       ↑                                     ↑
    Ra trước                              10 được lấy ra
```

### 4.3 Ứng dụng thực tế

- **Hệ thống xếp hàng:** Ngân hàng, bệnh viện
- **In ấn:** Quản lý hàng đợi in
- **Xử lý request:** Web server
- **Breadth-First Search (BFS):** Duyệt đồ thị

---

## 📖 5. Cài Đặt Queue Bằng Danh Sách Liên Kết

### 5.1 Định nghĩa Queue

```cpp
// Node giống danh sách liên kết đơn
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

// Queue có 2 con trỏ
struct Queue {
    Node* pFront;   // Con trỏ đến phần tử đầu (nơi lấy ra)
    Node* pRear;    // Con trỏ đến phần tử cuối (nơi thêm vào)
};

void initQueue(Queue& q) {
    q.pFront = NULL;
    q.pRear = NULL;
}
```

### 5.2 Thao tác Enqueue (Thêm vào cuối)

```cpp
void enQueue(Queue& q, Node* p) {
    if (q.pRear == NULL && q.pFront == NULL) {
        // Trường hợp 1: Queue rỗng
        q.pRear = p;
        q.pFront = p;
    } else {
        // Trường hợp 2: Queue có phần tử
        q.pRear->pNext = p;  // Node cuối cũ trỏ đến node mới
        q.pRear = p;         // Cập nhật pRear
    }
}
```

**Minh họa Enqueue:**

```
Trước: pFront -> [10] -> [20] <- pRear

Enqueue(30):
        pFront -> [10] -> [20] -> [30] <- pRear
                                   ↑
                              Node mới
```

**Độ phức tạp: O(1)**

### 5.3 Thao tác Dequeue (Lấy ra từ đầu)

```cpp
void deQueue(Queue& q) {
    if (q.pRear == NULL && q.pFront == NULL) {
        // Queue rỗng, không có gì để lấy
        return;
    }

    Node* p = q.pFront;          // Lưu node đầu
    q.pFront = q.pFront->pNext;  // Di chuyển pFront sang node tiếp theo
    delete p;                    // Giải phóng node cũ

    // Nếu queue trở nên rỗng
    if (q.pFront == NULL) {
        q.pRear = NULL;
    }
}
```

**Minh họa Dequeue:**

```
Trước: pFront -> [10] -> [20] -> [30] <- pRear
                  ↑
                  p (sẽ bị xóa)

Sau:   pFront -> [20] -> [30] <- pRear
       10 đã được lấy ra và xóa
```

**Độ phức tạp: O(1)**

### 5.4 In Queue

```cpp
void printListFor(Queue& q) {
    cout << "pFront -> pRear" << endl;
    for (Node* p = q.pFront; p != NULL; p = p->pNext) {
        cout << p->data << " ";
    }
    cout << endl;
}
```

---

## 📖 6. Chương Trình Demo Queue Tương Tác

```cpp
int main() {
    Queue q;
    initQueue(q);

    while (true) {
        cout << "1. Enqueue" << endl;
        cout << "2. Dequeue" << endl;
        cout << "3. Exit" << endl;

        printListFor(q);
        cout << "--------------------------------" << endl;
        cout << "Enter your choice: ";

        int choice;
        cin >> choice;

        switch (choice) {
            case 1: {
                int value;
                cout << "Enter value: ";
                cin >> value;
                enQueue(q, initNode(value));
                break;
            }
            case 2:
                deQueue(q);
                break;
            case 3:
                return 0;
            default:
                cout << "Invalid choice" << endl;
                break;
        }
    }

    return 0;
}
```

**Ví dụ chạy chương trình:**

```
1. Enqueue
2. Dequeue
3. Exit
pFront -> pRear
--------------------------------
Enter your choice: 1
Enter value: 10

1. Enqueue
2. Dequeue
3. Exit
pFront -> pRear
10
--------------------------------
Enter your choice: 1
Enter value: 20

pFront -> pRear
10 20
--------------------------------
Enter your choice: 2

pFront -> pRear
20
--------------------------------
```

---

## 📖 7. Quản Lý Sinh Viên Với Danh Sách Liên Kết Đôi

### 7.1 Cấu trúc Node chứa SinhVien

```cpp
struct SinhVien {
    int maSV;
    string hoTen;
    float diemTB;
    string xepLoai;
};

struct Node {
    Node* pPrev;
    SinhVien data;
    Node* pNext;
};

Node* initNode(SinhVien value) {
    Node* p = new Node;
    p->data = value;
    p->pPrev = nullptr;
    p->pNext = nullptr;
    return p;
}
```

### 7.2 Khởi tạo dữ liệu sinh viên

```cpp
void initDataListSv(List& list) {
    addHead(list, initNode({123, "Hoang Van Huynh", 9.1f, ""}));
    addHead(list, initNode({124, "Nguyen Van A", 8.5f, ""}));
    addHead(list, initNode({125, "Tran Van B", 7.8f, ""}));
    addHead(list, initNode({126, "Le Van C", 6.9f, ""}));
    addHead(list, initNode({127, "Pham Van D", 5.7f, ""}));
    addHead(list, initNode({128, "Do Van E", 4.8f, ""}));
    addHead(list, initNode({129, "Nguyen Van F", 3.5f, ""}));
    addHead(list, initNode({130, "Tran Van G", 2.9f, ""}));
}
```

---

## 📝 Tóm Tắt Các Thao Tác

### Danh Sách Liên Kết Đôi

| Thao tác                | Mô tả         | Độ phức tạp |
| ----------------------- | ------------- | ----------- |
| `addHead(list, p)`      | Thêm vào đầu  | O(1)        |
| `addTail(list, p)`      | Thêm vào cuối | O(1)        |
| `printHeadToTail(list)` | Duyệt xuôi    | O(n)        |
| `printTailToHead(list)` | Duyệt ngược   | O(n)        |

### Queue

| Thao tác        | Mô tả         | Độ phức tạp |
| --------------- | ------------- | ----------- |
| `enQueue(q, p)` | Thêm vào cuối | O(1)        |
| `deQueue(q)`    | Lấy ra từ đầu | O(1)        |
| `printQueue(q)` | In queue      | O(n)        |

---

## 🔑 Các Điểm Cần Nhớ

### Danh Sách Liên Kết Đôi:

1. **Mỗi node có 2 con trỏ:** `pPrev` và `pNext`
2. **Node đầu:** `pPrev = NULL`
3. **Node cuối:** `pNext = NULL`
4. **Có thể duyệt 2 chiều**
5. **Xóa node bất kỳ dễ dàng hơn** vì có thể truy cập node trước

### Queue:

1. **FIFO:** First In First Out
2. **pFront:** Nơi lấy ra (đầu hàng đợi)
3. **pRear:** Nơi thêm vào (cuối hàng đợi)
4. **Enqueue:** Thêm vào cuối
5. **Dequeue:** Lấy ra từ đầu

---

## ⚠️ Lưu Ý Quan Trọng

1. **Khi thêm node vào danh sách đôi** → Phải cập nhật CẢ pNext VÀ pPrev
2. **Queue rỗng** → pFront = pRear = NULL
3. **Khi deQueue** → Nhớ cập nhật pRear nếu queue trở nên rỗng
4. **Không trộn lẫn** các thao tác của Stack và Queue
