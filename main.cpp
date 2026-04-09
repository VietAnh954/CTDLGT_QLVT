/*
    File: main.cpp
    Mô tả: File chính của chương trình Quản lý Vật tư
    Chức năng: Khởi tạo dữ liệu, vòng lặp menu chính, gọi các module
    
    Hướng dẫn biên dịch (trong VS Code Terminal):
    g++ -o QLVT.exe main.cpp VatTu.cpp NhanVien.cpp HoaDon.cpp XuLyFile.cpp GiaoDien.cpp -std=c++11
    
    Hoặc sử dụng lệnh:
    g++ -o QLVT.exe *.cpp -std=c++11
    
    Chạy chương trình:
    ./QLVT.exe hoặc QLVT.exe
*/

#include "mylib.h"
#include "CauTruc.h"
#include "VatTu.h"
#include "NhanVien.h"
#include "HoaDon.h"
#include "XuLyFile.h"
#include "GiaoDien.h"
#include <iostream>
#include <windows.h>
using namespace std;

// ===================== BIẾN TOÀN CỤC =====================
// Khai báo các biến lưu trữ dữ liệu chính của chương trình

treeVT cayVatTu = NULL;           // Cây AVL lưu danh sách vật tư
DS_NHANVIEN dsNhanVien;         // Mảng con trỏ lưu danh sách nhân viên

// ===================== HÀM KHỞI TẠO =====================

// Khởi tạo dữ liệu ban đầu
void KhoiTao() {
    cayVatTu = NULL;                 // Cây vật tư rỗng
    KhoiTaoDSNV(dsNhanVien);         // Danh sách nhân viên rỗng
}

// ===================== HÀM DỌN DẸP =====================

// Giải phóng toàn bộ bộ nhớ trước khi thoát
void DonDep() {
    // Giải phóng cây vật tư
    GiaiPhongCayAVL(cayVatTu);
    
    // Giải phóng danh sách nhân viên (bao gồm hóa đơn)
    for (int i = 0; i < dsNhanVien.n; i++) {
        if (dsNhanVien.nodes[i] != NULL) {
            // Giải phóng danh sách hóa đơn của nhân viên
            HuyDanhSachHoaDon(dsNhanVien.nodes[i]->dshd);
        }
    }
    HuyDanhSachNhanVien(dsNhanVien);
}

// ===================== HÀM HIỂN THỊ THỐNG KÊ NHANH =====================

// Hiển thị thông tin thống kê trên menu chính
void HienThongKeTongQuan() {
    int soVT = DemSoLuongVatTu(cayVatTu);
    int soNV = dsNhanVien.n;
    
    // Đếm tổng số hóa đơn
    int soHD = 0;
    for (int i = 0; i < dsNhanVien.n; i++) {
        PTRHD hd = dsNhanVien.nodes[i]->dshd;
        while (hd != NULL) {
            soHD++;
            hd = hd->next;
        }
    }
    
    gotoxy(70, 15);
    SetColor(MAU_XANH_NHAT);
    cout << "THONG KE NHANH";
    SetColor(MAU_TRANG);
    
    gotoxy(70, 17);
    cout << "So vat tu: " << soVT;
    gotoxy(70, 18);
    cout << "So nhan vien: " << soNV;
    gotoxy(70, 19);
    cout << "So hoa don: " << soHD;
}

// ===================== HÀM XỬ LÝ MENU =====================

// Xử lý chức năng dựa trên lựa chọn từ menu
void XuLyChucNang(int luaChon) {
    switch (luaChon) {
        case 1:
            // Quản lý vật tư
            MenuQuanLyVatTu(cayVatTu);
            break;
            
        case 2:
            // Quản lý nhân viên
            MenuQuanLyNhanVien(dsNhanVien);
            break;
            
        case 3:
            // Quản lý hóa đơn
            MenuQuanLyHoaDon(cayVatTu, dsNhanVien);
            break;
            
        case 4:
            // Đọc dữ liệu
            clrscr();
            // Xóa dữ liệu cũ trước khi đọc
            DonDep();
            KhoiTao();
            DocTatCaFile(cayVatTu, dsNhanVien);
            ChoPhimBatKy();
            break;
            
        case 0:
        case -1:
            // Lưu & Thoát chương trình (cả khi nhấn ESC)
            break;
            
        default:
            // Lựa chọn không hợp lệ
            HienThongBaoLoi("Lua chon khong hop le!");
            ChoPhimBatKy();
    }
}

// ===================== HÀM XÁC NHẬN THOÁT =====================

// Tự động lưu dữ liệu trước khi thoát
void XacNhanThoat() {
    clrscr();
    VeKhungCoTieuDe(30, 10, 90, 18, "LUU DU LIEU & THOAT");
    
    gotoxy(40, 13);
    SetColor(MAU_XANH_LA);
    cout << "Dang luu du lieu...";
    SetColor(MAU_TRANG);
    
    // Tự động lưu dữ liệu
    LuuTatCaFile(cayVatTu, dsNhanVien);
    
    gotoxy(40, 15);
    SetColor(MAU_XANH_LA);
    cout << "Luu thanh cong!";
    SetColor(MAU_TRANG);
    Sleep(1000);
}

// ===================== HÀM MAIN =====================

int main() {
    // Thiết lập UTF-8 cho tiếng Việt
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    
    // Thiết lập console
    ThietLapConsole();
    
    // Khởi tạo dữ liệu
    KhoiTao();
    
    // Hiển thị màn hình chào
    HienManHinhChao();
    
    // Tự động đọc dữ liệu từ file (nếu có)
    clrscr();
    cout << "\n  Dang tai du lieu..." << endl;
    DocTatCaFile(cayVatTu, dsNhanVien);
    Sleep(1000);                     // Chờ 1 giây để hiển thị
    
    // Vòng lặp chính của chương trình
    int luaChon;
    do {
        // Hiển thị menu chính và lấy lựa chọn
        luaChon = HienMenuChinh();
        
        // Xử lý chức năng được chọn
        XuLyChucNang(luaChon);
        
    } while (luaChon != 0 && luaChon != -1);
    
    // Xác nhận thoát và lưu dữ liệu
    XacNhanThoat();
    
    // Dọn dẹp bộ nhớ
    DonDep();
    
    // Thông báo thoát
    clrscr();
    gotoxy(40, 15);
    cout << "Cam on ban da su dung chuong trinh!";
    gotoxy(40, 17);
    cout << "Hen gap lai!";
    Sleep(2000);
    
    return 0;
}


