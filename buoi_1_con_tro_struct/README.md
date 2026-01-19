# 📚 Buổi 1: Con Trỏ (Pointer) và Cấu Trúc (Struct)

## 🎯 Mục tiêu buổi học

- Hiểu về khái niệm con trỏ (pointer) trong C++
- Nắm vững cách sử dụng con trỏ để thao tác với dữ liệu
- Làm quen với cấu trúc (struct) và kết hợp con trỏ với struct
- Cấp phát bộ nhớ động với `new` và giải phóng với `delete`

---

## 📖 1. Con Trỏ (Pointer)

### 1.1 Khái niệm

**Con trỏ** là một kiểu dữ liệu đặc biệt dùng để **lưu trữ địa chỉ** của một biến khác trong bộ nhớ RAM.

### 1.2 Khai báo và khởi tạo

```cpp
#include <iostream>
using namespace std;

int main() {
    int x = 10;         // Biến thường
    int* p = &x;        // Con trỏ p lưu địa chỉ của x

    // Cách sử dụng typedef để định nghĩa kiểu con trỏ
    typedef int* ptr;
    ptr p2 = &x;        // Tương đương int* p2 = &x;

    // nullptr: con trỏ không trỏ đến đâu cả
    ptr null = nullptr;

    return 0;
}
```

### 1.3 Các toán tử quan trọng

| Toán tử | Ý nghĩa                               | Ví dụ                                          |
| ------- | ------------------------------------- | ---------------------------------------------- |
| `&`     | Lấy địa chỉ của biến                  | `&x` → Trả về địa chỉ của `x`                  |
| `*`     | Lấy giá trị tại địa chỉ (dereference) | `*p` → Trả về giá trị tại địa chỉ `p` đang trỏ |

### 1.4 Ví dụ minh họa

```cpp
int x = 10;
int* p = &x;

cout << "Gia tri cua x = " << *p << endl;      // Kết quả: 10
cout << "Dia chi cua x = " << p << endl;       // Kết quả: 0x7ffee... (địa chỉ)
cout << "Gia tri cua p = " << p << endl;       // Kết quả: 0x7ffee... (địa chỉ)
cout << "Dia chi cua p = " << &p << endl;      // Kết quả: 0x7ffee... (địa chỉ khác)
```

**Sơ đồ minh họa:**

```
+--------+     +--------+
|   p    | --> |   x    |
| 0x1004 |     |   10   |
+--------+     +--------+
```

---

## 📖 2. Cấu Trúc (Struct)

### 2.1 Khái niệm

**Struct** là kiểu dữ liệu do người dùng định nghĩa, cho phép nhóm nhiều biến khác nhau thành một đơn vị.

### 2.2 Định nghĩa và sử dụng cơ bản

```cpp
// Định nghĩa struct
struct Diem {
    float x;
    float y;
};

// Hàm in tọa độ điểm
void inDiem(Diem d) {
    cout << "Toa do diem: (" << d.x << ", " << d.y << ")" << endl;
}

int main() {
    // Cách 1: Khởi tạo trực tiếp
    Diem a = {10, 20};

    // Cách 2: Gán từng thành phần
    Diem b;
    b.x = 30;
    b.y = 40;

    inDiem(a);  // Output: Toa do diem: (10, 20)
    inDiem(b);  // Output: Toa do diem: (30, 40)

    return 0;
}
```

---

## 📖 3. Con Trỏ Kết Hợp Với Struct

### 3.1 Con trỏ trỏ đến struct

```cpp
struct Diem {
    float x;
    float y;
};

int main() {
    Diem a = {10, 20};
    Diem* p = &a;  // Con trỏ trỏ đến struct Diem

    // Truy cập thành phần qua con trỏ
    cout << "Toa do diem: (" << p->x << ", " << p->y << ")" << endl;
    // Hoặc
    cout << "Toa do diem: (" << (*p).x << ", " << (*p).y << ")" << endl;

    return 0;
}
```

### 3.2 Toán tử `->` (Arrow Operator)

| Cách viết | Ý nghĩa                                                |
| --------- | ------------------------------------------------------ |
| `p->x`    | Truy cập thành phần `x` của struct mà `p` đang trỏ tới |
| `(*p).x`  | Tương đương với `p->x` nhưng dài hơn                   |

### 3.3 Hàm với tham số là con trỏ struct

```cpp
// Truyền con trỏ vào hàm
void inDiem2(Diem* d) {
    cout << "Toa do diem: (" << d->x << ", " << d->y << ")" << endl;
}

int main() {
    Diem a = {10, 20};
    inDiem2(&a);  // Truyền địa chỉ
    return 0;
}
```

---

## 📖 4. Cấp Phát Bộ Nhớ Động

### 4.1 Toán tử `new` và `delete`

```cpp
struct Diem {
    float x;
    float y;
};

int main() {
    // Cấp phát động cho struct
    Diem* p = new Diem;    // Cấp phát vùng nhớ mới
    p->x = 10;
    p->y = 20;

    // Cấp phát động cho kiểu cơ bản
    int* num = new int(8);  // Cấp phát và khởi tạo giá trị 8

    // QUAN TRỌNG: Giải phóng bộ nhớ khi không dùng nữa
    delete p;
    delete num;

    return 0;
}
```

### 4.2 Tại sao cần giải phóng bộ nhớ?

- Tránh **memory leak** (rò rỉ bộ nhớ)
- Chương trình chạy lâu sẽ tiêu tốn hết RAM
- Thói quen tốt trong lập trình C++

---

## 📖 5. Bài Tập Thực Hành: Phân Số

### 5.1 Định nghĩa struct Phân số

```cpp
struct Ps {
    int tu;   // Tử số
    int mau;  // Mẫu số
};
```

### 5.2 Hàm in phân số

```cpp
void inPS(Ps* ps) {
    if (ps != nullptr) {
        cout << ps->tu << "/" << ps->mau << endl;
    }
}
```

### 5.3 Hàm cộng hai phân số

```cpp
// Công thức: a/b + c/d = (a*d + c*b) / (b*d)
Ps cong(Ps* a, Ps* b) {
    Ps ketQua;
    ketQua.tu = a->tu * b->mau + b->tu * a->mau;
    ketQua.mau = a->mau * b->mau;
    return ketQua;
}
```

### 5.4 Hàm nhân hai phân số

```cpp
// Công thức: a/b * c/d = (a*c) / (b*d)
Ps nhan(Ps* a, Ps* b) {
    Ps ketQua;
    ketQua.tu = a->tu * b->tu;
    ketQua.mau = a->mau * b->mau;
    return ketQua;
}
```

### 5.5 Chương trình hoàn chỉnh

```cpp
int main() {
    // Cấp phát động cho 4 phân số
    Ps* a = new Ps; a->tu = 5; a->mau = 4;
    Ps* b = new Ps; b->tu = 2; b->mau = 2;
    Ps* c = new Ps;
    Ps* d = new Ps;

    // Tính tổng a + b
    *c = cong(a, b);
    cout << "a + b = "; inPS(c);  // 5/4 + 2/2 = 14/8

    // Tính tích a * b
    *d = nhan(a, b);
    cout << "a * b = "; inPS(d);  // 5/4 * 2/2 = 10/8

    // Giải phóng bộ nhớ
    delete a;
    delete b;
    delete c;
    delete d;

    return 0;
}
```

---

## 📝 Tóm Tắt Kiến Thức

| Khái niệm | Ý nghĩa                         | Ví dụ                          |
| --------- | ------------------------------- | ------------------------------ |
| Con trỏ   | Lưu địa chỉ của biến            | `int* p = &x;`                 |
| `&`       | Lấy địa chỉ                     | `&x`                           |
| `*`       | Lấy giá trị tại địa chỉ         | `*p`                           |
| struct    | Nhóm nhiều biến                 | `struct Diem { float x, y; };` |
| `->`      | Truy cập thành phần qua con trỏ | `p->x`                         |
| `new`     | Cấp phát động                   | `new Diem`                     |
| `delete`  | Giải phóng bộ nhớ               | `delete p`                     |

---

## ⚠️ Lưu Ý Quan Trọng

1. **Luôn khởi tạo con trỏ** trước khi sử dụng (với `nullptr` nếu chưa có địa chỉ)
2. **Luôn kiểm tra `nullptr`** trước khi truy cập dữ liệu qua con trỏ
3. **Mỗi `new` phải có một `delete`** tương ứng
4. **Không dereference con trỏ null** → Chương trình sẽ crash
