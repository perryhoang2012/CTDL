# 📚 Buổi 8: Cây Nhị Phân Tìm Kiếm (Binary Search Tree - BST)

## 🎯 Mục tiêu buổi học

- Hiểu khái niệm và tính chất của Cây Nhị Phân Tìm Kiếm
- Cài đặt BST: thêm node, duyệt cây
- Tìm kiếm trên BST
- Các thao tác tính toán: tổng, đếm

---

## 📖 1. Khái Niệm Cây Nhị Phân Tìm Kiếm (BST)

### 1.1 Định nghĩa

**Cây nhị phân tìm kiếm (BST)** là cây nhị phân có tính chất:

- **Node con trái** có giá trị **nhỏ hơn** node cha
- **Node con phải** có giá trị **lớn hơn** node cha
- Không có giá trị trùng lặp (trong cài đặt cơ bản)

### 1.2 Minh họa BST

```
                    [50]              ← Root (Gốc)
                   /    \
                [15]    [73]
               /   \    /   \
            [--]  [39] [66] [88]
                  /       \    \
               [28]      [72] [96]
                 \
                [33]      [81]
                           ↑
                    (81 là con trái của 88)
```

### 1.3 Tính chất quan trọng

1. **Duyệt trung tố (Inorder)** cho danh sách **có thứ tự tăng dần**
2. **Tìm kiếm rất nhanh:** O(log n) trung bình
3. Mỗi node có tối đa 2 con

### 1.4 So sánh với các cấu trúc khác

| Cấu trúc                     | Tìm kiếm        | Thêm     | Xóa      |
| ---------------------------- | --------------- | -------- | -------- |
| Mảng                         | O(n)            | O(1)     | O(n)     |
| Mảng sắp xếp + Binary Search | O(log n)        | O(n)     | O(n)     |
| BST (cân bằng)               | O(log n)        | O(log n) | O(log n) |
| Hash Table                   | O(1) trung bình | O(1)     | O(1)     |

---

## 📖 2. Cài Đặt Cấu Trúc BST

### 2.1 Định nghĩa Node

```cpp
struct Node {
    int data;       // Dữ liệu
    Node* pLeft;    // Con trỏ đến node con trái
    Node* pRight;   // Con trỏ đến node con phải
};

Node* initNode(int value) {
    Node* p = new Node;
    p->data = value;
    p->pLeft = NULL;
    p->pRight = NULL;
    return p;
}
```

### 2.2 Định nghĩa Tree

```cpp
struct Tree {
    Node* pRoot;    // Con trỏ đến node gốc
    int size;       // Số lượng node trong cây
};

void initTree(Tree& t) {
    t.pRoot = NULL;
    t.size = 0;
}
```

---

## 📖 3. Thêm Node Vào BST

### 3.1 Thuật toán thêm node

1. Nếu cây rỗng → Node mới là gốc
2. Nếu cây có node:
   - Duyệt từ gốc
   - Nếu giá trị mới < node hiện tại → Rẽ trái
   - Nếu giá trị mới > node hiện tại → Rẽ phải
   - Lặp lại cho đến khi tìm được vị trí trống

### 3.2 Cài đặt hàm thêm (với giá trị int)

```cpp
void add(Tree& t, int value) {
    Node* p = initNode(value);

    // Trường hợp 1: Cây rỗng
    if (t.pRoot == NULL) {
        t.pRoot = p;
        t.size++;
        return;
    }

    // Trường hợp 2: Cây có node
    Node* pGoto = t.pRoot;   // Con trỏ duyệt
    Node* pLoca = NULL;       // Con trỏ lưu vị trí cha

    // Tìm node cha thích hợp
    while (pGoto != NULL) {
        pLoca = pGoto;  // Lưu lại node cha trước khi di chuyển

        if (p->data < pGoto->data) {
            pGoto = pGoto->pLeft;   // Rẽ trái
        } else if (p->data > pGoto->data) {
            pGoto = pGoto->pRight;  // Rẽ phải
        } else {
            // Giá trị đã tồn tại, không thêm node trùng
            delete p;
            return;
        }
    }

    // Gắn node p vào vị trí đúng
    if (p->data < pLoca->data) {
        pLoca->pLeft = p;
    } else {
        pLoca->pRight = p;
    }
    t.size++;
}
```

### 3.3 Cài đặt hàm thêm (với Node\*)

```cpp
void add(Tree& t, Node* p) {
    if (t.pRoot == NULL) {
        t.pRoot = p;
        t.size++;
        return;
    }

    Node* pGoto = t.pRoot;
    Node* pLoca = NULL;

    while (pGoto != NULL) {
        pLoca = pGoto;
        if (p->data < pGoto->data) {
            pGoto = pGoto->pLeft;
        } else if (p->data > pGoto->data) {
            pGoto = pGoto->pRight;
        } else {
            // Giá trị đã tồn tại
            return;
        }
    }

    if (p->data < pLoca->data) {
        pLoca->pLeft = p;
    } else {
        pLoca->pRight = p;
    }
    t.size++;
}
```

### 3.4 Minh họa quá trình thêm node

```
Thêm các giá trị: 50, 73, 66, 15, 88

Bước 1: Thêm 50
        [50] ← Root

Bước 2: Thêm 73 (73 > 50 → phải)
        [50]
           \
           [73]

Bước 3: Thêm 66 (66 > 50 → phải, 66 < 73 → trái)
        [50]
           \
           [73]
           /
        [66]

Bước 4: Thêm 15 (15 < 50 → trái)
        [50]
       /    \
    [15]   [73]
           /
        [66]

Bước 5: Thêm 88 (88 > 50 → phải, 88 > 73 → phải)
        [50]
       /    \
    [15]   [73]
           /   \
        [66]  [88]
```

---

## 📖 4. Duyệt Cây (Tree Traversal)

### 4.1 Các cách duyệt cây

| Cách duyệt         | Thứ tự            | Kết quả với BST |
| ------------------ | ----------------- | --------------- |
| Tiền tố (Preorder) | Gốc → Trái → Phải | -               |
| Trung tố (Inorder) | Trái → Gốc → Phải | **Tăng dần**    |
| Hậu tố (Postorder) | Trái → Phải → Gốc | -               |

### 4.2 Duyệt trung tố (Inorder) - Không dùng đệ quy

```cpp
#include <stack>

void printTree(Tree t) {
    stack<Node*> s;
    Node* p = t.pRoot;

    while (p != NULL || !s.empty()) {
        // Đi đến node trái nhất
        while (p != NULL) {
            s.push(p);
            p = p->pLeft;
        }

        // Lấy node từ stack và xử lý
        p = s.top();
        cout << p->data << " ";
        s.pop();

        // Chuyển sang cây con phải
        p = p->pRight;
    }
}
```

### 4.3 Minh họa duyệt Inorder

```
        [50]
       /    \
    [15]   [73]
       \    /   \
      [39][66] [88]

Thứ tự duyệt: 15 → 39 → 50 → 66 → 73 → 88 (tăng dần!)
```

### 4.4 Giải thích thuật toán duyệt

```
1. Bắt đầu từ Root, đi trái cho đến khi không đi được nữa
   Stack: [50, 15]

2. Pop 15, in ra "15", đi phải → 39
   Stack: [50]

3. Push 39, đi trái → NULL
   Stack: [50, 39]

4. Pop 39, in ra "39", đi phải → NULL
   Stack: [50]

5. Pop 50, in ra "50", đi phải → 73
   Stack: []

6. Push 73, đi trái → 66
   Stack: [73]

7. Push 66, đi trái → NULL
   Stack: [73, 66]

8. Pop 66, in ra "66", đi phải → NULL
   Stack: [73]

9. Pop 73, in ra "73", đi phải → 88
   Stack: []

10. Push 88, đi trái → NULL
    Stack: [88]

11. Pop 88, in ra "88"
    Stack: [] → Kết thúc

Kết quả: 15 39 50 66 73 88
```

---

## 📖 5. Tìm Kiếm Trong BST

### 5.1 Thuật toán tìm kiếm

1. Bắt đầu từ gốc
2. Nếu giá trị cần tìm = node hiện tại → **Tìm thấy**
3. Nếu giá trị cần tìm < node hiện tại → Đi sang **trái**
4. Nếu giá trị cần tìm > node hiện tại → Đi sang **phải**
5. Nếu gặp NULL → **Không tìm thấy**

### 5.2 Cài đặt hàm tìm kiếm

```cpp
bool timGiaTri(Tree t, int value) {
    Node* p = t.pRoot;

    while (p != NULL) {
        if (p->data == value) {
            return true;  // Tìm thấy
        } else if (value < p->data) {
            p = p->pLeft;   // Rẽ trái
        } else {
            p = p->pRight;  // Rẽ phải
        }
    }

    return false;  // Không tìm thấy
}
```

### 5.3 Minh họa tìm kiếm

```
Tìm 66 trong BST:
        [50]    ← 66 > 50, rẽ phải
           \
           [73] ← 66 < 73, rẽ trái
           /
        [66]    ← Tìm thấy!

Số bước: 3 (so với duyệt tuyến tính có thể cần n bước)
```

### 5.4 Độ phức tạp

| Trường hợp                | Độ phức tạp                   |
| ------------------------- | ----------------------------- |
| Tốt nhất                  | O(1) - gốc là giá trị cần tìm |
| Trung bình (cây cân bằng) | O(log n)                      |
| Xấu nhất (cây lệch)       | O(n)                          |

---

## 📖 6. Tính Tổng Các Giá Trị Trong Cây

### 6.1 Sử dụng duyệt Inorder

```cpp
int tong(Tree t) {
    int tong = 0;

    stack<Node*> s;
    Node* p = t.pRoot;

    while (p != NULL || !s.empty()) {
        while (p != NULL) {
            s.push(p);
            p = p->pLeft;
        }

        p = s.top();
        tong += p->data;  // Cộng dồn giá trị
        s.pop();

        p = p->pRight;
    }

    return tong;
}
```

### 6.2 Ví dụ tính tổng

```
        [50]
       /    \
    [15]   [73]
       \    /   \
      [39][66] [88]
      /       \    \
   [28]      [72] [96]
     \
    [33]    [81]

Tổng = 15 + 28 + 33 + 39 + 50 + 66 + 72 + 73 + 81 + 88 + 96 = 641
```

---

## 📖 7. Ví Dụ Sử Dụng Hoàn Chỉnh

```cpp
int main() {
    Tree t;
    initTree(t);

    // Thêm các giá trị
    Node* p = initNode(50);
    add(t, p);
    add(t, 73);
    add(t, 66);
    add(t, 15);
    add(t, 88);
    add(t, 39);
    add(t, 72);
    add(t, 28);
    add(t, 96);
    add(t, 33);
    add(t, 81);

    // In cây (duyệt Inorder)
    cout << "Duyet cay (Inorder): ";
    printTree(t);
    cout << endl;

    // Tìm kiếm
    cout << "Tim gia tri 53: "
         << (timGiaTri(t, 53) ? "co" : "khong co") << endl;
    cout << "Tim gia tri 50: "
         << (timGiaTri(t, 50) ? "co" : "khong co") << endl;
    cout << "Tim gia tri 63: "
         << (timGiaTri(t, 63) ? "co" : "khong co") << endl;

    // Tính tổng
    cout << "Tong cac gia tri trong cay: " << tong(t) << endl;

    return 0;
}
```

**Kết quả:**

```
Duyet cay (Inorder): 15 28 33 39 50 66 72 73 81 88 96
Tim gia tri 53: khong co
Tim gia tri 50: co
Tim gia tri 63: khong co
Tong cac gia tri trong cay: 641
```

---

## 📝 Tóm Tắt Các Hàm BST

| Hàm                   | Chức năng         | Độ phức tạp         |
| --------------------- | ----------------- | ------------------- |
| `initTree(t)`         | Khởi tạo cây rỗng | O(1)                |
| `initNode(value)`     | Tạo node mới      | O(1)                |
| `add(t, value)`       | Thêm giá trị      | O(log n) trung bình |
| `printTree(t)`        | Duyệt Inorder     | O(n)                |
| `timGiaTri(t, value)` | Tìm kiếm          | O(log n) trung bình |
| `tong(t)`             | Tính tổng         | O(n)                |

---

## 🔑 Các Điểm Cần Nhớ

1. **BST property:** Trái < Gốc < Phải
2. **Duyệt Inorder** cho kết quả tăng dần
3. **Tìm kiếm O(log n)** nếu cây cân bằng
4. **Không cho phép giá trị trùng** (trong cài đặt cơ bản)
5. **Dùng Stack** để duyệt không đệ quy

---

## ⚠️ Lưu Ý Quan Trọng

1. **Cây lệch** (skewed tree) → Hiệu suất giảm về O(n)
2. **Để cây cân bằng**, cần thêm cơ chế cân bằng (AVL, Red-Black Tree)
3. **Khi thêm node**, luôn lưu vị trí cha (pLoca) trước khi di chuyển
4. **Kiểm tra NULL** trước khi truy cập pLeft, pRight
5. **Node lá** có pLeft = pRight = NULL
