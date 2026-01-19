#include <iostream>
#include <iomanip>
#include <cstring>
using namespace std;

// Cấu trúc nhân viên
struct Employee {
    char maNV[20];        // Mã nhân viên
    char hoTen[50];       // Họ tên
    double luongCoBan;    // Lương cơ bản
    int soNgayLam;        // Số ngày làm việc
    double luongThang;    // Lương hằng tháng
};

// Yêu cầu 3: Tính và cập nhật lương cho nhân viên
// Công thức:
// - Lương tháng = lương cơ bản + số ngày làm việc * 180.000
// - Nếu lương tháng > 8.000.000 thì thưởng thêm 5%
// - Nếu lương cơ bản < 5.000.000 thì phụ cấp thêm 10%
void calculateSalary(Employee& emp) {
    // Tính lương tháng cơ bản
    emp.luongThang = emp.luongCoBan + emp.soNgayLam * 180000.0;

    // Thưởng 5% nếu lương tháng > 8.000.000
    if (emp.luongThang > 8000000.0) {
        emp.luongThang = emp.luongThang * 1.05;
    }

    // Phụ cấp 10% nếu lương cơ bản < 5.000.000
    if (emp.luongCoBan < 5000000.0) {
        emp.luongThang = emp.luongThang * 1.10;
    }
}

// Yêu cầu 4: Tính tổng lương tháng công ty phải trả cho tất cả nhân viên
double calculateTotalSalary(Employee* employees, int n) {
    double total = 0.0;
    for (int i = 0; i < n; i++) {
        total += (employees + i)->luongThang;
    }
    return total;
}

// Yêu cầu 5: Tính tổng lương tháng của các nhân viên có lương cơ bản dưới 5 triệu
double calculateTotalSalaryUnder5M(Employee* employees, int n) {
    double total = 0.0;
    for (int i = 0; i < n; i++) {
        if ((employees + i)->luongCoBan < 5000000.0) {
            total += (employees + i)->luongThang;
        }
    }
    return total;
}

// Yêu cầu 6: Tìm nhân viên theo mã nhân viên
Employee* findEmployeeByID(Employee* employees, int n, const char* maNV) {
    for (int i = 0; i < n; i++) {
        if (strcmp((employees + i)->maNV, maNV) == 0) {
            return (employees + i);
        }
    }
    return nullptr; // Không tìm thấy
}

// Yêu cầu 7: Tìm nhân viên có lương tháng thấp nhất
Employee* findLowestMonthlySalary(Employee* employees, int n) {
    if (n == 0) return nullptr;

    Employee* lowest = employees;
    for (int i = 1; i < n; i++) {
        if ((employees + i)->luongThang < lowest->luongThang) {
            lowest = (employees + i);
        }
    }
    return lowest;
}

// Yêu cầu 8: Tìm nhân viên có lương cơ bản cao nhất
Employee* findHighestBasicSalary(Employee* employees, int n) {
    if (n == 0) return nullptr;

    Employee* highest = employees;
    for (int i = 1; i < n; i++) {
        if ((employees + i)->luongCoBan > highest->luongCoBan) {
            highest = (employees + i);
        }
    }
    return highest;
}

// Hàm in thông tin một nhân viên
void printEmployee(const Employee& emp) {
    cout << left << setw(12) << emp.maNV
         << setw(25) << emp.hoTen
         << right << setw(15) << fixed << setprecision(0) << emp.luongCoBan
         << setw(12) << emp.soNgayLam
         << setw(18) << fixed << setprecision(0) << emp.luongThang << endl;
}

// Yêu cầu 2: Xuất danh sách nhân viên trong công ty
void printEmployeeList(Employee* employees, int n) {
    cout << "\n" << string(85, '=') << endl;
    cout << "DANH SACH NHAN VIEN TRONG CONG TY" << endl;
    cout << string(85, '=') << endl;
    cout << left << setw(12) << "Ma NV"
         << setw(25) << "Ho Ten"
         << right << setw(15) << "Luong Co Ban"
         << setw(12) << "So Ngay"
         << setw(18) << "Luong Thang" << endl;
    cout << string(85, '-') << endl;

    for (int i = 0; i < n; i++) {
        printEmployee(*(employees + i));
    }
    cout << string(85, '=') << endl;
}

// Yêu cầu 1: Tạo dữ liệu 10 nhân viên để kiểm thử
void createTestData(Employee*& employees, int& n) {
    n = 10;
    employees = new Employee[n];

    // Nhân viên 1
    strcpy(employees[0].maNV, "NV001");
    strcpy(employees[0].hoTen, "Nguyen Van A");
    employees[0].luongCoBan = 4500000.0;
    employees[0].soNgayLam = 22;
    calculateSalary(employees[0]);

    // Nhân viên 2
    strcpy(employees[1].maNV, "NV002");
    strcpy(employees[1].hoTen, "Tran Thi B");
    employees[1].luongCoBan = 6000000.0;
    employees[1].soNgayLam = 24;
    calculateSalary(employees[1]);

    // Nhân viên 3
    strcpy(employees[2].maNV, "NV003");
    strcpy(employees[2].hoTen, "Le Van C");
    employees[2].luongCoBan = 3500000.0;
    employees[2].soNgayLam = 20;
    calculateSalary(employees[2]);

    // Nhân viên 4
    strcpy(employees[3].maNV, "NV004");
    strcpy(employees[3].hoTen, "Pham Thi D");
    employees[3].luongCoBan = 8000000.0;
    employees[3].soNgayLam = 26;
    calculateSalary(employees[3]);

    // Nhân viên 5
    strcpy(employees[4].maNV, "NV005");
    strcpy(employees[4].hoTen, "Hoang Van E");
    employees[4].luongCoBan = 4200000.0;
    employees[4].soNgayLam = 23;
    calculateSalary(employees[4]);

    // Nhân viên 6
    strcpy(employees[5].maNV, "NV006");
    strcpy(employees[5].hoTen, "Vu Thi F");
    employees[5].luongCoBan = 5500000.0;
    employees[5].soNgayLam = 25;
    calculateSalary(employees[5]);

    // Nhân viên 7
    strcpy(employees[6].maNV, "NV007");
    strcpy(employees[6].hoTen, "Dang Van G");
    employees[6].luongCoBan = 4800000.0;
    employees[6].soNgayLam = 21;
    calculateSalary(employees[6]);

    // Nhân viên 8
    strcpy(employees[7].maNV, "NV008");
    strcpy(employees[7].hoTen, "Bui Thi H");
    employees[7].luongCoBan = 7000000.0;
    employees[7].soNgayLam = 27;
    calculateSalary(employees[7]);

    // Nhân viên 9
    strcpy(employees[8].maNV, "NV009");
    strcpy(employees[8].hoTen, "Do Van I");
    employees[8].luongCoBan = 3800000.0;
    employees[8].soNgayLam = 19;
    calculateSalary(employees[8]);

    // Nhân viên 10
    strcpy(employees[9].maNV, "NV010");
    strcpy(employees[9].hoTen, "Ngo Thi K");
    employees[9].luongCoBan = 5200000.0;
    employees[9].soNgayLam = 24;
    calculateSalary(employees[9]);
}

int main() {
    Employee* employees = nullptr;
    int n = 0;

    // Yêu cầu 1: Tạo dữ liệu 10 nhân viên
    cout << "=== YEU CAU 1: Tao du lieu 10 nhan vien ===" << endl;
    createTestData(employees, n);
    cout << "Da tao du lieu cho " << n << " nhan vien." << endl;
    cout << endl;

    // Yêu cầu 2: Xuất danh sách nhân viên
    cout << "=== YEU CAU 2: Xuat danh sach nhan vien ===" << endl;
    printEmployeeList(employees, n);
    cout << endl;

    // Yêu cầu 3: Tính và cập nhật lương (đã tính khi tạo dữ liệu)
    cout << "=== YEU CAU 3: Tinh va cap nhat luong ===" << endl;
    cout << "Luong da duoc tinh khi tao du lieu." << endl;
    cout << "Cong thuc:" << endl;
    cout << "- Luong thang = luong co ban + so ngay lam * 180.000" << endl;
    cout << "- Neu luong thang > 8.000.000: thuong them 5%" << endl;
    cout << "- Neu luong co ban < 5.000.000: phu cap them 10%" << endl;
    cout << endl;

    // Yêu cầu 4: Tính tổng lương tháng công ty phải trả
    cout << "=== YEU CAU 4: Tong luong thang cong ty phai tra ===" << endl;
    double totalSalary = calculateTotalSalary(employees, n);
    cout << "Tong luong thang: " << fixed << setprecision(0) << totalSalary << " VND" << endl;
    cout << endl;

    // Yêu cầu 5: Tính tổng lương tháng của nhân viên có lương cơ bản < 5 triệu
    cout << "=== YEU CAU 5: Tong luong thang cua NV co luong co ban < 5 trieu ===" << endl;
    double totalUnder5M = calculateTotalSalaryUnder5M(employees, n);
    cout << "Tong luong thang: " << fixed << setprecision(0) << totalUnder5M << " VND" << endl;
    cout << endl;

    // Yêu cầu 6: Tìm nhân viên theo mã
    cout << "=== YEU CAU 6: Tim nhan vien theo ma ===" << endl;
    char searchID[20] = "NV003";
    Employee* found = findEmployeeByID(employees, n, searchID);
    if (found != nullptr) {
        cout << "Tim thay nhan vien:" << endl;
        printEmployee(*found);
    } else {
        cout << "Khong tim thay nhan vien co ma: " << searchID << endl;
    }

    strcpy(searchID, "NV999");
    found = findEmployeeByID(employees, n, searchID);
    if (found != nullptr) {
        cout << "Tim thay nhan vien:" << endl;
        printEmployee(*found);
    } else {
        cout << "Khong tim thay nhan vien co ma: " << searchID << endl;
    }
    cout << endl;

    // Yêu cầu 7: Tìm nhân viên có lương tháng thấp nhất
    cout << "=== YEU CAU 7: Tim nhan vien co luong thang thap nhat ===" << endl;
    Employee* lowest = findLowestMonthlySalary(employees, n);
    if (lowest != nullptr) {
        cout << "Nhan vien co luong thang thap nhat:" << endl;
        printEmployee(*lowest);
    }
    cout << endl;

    // Yêu cầu 8: Tìm nhân viên có lương cơ bản cao nhất
    cout << "=== YEU CAU 8: Tim nhan vien co luong co ban cao nhat ===" << endl;
    Employee* highest = findHighestBasicSalary(employees, n);
    if (highest != nullptr) {
        cout << "Nhan vien co luong co ban cao nhat:" << endl;
        printEmployee(*highest);
    }
    cout << endl;

    // Giải phóng bộ nhớ
    delete[] employees;
    employees = nullptr;

    return 0;
}

