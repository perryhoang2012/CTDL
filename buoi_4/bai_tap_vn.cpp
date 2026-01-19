#include <iostream>
#include <string>
#include <iomanip> // Để định dạng điểm TB

using namespace std;

// 1. Định nghĩa cấu trúc SinhVien
struct SinhVien {
    string maSV;
    string hoTen;
    float diemTB;
    string xepLoai;

    // Constructor để khởi tạo dữ liệu
    SinhVien(string ma, string ten, float diem)
        : maSV(ma), hoTen(ten), diemTB(diem) {
        xepLoai = tinhXepLoai(); // Tự động tính xếp loại khi tạo SV
    }

    // Hàm tính toán xếp loại
    string tinhXepLoai() {
        if (diemTB >= 9.0) return "Xuat sac";
        if (diemTB >= 8.0) return "Gioi";
        if (diemTB >= 6.5) return "Kha";
        if (diemTB >= 5.0) return "Trung binh";
        return "Yeu";
    }

    // Hàm in thông tin SV
    void display() const {
        cout << "| MSV: " << setw(5) << maSV
             << " | Ten: " << setw(20) << left << hoTen
             << " | DTB: " << fixed << setprecision(2) << diemTB
             << " | Xep loai: " << setw(10) << left << xepLoai << " |" << endl;
    }
};

// 2. Định nghĩa cấu trúc Node để lưu trữ SV và con trỏ next
// 3. Khởi tạo địa chỉ node từ kiểu SinhVien
struct Node {
    SinhVien data; // Dữ liệu của Node là một đối tượng SinhVien
    Node* next;    // Con trỏ trỏ đến Node tiếp theo

    // Constructor cho Node
    Node(const SinhVien& sv) : data(sv), next(nullptr) {}
};

// 2. Định nghĩa cấu trúc Danh sách liên kết đơn quản lý sinh viên
// 3. Khởi tạo danh sách liên kết đơn
class DSLienKetDon {
private:
    Node* head; // Con trỏ đầu danh sách

public:
    // Constructor khởi tạo danh sách rỗng
    DSLienKetDon() : head(nullptr) {}

    // Destructor: Giải phóng bộ nhớ khi đối tượng bị hủy (Quan trọng trong C++)
    ~DSLienKetDon() {
        Node* current = head;
        while (current != nullptr) {
            Node* next = current->next;
            delete current; // Giải phóng Node hiện tại
            current = next;
        }
        head = nullptr;
    }

    // 4. Thêm sinh viên vào đầu danh sách (O(1))
    void themVaoDau(const SinhVien& sv) {
        Node* newNode = new Node(sv);
        newNode->next = head;
        head = newNode;
    }

    // 5. Thêm sinh viên vào cuối danh sách (O(n))
    void themVaoCuoi(const SinhVien& sv) {
        Node* newNode = new Node(sv);

        // Trường hợp danh sách rỗng
        if (head == nullptr) {
            head = newNode;
            return;
        }

        // Duyệt đến nút cuối cùng
        Node* current = head;
        while (current->next != nullptr) {
            current = current->next;
        }

        // Nối nút cuối cùng với nút mới
        current->next = newNode;
    }

    // 7. In danh sách sinh viên (O(n))
    void inDanhSach() const {
        if (head == nullptr) {
            cout << "Danh sach sinh vien rong." << endl;
            return;
        }

        cout << "\n=== DANH SACH SINH VIEN ===" << endl;
        cout << "---------------------------------------------------------------------------------" << endl;
        Node* current = head;
        while (current != nullptr) {
            current->data.display();
            current = current->next;
        }
        cout << "---------------------------------------------------------------------------------" << endl;
    }

    // 9. Tìm kiếm sinh viên theo mã sinh viên (O(n))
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

    // 8. & 10. Tìm sinh viên có điểm trung bình cao nhất (O(n))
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

    // 11. Tìm SV có trung bình thấp nhất (O(n))
    void timSVThapNhat() const {
        if (head == nullptr) {
            cout << "\nDanh sach rong, khong tim duoc SV." << endl;
            return;
        }

        // Khởi tạo SV min là SV đầu tiên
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
};

// Hàm main để chạy thử nghiệm
int main() {
    // 6. Khởi tạo dữ liệu cho danh sách sinh viên
    DSLienKetDon ds_sv;

    // Tạo các đối tượng SinhVien (Test case)
    SinhVien sv1("SV001", "Nguyen Van A", 7.5);  // Khá
    SinhVien sv2("SV002", "Tran Thi B", 9.2);    // Xuất sắc (Max)
    SinhVien sv3("SV003", "Le Dinh C", 4.8);    // Yếu (Min)
    SinhVien sv4("SV004", "Pham Thu D", 8.1);    // Giỏi
    SinhVien sv5("SV005", "Hoang K", 6.0);      // Trung binh

    // Thêm sinh viên vào danh sách
    ds_sv.themVaoCuoi(sv1); // List: [SV001]
    ds_sv.themVaoCuoi(sv2); // List: [SV001, SV002]
    ds_sv.themVaoDau(sv3);  // List: [SV003, SV001, SV002]
    ds_sv.themVaoCuoi(sv4); // List: [SV003, SV001, SV002, SV004]
    ds_sv.themVaoDau(sv5);  // List: [SV005, SV003, SV001, SV002, SV004]

    // 7. In danh sách sinh viên
    ds_sv.inDanhSach();

    // 9. Tìm kiếm sinh viên theo mã
    ds_sv.timKiemTheoMaSV("SV002");
    ds_sv.timKiemTheoMaSV("SV999"); // Test trường hợp không tìm thấy

    // 8. & 10. Tìm SV có trung bình cao nhất
    ds_sv.timSVCaoNhat();

    // 11. Tìm SV có trung bình thấp nhất
    ds_sv.timSVThapNhat();

    return 0;
}