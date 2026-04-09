/*
    File: CauTruc.h
    Mô tả: Khai báo tất cả các cấu trúc dữ liệu theo file khaibao.txt cung cấp
    Bao gồm: VATTU, nodeVT (AVL), NHANVIEN, DS_NHANVIEN (Mảng con trỏ), 
             HOADON, nodeHD (DSLK đơn), CT_HOADON, nodeCTHD (DSLK đơn)
*/

#ifndef CAUTRUC_H
#define CAUTRUC_H

#include <string.h>
#include <stdio.h>

// ===================== HẰNG SỐ - THEO x =====================
const int MAX_NV = 500;            // Số lượng nhân viên tối đa

// ===================== CẤU TRÚC VẬT TƯ - THEO x =====================
struct VATTU {
    char MAVT[11];                 // Mã vật tư C10 + '\0'
    char TENVT[51];                // Tên vật tư
    char DVT[11];                  // Đơn vị tính
    int SoLuongTon;                // Số lượng tồn (int, không phải float)
    int height;                    // Chiều cao node AVL
};

struct nodeVT {
    VATTU vt;                      // Thông tin vật tư
    nodeVT *left;                  // Con trái
    nodeVT *right;                 // Con phải
};
typedef nodeVT* treeVT;            // Kiểu cây vật tư

// ===================== CẤU TRÚC CHI TIẾT HÓA ĐƠN - THEO x =====================
struct CT_HOADON {
    char MAVT[11];                 // Mã vật tư
    int SoLuong;                   // Số lượng (int, không phải float)
    float DonGia;                  // Đơn giá
    float VAT;                     // % VAT
};

struct nodeCTHD {
    CT_HOADON cthd;                // Thông tin chi tiết hóa đơn
    nodeCTHD *next;                // Con trỏ kế tiếp
};
typedef nodeCTHD* PTRCTHD;         // Kiểu con trỏ chi tiết hóa đơn

// ===================== CẤU TRÚC NGÀY - THEO x =====================
struct Date {
    int ngay;
    int thang;
    int nam;
};

// ===================== CẤU TRÚC HÓA ĐƠN - THEO x =====================
struct HOADON {
    char SoHD[21];                 // Số hóa đơn C20 + '\0'
    Date NgayLap;                  // Ngày lập hóa đơn
    char Loai;                     // Loại: 'N' = Nhập, 'X' = Xuất
    PTRCTHD dscthd;                // Danh sách chi tiết (khởi tạo NULL bên ngoài)
};

struct nodeHD {
    HOADON hd;                     // Thông tin hóa đơn
    nodeHD *next;                  // Con trỏ kế tiếp
};
typedef nodeHD* PTRHD;             // Kiểu con trỏ hóa đơn

// ===================== CẤU TRÚC NHÂN VIÊN - THEO x =====================
struct NHANVIEN {
    char MANV[11];                 // Mã nhân viên
    char HO[31];                   // Họ nhân viên
    char TEN[21];                  // Tên nhân viên
    char PHAI[10];                 // Phái: NAM/NU (tăng size cho tiếng Việt UTF-8)
    PTRHD dshd;                    // Danh sách hóa đơn (khởi tạo NULL bên ngoài)
};

// ===================== CẤU TRÚC DANH SÁCH NHÂN VIÊN - THEO x =====================
struct DS_NHANVIEN {
    int n;                         // Số lượng nhân viên (khởi tạo = 0 bên ngoài)
    NHANVIEN* nodes[MAX_NV];       // Mảng con trỏ nhân viên
};

// ===================== HÀM KHỞI TẠO =====================
// Khởi tạo cấu trúc Date
inline void KhoiTaoNgay(Date &d, int ngay = 1, int thang = 1, int nam = 2024) {
    d.ngay = ngay;
    d.thang = thang;
    d.nam = nam;
}

// Khởi tạo danh sách nhân viên rỗng
inline void KhoiTaoDSNV(DS_NHANVIEN &ds) {
    ds.n = 0;
    for (int i = 0; i < MAX_NV; i++) {
        ds.nodes[i] = NULL;
    }
}

// Khởi tạo HOADON
inline void KhoiTaoHoaDon(HOADON &hd) {
    hd.dscthd = NULL;
}

// Khởi tạo NHANVIEN
inline void KhoiTaoNhanVien(NHANVIEN &nv) {
    nv.dshd = NULL;
}

// ===================== HÀM SO SÁNH NGÀY =====================
// So sánh 2 ngày: trả về -1 nếu d1 < d2, 0 nếu bằng, 1 nếu d1 > d2
inline int SoSanhNgay(Date d1, Date d2) {
    // So sánh năm trước
    if (d1.nam < d2.nam) return -1;
    if (d1.nam > d2.nam) return 1;
    
    // Nếu năm bằng nhau, so sánh tháng
    if (d1.thang < d2.thang) return -1;
    if (d1.thang > d2.thang) return 1;
    
    // Nếu tháng bằng nhau, so sánh ngày
    if (d1.ngay < d2.ngay) return -1;
    if (d1.ngay > d2.ngay) return 1;
    
    return 0; // Hai ngày bằng nhau
}

// Kiểm tra ngày có nằm trong khoảng [tuNgay, denNgay] không
inline bool NgayTrongKhoang(Date ngayKT, Date tuNgay, Date denNgay) {
    return (SoSanhNgay(ngayKT, tuNgay) >= 0 && SoSanhNgay(ngayKT, denNgay) <= 0);
}

// In ngày ra màn hình
inline void InNgay(Date d) {
    printf("%02d/%02d/%04d", d.ngay, d.thang, d.nam);
}

#endif // CAUTRUC_H
