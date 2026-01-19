# 📚 Buổi 4: Danh Sách Liên Kết Đơn - Nâng Cao

## 🎯 Mục tiêu buổi học

- Các thao tác nâng cao: tìm min/max, lọc dữ liệu
- Thao tác xóa node (đầu và cuối)
- Áp dụng danh sách liên kết để quản lý sinh viên
- Thực hành với struct phức tạp trong Node

---

## 📖 1. Các Thao Tác Tìm Kiếm Nâng Cao

### 1.1 Tìm giá trị nhỏ nhất trong danh sách

```cpp
int timGTNN(List l) {
    if (l.pHead == nullptr) {
        return 0;  // Hoặc throw exception nếu list rỗng
    }

    int Min = l.pHead->data;  // Khởi tạo min = phần tử đầu

    for (Node* p = l.pHead->pNext; p != nullptr; p = p->pNext) {
        if (p->data < Min) {
            Min = p->data;
        }
    }

    return Min;
}
```

**Cách hoạt động:**

1. Khởi tạo Min = giá trị đầu tiên
2. Duyệt từ phần tử thứ 2 đến cuối
3. Nếu gặp phần tử nhỏ hơn Min → cập nhật Min
4. Trả về giá trị nhỏ nhất

**Độ phức tạp: O(n)**

### 1.2 Tìm giá trị lớn nhất trong danh sách

```cpp
int timGTLN(List l) {
    if (l.pHead == nullptr) {
        return 0;
    }

    int Max = l.pHead->data;  // Khởi tạo max = phần tử đầu

    for (Node* p = l.pHead->pNext; p != nullptr; p = p->pNext) {
        if (p->data > Max) {
            Max = p->data;
        }
    }

    return Max;
}
```

### 1.3 Tìm cả Min và Max cùng lúc (tối ưu)

```cpp
int timGTNNVaGTLN(List l, int& Min) {
    if (l.pHead == nullptr) {
        Min = 0;
        return 0;
    }

    int Max = l.pHead->data;
    Min = l.pHead->data;

    for (Node* p = l.pHead->pNext; p != nullptr; p = p->pNext) {
        if (p->data > Max) {
            Max = p->data;
        }
        if (p->data < Min) {
            Min = p->data;
        }
    }

    return Max;  // Trả về Max, Min qua tham chiếu
}
```

**Ưu điểm:** Chỉ duyệt 1 lần thay vì 2 lần

**Cách sử dụng:**

```cpp
int Max, Min;
Max = timGTNNVaGTLN(l, Min);
cout << "Max: " << Max << ", Min: " << Min << endl;
```

---

## 📖 2. Lọc Dữ Liệu Từ Danh Sách

### 2.1 Tìm tất cả giá trị dương

```cpp
void timGiaTriDuong(List l, List& l2) {
    for (Node* p = l.pHead; p != nullptr; p = p->pNext) {
        if (p->data > 0) {
            // Tạo node mới và thêm vào list kết quả
            addTail(l2, initNode(p->data));
        }
    }
}
```

**Cách hoạt động:**

1. Duyệt qua từng node trong danh sách gốc
2. Nếu giá trị > 0 → tạo node mới với giá trị đó
3. Thêm node mới vào danh sách kết quả

**Lưu ý:** Tạo node MỚI, không copy con trỏ từ list gốc!

**Ví dụ sử dụng:**

```cpp
List l, l2;
initList(l);
initList(l2);

// l chứa: 22, 79, -50, 36, -10, 66
initData(l);

// Lọc các số dương vào l2
timGiaTriDuong(l, l2);
// l2 chứa: 22, 79, 36, 66
```

---

## 📖 3. Thao Tác Xóa Node

### 3.1 Xóa node đầu danh sách

```cpp
void xoaNodeDau(List& l) {
    // Trường hợp 1: Danh sách rỗng
    if (l.pHead == nullptr) {
        return;
    }

    // Bước 1: Lưu địa chỉ node đầu
    Node* p = l.pHead;

    // Bước 2: Di chuyển pHead sang node tiếp theo
    l.pHead = l.pHead->pNext;

    // Bước 3: Giải phóng node cũ
    delete p;

    // Bước 4: Nếu danh sách trở nên rỗng, cập nhật pTail
    if (l.pHead == nullptr) {
        l.pTail = nullptr;
    }
}
```

**Minh họa xóa đầu:**

```
Trước:  pHead -> [10] -> [20] -> [30] -> NULL
                  ↑
               p (lưu lại)

Sau bước 2: pHead -> [20] -> [30] -> NULL
                      ↑
                   pHead mới

Sau bước 3: [10] bị xóa (delete p)
Kết quả:  pHead -> [20] -> [30] -> NULL
```

**Độ phức tạp: O(1)**

### 3.2 Xóa node cuối danh sách

```cpp
void xoaNodeCuoi(List& l) {
    // Trường hợp 1: Danh sách rỗng
    if (l.pHead == nullptr) {
        return;
    }

    // Trường hợp 2: Danh sách chỉ có 1 phần tử
    if (l.pHead == l.pTail) {
        delete l.pHead;
        l.pHead = nullptr;
        l.pTail = nullptr;
        return;
    }

    // Trường hợp 3: Danh sách có nhiều phần tử
    // Bước 1: Tìm node trước node cuối
    Node* p = l.pHead;
    while (p->pNext != l.pTail) {
        p = p->pNext;
    }

    // Bước 2: Xóa node cuối
    delete l.pTail;

    // Bước 3: Cập nhật pTail
    l.pTail = p;
    l.pTail->pNext = nullptr;
}
```

**Minh họa xóa cuối:**

```
Trước:  pHead -> [10] -> [20] -> [30] -> NULL
                          ↑       ↑
                          p     pTail

Sau khi xóa [30]:
        pHead -> [10] -> [20] -> NULL
                          ↑
                       pTail mới
```

**Độ phức tạp: O(n)** (phải duyệt để tìm node trước cuối)

---

## 📖 4. Quản Lý Sinh Viên Với Danh Sách Liên Kết

### 4.1 Định nghĩa struct SinhVien

```cpp
struct SinhVien {
    string maSV;      // Mã sinh viên
    string hoTen;     // Họ tên
    float diemTB;     // Điểm trung bình
    string xepLoai;   // Xếp loại

    // Constructor
    SinhVien(string ma, string ten, float diem)
        : maSV(ma), hoTen(ten), diemTB(diem) {
        xepLoai = tinhXepLoai();  // Tự động tính xếp loại
    }

    // Hàm tính xếp loại
    string tinhXepLoai() {
        if (diemTB >= 9.0) return "Xuat sac";
        if (diemTB >= 8.0) return "Gioi";
        if (diemTB >= 6.5) return "Kha";
        if (diemTB >= 5.0) return "Trung binh";
        return "Yeu";
    }

    // Hàm in thông tin
    void display() const {
        cout << "| MSV: " << setw(5) << maSV
             << " | Ten: " << setw(20) << left << hoTen
             << " | DTB: " << fixed << setprecision(2) << diemTB
             << " | Xep loai: " << setw(10) << left << xepLoai
             << " |" << endl;
    }
};
```

### 4.2 Định nghĩa Node chứa SinhVien

```cpp
struct Node {
    SinhVien data;   // Dữ liệu là một đối tượng SinhVien
    Node* next;      // Con trỏ đến node tiếp theo

    // Constructor
    Node(const SinhVien& sv) : data(sv), next(nullptr) {}
};
```

### 4.3 Lớp quản lý Danh Sách Sinh Viên

```cpp
class DSLienKetDon {
private:
    Node* head;  // Con trỏ đầu danh sách

public:
    // Constructor
    DSLienKetDon() : head(nullptr) {}

    // Destructor - Giải phóng bộ nhớ
    ~DSLienKetDon() {
        Node* current = head;
        while (current != nullptr) {
            Node* next = current->next;
            delete current;
            current = next;
        }
        head = nullptr;
    }
};
```

### 4.4 Thêm sinh viên vào đầu danh sách

```cpp
void themVaoDau(const SinhVien& sv) {
    Node* newNode = new Node(sv);
    newNode->next = head;
    head = newNode;
}
```

**Độ phức tạp: O(1)**

### 4.5 Thêm sinh viên vào cuối danh sách

```cpp
void themVaoCuoi(const SinhVien& sv) {
    Node* newNode = new Node(sv);

    // Trường hợp danh sách rỗng
    if (head == nullptr) {
        head = newNode;
        return;
    }

    // Duyệt đến node cuối cùng
    Node* current = head;
    while (current->next != nullptr) {
        current = current->next;
    }

    // Nối node mới vào cuối
    current->next = newNode;
}
```

**Độ phức tạp: O(n)** (do không có pTail)

### 4.6 In danh sách sinh viên

```cpp
void inDanhSach() const {
    if (head == nullptr) {
        cout << "Danh sach sinh vien rong." << endl;
        return;
    }

    cout << "\n=== DANH SACH SINH VIEN ===" << endl;
    cout << string(80, '-') << endl;

    Node* current = head;
    while (current != nullptr) {
        current->data.display();
        current = current->next;
    }

    cout << string(80, '-') << endl;
}
```

### 4.7 Tìm kiếm sinh viên theo mã

```cpp
void timKiemTheoMaSV(const string& maCanTim) const {
    Node* current = head;

    while (current != nullptr) {
        if (current->data.maSV == maCanTim) {
            cout << "\n[Tim thay SV co ma " << maCanTim << "]:" << endl;
            current->data.display();
            return;
        }
        current = current->next;
    }

    cout << "\nKhong tim thay sinh vien co ma '" << maCanTim << "'." << endl;
}
```

### 4.8 Tìm sinh viên có điểm cao nhất

```cpp
void timSVCaoNhat() const {
    if (head == nullptr) {
        cout << "\nDanh sach rong, khong tim duoc SV." << endl;
        return;
    }

    // Khởi tạo SV max là SV đầu tiên
    const SinhVien* maxSV = &(head->data);
    Node* current = head->next;

    while (current != nullptr) {
        if (current->data.diemTB > maxSV->diemTB) {
            maxSV = &(current->data);
        }
        current = current->next;
    }

    cout << "\n[SV co Diem TB Cao Nhat]:" << endl;
    maxSV->display();
}
```

### 4.9 Tìm sinh viên có điểm thấp nhất

```cpp
void timSVThapNhat() const {
    if (head == nullptr) {
        cout << "\nDanh sach rong, khong tim duoc SV." << endl;
        return;
    }

    const SinhVien* minSV = &(head->data);
    Node* current = head->next;

    while (current != nullptr) {
        if (current->data.diemTB < minSV->diemTB) {
            minSV = &(current->data);
        }
        current = current->next;
    }

    cout << "\n[SV co Diem TB Thap Nhat]:" << endl;
    minSV->display();
}
```

---

## 📖 5. Ví Dụ Sử Dụng Hoàn Chỉnh

```cpp
int main() {
    // Khởi tạo danh sách sinh viên
    DSLienKetDon ds_sv;

    // Tạo các đối tượng SinhVien
    SinhVien sv1("SV001", "Nguyen Van A", 7.5);   // Khá
    SinhVien sv2("SV002", "Tran Thi B", 9.2);     // Xuất sắc (Max)
    SinhVien sv3("SV003", "Le Dinh C", 4.8);      // Yếu (Min)
    SinhVien sv4("SV004", "Pham Thu D", 8.1);     // Giỏi
    SinhVien sv5("SV005", "Hoang K", 6.0);        // Trung bình

    // Thêm sinh viên vào danh sách
    ds_sv.themVaoCuoi(sv1);  // List: [SV001]
    ds_sv.themVaoCuoi(sv2);  // List: [SV001, SV002]
    ds_sv.themVaoDau(sv3);   // List: [SV003, SV001, SV002]
    ds_sv.themVaoCuoi(sv4);  // List: [SV003, SV001, SV002, SV004]
    ds_sv.themVaoDau(sv5);   // List: [SV005, SV003, SV001, SV002, SV004]

    // In danh sách
    ds_sv.inDanhSach();

    // Tìm kiếm
    ds_sv.timKiemTheoMaSV("SV002");  // Tìm thấy
    ds_sv.timKiemTheoMaSV("SV999");  // Không tìm thấy

    // Tìm SV điểm cao nhất và thấp nhất
    ds_sv.timSVCaoNhat();   // Tran Thi B - 9.2
    ds_sv.timSVThapNhat();  // Le Dinh C - 4.8

    return 0;
}
```

---

## 📝 Tóm Tắt Các Hàm

| Hàm                     | Chức năng            | Độ phức tạp |
| ----------------------- | -------------------- | ----------- |
| `timGTNN(l)`            | Tìm giá trị nhỏ nhất | O(n)        |
| `timGTLN(l)`            | Tìm giá trị lớn nhất | O(n)        |
| `timGiaTriDuong(l, l2)` | Lọc các số dương     | O(n)        |
| `xoaNodeDau(l)`         | Xóa node đầu         | O(1)        |
| `xoaNodeCuoi(l)`        | Xóa node cuối        | O(n)        |
| `themVaoDau(sv)`        | Thêm SV vào đầu      | O(1)        |
| `themVaoCuoi(sv)`       | Thêm SV vào cuối     | O(n)        |
| `timKiemTheoMaSV(ma)`   | Tìm SV theo mã       | O(n)        |
| `timSVCaoNhat()`        | Tìm SV điểm cao nhất | O(n)        |

---

## ⚠️ Lưu Ý Quan Trọng

1. **Destructor quan trọng** - Phải giải phóng tất cả node khi hủy danh sách
2. **Khi xóa node** - Luôn lưu địa chỉ trước khi xóa
3. **Xóa cuối** - Cần duyệt để tìm node trước cuối
4. **Khi lọc dữ liệu** - Tạo node MỚI, không copy con trỏ
5. **Kiểm tra nullptr** - Luôn kiểm tra trước khi truy cập
