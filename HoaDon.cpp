/*
    File: HoaDon.cpp
    Mô tả: Định nghĩa các hàm xử lý Hóa đơn và Chi tiết hóa đơn
    Bao gồm: Lập hóa đơn nhập/xuất, thêm/xóa chi tiết, in hóa đơn, thống kê
*/

#include "HoaDon.h"
#include "VatTu.h"
#include "NhanVien.h"
#include "GiaoDien.h"
#include "mylib.h"
#include <iostream>
#include <iomanip>
using namespace std;

// Các hằng số kích thước
const int MAX_SOHD = 21;
const int MAX_MAVT = 11;
const int MAX_MANV = 11;

// Hướng dẫn nhập liệu hóa đơn
const char* HUONGDAN_NHAP_HD[] = {
    "So HD: Tu dong (HD0001)",
    "Ma NV: Nhap ma nhan vien",
    "Date: dd/mm/yyyy",
    "---",
    "ESC: Huy nhap lieu"
};
const int SO_DONG_HD_HD = 5;

// ===================== HÀM XỬ LÝ CHI TIẾT HÓA ĐƠN =====================

// Tạo chi tiết hóa đơn mới
PTRCTHD TaoChiTietHD(const char* maVT, float soLuong, float donGia, float vat) {
    PTRCTHD ct = new nodeCTHD;     // Cấp phát bộ nhớ
    
    strcpy(ct->cthd.MAVT, maVT);
    ct->cthd.SoLuong = soLuong;
    ct->cthd.DonGia = donGia;
    ct->cthd.VAT = vat;
    ct->next = NULL;
    
    return ct;
}

// Thêm chi tiết vào cuối danh sách
void ThemChiTietHD(PTRCTHD &head, const char* maVT, float soLuong, float donGia, float vat) {
    PTRCTHD newNode = TaoChiTietHD(maVT, soLuong, donGia, vat);
    
    if (head == NULL) {
        head = newNode;              // Danh sách rỗng, thêm vào đầu
    }
    else {
        // Tìm node cuối
        PTRCTHD current = head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newNode;     // Thêm vào cuối
    }
}

// Xóa chi tiết hóa đơn theo mã vật tư
bool XoaChiTietHD(PTRCTHD &head, const char* maVT) {
    if (head == NULL) return false;
    
    // Trường hợp xóa node đầu
    if (strcmp(head->cthd.MAVT, maVT) == 0) {
        PTRCTHD temp = head;
        head = head->next;
        delete temp;
        return true;
    }
    
    // Tìm node cần xóa
    PTRCTHD prev = head;
    PTRCTHD current = head->next;
    
    while (current != NULL) {
        if (strcmp(current->cthd.MAVT, maVT) == 0) {
            prev->next = current->next;
            delete current;
            return true;
        }
        prev = current;
        current = current->next;
    }
    
    return false;                    // Không tìm thấy
}

// Tìm chi tiết hóa đơn theo mã vật tư
PTRCTHD TimChiTietHD(PTRCTHD head, const char* maVT) {
    PTRCTHD current = head;
    while (current != NULL) {
        if (strcmp(current->cthd.MAVT, maVT) == 0) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

// Tính tổng trị giá của một hóa đơn
float TinhTongTriGiaHD(PTRCTHD head) {
    float tongTriGia = 0;
    PTRCTHD current = head;
    
    while (current != NULL) {
        // Trị giá = Số lượng * Đơn giá * (1 + VAT/100)
        float triGia = current->cthd.SoLuong * current->cthd.DonGia * (1 + current->cthd.VAT / 100);
        tongTriGia += triGia;
        current = current->next;
    }
    
    return tongTriGia;
}

// Đếm số chi tiết trong hóa đơn
int DemChiTietHD(PTRCTHD head) {
    int count = 0;
    PTRCTHD current = head;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}

// Giải phóng danh sách chi tiết hóa đơn
void HuyDanhSachCTHD(PTRCTHD &head) {
    while (head != NULL) {
        PTRCTHD temp = head;
        head = head->next;
        delete temp;
    }
}

// ===================== HÀM XỬ LÝ HÓA ĐƠN =====================

// Tạo hóa đơn mới
PTRHD TaoHoaDon(const char* soHD, Date DateLap, char loai) {
    PTRHD hd = new nodeHD;      // Cấp phát bộ nhớ
    
    strcpy(hd->hd.SoHD, soHD);
    hd->hd.NgayLap = DateLap;
    hd->hd.Loai = loai;
    hd->hd.dscthd = NULL;              // Chưa có chi tiết
    hd->next = NULL;
    
    return hd;
}

// Thêm hóa đơn vào cuối danh sách
void ThemHoaDon(PTRHD &head, PTRHD hdMoi) {
    if (head == NULL) {
        head = hdMoi;                // Danh sách rỗng
    }
    else {
        // Tìm node cuối
        PTRHD current = head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = hdMoi;
    }
}

// Tìm hóa đơn trong danh sách của một nhân viên
PTRHD TimHOADONTrongDS(PTRHD head, const char* soHD) {
    PTRHD current = head;
    while (current != NULL) {
        if (strcmp(current->hd.SoHD, soHD) == 0) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

// Tìm hóa đơn theo số hóa đơn (trong toàn bộ danh sách nhân viên)
PTRHD TimHOADON(DS_NHANVIEN &dsNV, const char* soHD) {
    for (int i = 0; i < dsNV.n; i++) {
        PTRHD hd = TimHOADONTrongDS(dsNV.nodes[i]->dshd, soHD);
        if (hd != NULL) {
            return hd;
        }
    }
    return NULL;
}

// Kiểm tra số hóa đơn có trùng không
bool KiemTraTrungSoHD(DS_NHANVIEN &dsNV, const char* soHD) {
    return (TimHOADON(dsNV, soHD) != NULL);
}

// Đếm số hóa đơn
int DemHoaDon(PTRHD head) {
    int count = 0;
    PTRHD current = head;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}

// ===================== HÀM SINH SỐ HÓA ĐƠN TỰ ĐỘNG =====================

// Lấy số từ số hóa đơn (VD: "HD0023" -> 23)
int LaySoTuSoHD(const char* soHD) {
    if (strlen(soHD) <= 2) return 0;
    return atoi(soHD + 2);  // Bỏ qua "HD"
}

// Sinh số hóa đơn tiếp theo (HD0001, HD0002, ...)
void SinhSoHDTiepTheo(DS_NHANVIEN &dsNV, char* soHD) {
    int maxSo = 0;
    
    // Duyệt tất cả nhân viên và tìm số hóa đơn lớn nhất
    for (int i = 0; i < dsNV.n; i++) {
        PTRHD hd = dsNV.nodes[i]->dshd;
        while (hd != NULL) {
            int so = LaySoTuSoHD(hd->hd.SoHD);
            if (so > maxSo) {
                maxSo = so;
            }
            hd = hd->next;
        }
    }
    
    // Sinh số tiếp theo với định dạng HD + 4 số
    sprintf(soHD, "HD%04d", maxSo + 1);
}

// Kiểm tra năm nhuận
bool LaNamNhuan(int nam) {
    return (nam % 4 == 0 && nam % 100 != 0) || (nam % 400 == 0);
}

// Kiểm tra ngày hợp lệ
bool KiemTraDateHopLe(int Date, int thang, int nam) {
    if (nam < 1900 || nam > 2100) return false;
    if (thang < 1 || thang > 12) return false;
    if (Date < 1) return false;
    
    int DateTrongThang[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    
    // Tháng 2 năm nhuận có 29 ngày
    if (thang == 2 && LaNamNhuan(nam)) {
        return Date <= 29;
    }
    
    return Date <= DateTrongThang[thang];
}

// Giải phóng danh sách hóa đơn
void HuyDanhSachHoaDon(PTRHD &head) {
    while (head != NULL) {
        PTRHD temp = head;
        head = head->next;
        
        // Giải phóng danh sách chi tiết trước
        HuyDanhSachCTHD(temp->hd.dscthd);
        delete temp;
    }
}

// ===================== HÀM LẬP HÓA ĐƠN =====================

// Nhập ngày từ bàn phím
Date NhapDate() {
    Date n;
    cout << "    Nhap ngay (dd mm yyyy): ";
    cin >> n.ngay >> n.thang >> n.nam;
    return n;
}

// In ngày theo định dạng dd/mm/yyyy
void InDate(Date n) {
    cout << setfill('0') << setw(2) << n.ngay << "/"
         << setw(2) << n.thang << "/"
         << setw(4) << n.nam << setfill(' ');
}

// Lập hóa đơn nhập kho
void LapHOADONNhap(treeVT &root, DS_NHANVIEN &dsNV, const char* maNV) {
    // Tìm nhân viên
    NHANVIEN* nv = LayNhanVien(dsNV, maNV);
    if (nv == NULL) {
        cout << "  [Loi] Khong tim thay nhan vien!" << endl;
        return;
    }
    
    char soHD[MAX_SOHD];
    Date DateLap;
    
    cout << "\n  === LAP HOA DON NHAP ===" << endl;
    
    // Nhập số hóa đơn
    do {
        cout << "  Nhap so hoa don: ";
        cin.ignore();
        cin.getline(soHD, MAX_SOHD);
        
        // Xóa khoảng trắng thừa và chuyển hoa
        ChuanHoaChuoi(soHD);
        
        if (strlen(soHD) == 0) {
            cout << "  [Loi] So hoa don khong duoc rong!" << endl;
        }
        else if (KiemTraTrungSoHD(dsNV, soHD)) {
            cout << "  [Loi] So hoa don da ton tai!" << endl;
        }
        else break;
    } while (true);
    
    // Nhập ngày lập
    DateLap = NhapDate();
    
    // Tạo hóa đơn mới (Loại 'N' = Nhập)
    PTRHD hdMoi = TaoHoaDon(soHD, DateLap, 'N');
    
    // Nhập các chi tiết hóa đơn
    char tiepTuc;
    do {
        char maVT[MAX_MAVT];
        float soLuong, donGia, vat;
        
        cout << "\n  --- Nhap chi tiet vat tu ---" << endl;
        cout << "  Nhap ma vat tu: ";
        cin.ignore();
        cin.getline(maVT, MAX_MAVT);
        
        // Xóa khoảng trắng thừa và chuyển hoa
        ChuanHoaChuoi(maVT);
        
        // Kiểm tra vật tư có tồn tại
        treeVT vt = TimKiemVatTu(root, maVT);
        if (vt == NULL) {
            cout << "  [Loi] Khong tim thay vat tu!" << endl;
            cout << "  Tiep tuc nhap chi tiet khac? (Y/N): ";
            cin >> tiepTuc;
            continue;
        }
        
        cout << "  Ten vat tu: " << vt->vt.TENVT << endl;
        cout << "  Nhap so luong: ";
        cin >> soLuong;
        cout << "  Nhap don gia: ";
        cin >> donGia;
        cout << "  Nhap % VAT: ";
        cin >> vat;
        
        // Thêm chi tiết vào hóa đơn
        ThemChiTietHD(hdMoi->hd.dscthd, maVT, soLuong, donGia, vat);
        
        // Cập nhật số lượng tồn (nhập kho -> tăng số lượng)
        CapNhatSoLuongTon(root, maVT, soLuong, 'N');
        cout << "  [OK] Da them chi tiet va cap nhat so luong ton!" << endl;
        
        cout << "  Tiep tuc nhap chi tiet khac? (Y/N): ";
        cin >> tiepTuc;
        
    } while (tiepTuc == 'Y' || tiepTuc == 'y');
    
    // Thêm hóa đơn vào danh sách của nhân viên
    ThemHoaDon(nv->dshd, hdMoi);
    
    cout << "\n  [OK] Lap hoa don nhap thanh cong!" << endl;
    cout << "  Tong tri gia hoa don: " << fixed << setprecision(2) 
         << TinhTongTriGiaHD(hdMoi->hd.dscthd) << endl;
}

// Lập hóa đơn xuất kho
void LapHOADONXuat(treeVT &root, DS_NHANVIEN &dsNV, const char* maNV) {
    // Tìm nhân viên
    NHANVIEN* nv = LayNhanVien(dsNV, maNV);
    if (nv == NULL) {
        cout << "  [Loi] Khong tim thay nhan vien!" << endl;
        return;
    }
    
    char soHD[MAX_SOHD];
    Date DateLap;
    
    cout << "\n  === LAP HOA DON XUAT ===" << endl;
    
    // Nhập số hóa đơn
    do {
        cout << "  Nhap so hoa don: ";
        cin.ignore();
        cin.getline(soHD, MAX_SOHD);
        
        // Xóa khoảng trắng thừa và chuyển hoa
        ChuanHoaChuoi(soHD);
        
        if (strlen(soHD) == 0) {
            cout << "  [Loi] So hoa don khong duoc rong!" << endl;
        }
        else if (KiemTraTrungSoHD(dsNV, soHD)) {
            cout << "  [Loi] So hoa don da ton tai!" << endl;
        }
        else break;
    } while (true);
    
    // Nhập ngày lập
    DateLap = NhapDate();
    
    // Tạo hóa đơn mới (Loại 'X' = Xuất)
    PTRHD hdMoi = TaoHoaDon(soHD, DateLap, 'X');
    
    // Nhập các chi tiết hóa đơn
    char tiepTuc;
    do {
        char maVT[MAX_MAVT];
        float soLuong, donGia, vat;
        
        cout << "\n  --- Nhap chi tiet vat tu ---" << endl;
        cout << "  Nhap ma vat tu: ";
        cin.ignore();
        cin.getline(maVT, MAX_MAVT);
        
        // Xóa khoảng trắng thừa và chuyển hoa
        ChuanHoaChuoi(maVT);
        
        // Kiểm tra vật tư có tồn tại
        treeVT vt = TimKiemVatTu(root, maVT);
        if (vt == NULL) {
            cout << "  [Loi] Khong tim thay vat tu!" << endl;
            cout << "  Tiep tuc nhap chi tiet khac? (Y/N): ";
            cin >> tiepTuc;
            continue;
        }
        
        cout << "  Ten vat tu: " << vt->vt.TENVT << endl;
        cout << "  So luong ton hien tai: " << vt->vt.SoLuongTon << endl;
        cout << "  Nhap so luong xuat: ";
        cin >> soLuong;
        
        // Kiểm tra số lượng tồn có đủ không
        if (soLuong > vt->vt.SoLuongTon) {
            cout << "  [Loi] So luong xuat vuot qua so luong ton!" << endl;
            cout << "  So luong ton hien co: " << vt->vt.SoLuongTon << endl;
            cout << "  Tiep tuc nhap chi tiet khac? (Y/N): ";
            cin >> tiepTuc;
            continue;
        }
        
        cout << "  Nhap don gia: ";
        cin >> donGia;
        cout << "  Nhap % VAT: ";
        cin >> vat;
        
        // Thêm chi tiết vào hóa đơn
        ThemChiTietHD(hdMoi->hd.dscthd, maVT, soLuong, donGia, vat);
        
        // Cập nhật số lượng tồn (xuất kho -> giảm số lượng)
        CapNhatSoLuongTon(root, maVT, soLuong, 'X');
        cout << "  [OK] Da them chi tiet va cap nhat so luong ton!" << endl;
        
        cout << "  Tiep tuc nhap chi tiet khac? (Y/N): ";
        cin >> tiepTuc;
        
    } while (tiepTuc == 'Y' || tiepTuc == 'y');
    
    // Thêm hóa đơn vào danh sách của nhân viên
    ThemHoaDon(nv->dshd, hdMoi);
    
    cout << "\n  [OK] Lap hoa don xuat thanh cong!" << endl;
    cout << "  Tong tri gia hoa don: " << fixed << setprecision(2) 
         << TinhTongTriGiaHD(hdMoi->hd.dscthd) << endl;
}

// ===================== HÀM IN HÓA ĐƠN =====================

// Tìm nhân viên lập hóa đơn
NHANVIEN* TimNhanVienLapHD(DS_NHANVIEN &dsNV, const char* soHD) {
    for (int i = 0; i < dsNV.n; i++) {
        if (TimHOADONTrongDS(dsNV.nodes[i]->dshd, soHD) != NULL) {
            return dsNV.nodes[i];
        }
    }
    return NULL;
}

// In chi tiết một hóa đơn
void InHOADON(DS_NHANVIEN &dsNV, treeVT root, const char* soHD) {
    PTRHD hd = TimHOADON(dsNV, soHD);
    if (hd == NULL) {
        cout << "  [Loi] Khong tim thay hoa don!" << endl;
        return;
    }
    
    NHANVIEN* nv = TimNhanVienLapHD(dsNV, soHD);
    
    cout << "\n  ==================== HOA DON ====================" << endl;
    cout << "  So HD: " << hd->hd.SoHD << endl;
    cout << "  Date lap: ";
    InDate(hd->hd.NgayLap);
    cout << endl;
    cout << "  Loai: " << (hd->hd.Loai == 'N' ? "NHAP" : "XUAT") << endl;
    if (nv != NULL) {
        cout << "  Nhan vien lap: " << nv->HO << " " << nv->TEN << endl;
    }
    
    cout << "\n  --- Chi tiet hoa don ---" << endl;
    cout << "  +" << string(12, '-') << "+" << string(25, '-') << "+"
         << string(12, '-') << "+" << string(12, '-') << "+" 
         << string(10, '-') << "+" << string(15, '-') << "+" << endl;
    cout << "  | " << left << setw(10) << "Ma VT"
         << " | " << setw(23) << "Ten vat tu"
         << " | " << right << setw(10) << "So luong"
         << " | " << setw(10) << "Don gia"
         << " | " << setw(8) << "%VAT"
         << " | " << setw(13) << "Tri gia" << " |" << endl;
    cout << "  +" << string(12, '-') << "+" << string(25, '-') << "+"
         << string(12, '-') << "+" << string(12, '-') << "+" 
         << string(10, '-') << "+" << string(15, '-') << "+" << endl;
    
    PTRCTHD ct = hd->hd.dscthd;
    while (ct != NULL) {
        treeVT vt = TimKiemVatTu(root, ct->cthd.MAVT);
        float triGia = ct->cthd.SoLuong * ct->cthd.DonGia * (1 + ct->cthd.VAT / 100);
        
        cout << "  | " << left << setw(10) << ct->cthd.MAVT
             << " | " << setw(23) << (vt ? vt->vt.TENVT : "N/A")
             << " | " << right << setw(10) << fixed << setprecision(2) << ct->cthd.SoLuong
             << " | " << setw(10) << ct->cthd.DonGia
             << " | " << setw(8) << ct->cthd.VAT
             << " | " << setw(13) << triGia << " |" << endl;
        
        ct = ct->next;
    }
    
    cout << "  +" << string(12, '-') << "+" << string(25, '-') << "+"
         << string(12, '-') << "+" << string(12, '-') << "+" 
         << string(10, '-') << "+" << string(15, '-') << "+" << endl;
    
    cout << "  TONG TRI GIA HOA DON: " << fixed << setprecision(2) 
         << TinhTongTriGiaHD(hd->hd.dscthd) << endl;
    cout << "  ==================================================" << endl;
}

// In danh sách hóa đơn của một nhân viên
void InDanhSachHOADONNV(PTRHD head) {
    if (head == NULL) {
        cout << "  Khong co hoa don nao!" << endl;
        return;
    }
    
    PTRHD current = head;
    int stt = 1;
    
    cout << "\n  +" << string(5, '-') << "+" << string(22, '-') << "+"
         << string(14, '-') << "+" << string(8, '-') << "+" << string(15, '-') << "+" << endl;
    cout << "  | " << left << setw(3) << "STT"
         << " | " << setw(20) << "So HD"
         << " | " << setw(12) << "Date lap"
         << " | " << setw(6) << "Loai"
         << " | " << right << setw(13) << "Tri gia" << " |" << endl;
    cout << "  +" << string(5, '-') << "+" << string(22, '-') << "+"
         << string(14, '-') << "+" << string(8, '-') << "+" << string(15, '-') << "+" << endl;
    
    while (current != NULL) {
        cout << "  | " << right << setw(3) << stt++
             << " | " << left << setw(20) << current->hd.SoHD
             << " | " << setfill('0') << setw(2) << current->hd.NgayLap.ngay << "/"
             << setw(2) << current->hd.NgayLap.thang << "/"
             << setw(4) << current->hd.NgayLap.nam << setfill(' ')
             << " | " << setw(6) << (current->hd.Loai == 'N' ? "Nhap" : "Xuat")
             << " | " << right << setw(13) << fixed << setprecision(2) 
             << TinhTongTriGiaHD(current->hd.dscthd) << " |" << endl;
        
        current = current->next;
    }
    
    cout << "  +" << string(5, '-') << "+" << string(22, '-') << "+"
         << string(14, '-') << "+" << string(8, '-') << "+" << string(15, '-') << "+" << endl;
}

// ===================== HÀM THỐNG KÊ =====================

// Thống kê hóa đơn trong khoảng thời gian
void ThongKeHOADONTheoThoiGian(DS_NHANVIEN &dsNV, Date tuDate, Date denDate) {
    cout << "\n  =============== BANG LIET KE CAC HOA DON ===============" << endl;
    cout << "  Tu Date: ";
    InDate(tuDate);
    cout << "   Den Date: ";
    InDate(denDate);
    cout << endl;
    
    cout << "\n  +" << string(22, '-') << "+" << string(14, '-') << "+"
         << string(10, '-') << "+" << string(25, '-') << "+" << string(15, '-') << "+" << endl;
    cout << "  | " << left << setw(20) << "So HD"
         << " | " << setw(12) << "Date lap"
         << " | " << setw(8) << "Loai HD"
         << " | " << setw(23) << "Ho ten NV lap"
         << " | " << right << setw(13) << "Tri gia HD" << " |" << endl;
    cout << "  +" << string(22, '-') << "+" << string(14, '-') << "+"
         << string(10, '-') << "+" << string(25, '-') << "+" << string(15, '-') << "+" << endl;
    
    int count = 0;
    float tongTriGia = 0;
    
    for (int i = 0; i < dsNV.n; i++) {
        PTRHD hd = dsNV.nodes[i]->dshd;
        while (hd != NULL) {
            // Kiểm tra ngày có trong khoảng không
            if (NgayTrongKhoang(hd->hd.NgayLap, tuDate, denDate)) {
                char hoTen[100];
                sprintf(hoTen, "%s %s", dsNV.nodes[i]->HO, dsNV.nodes[i]->TEN);
                float triGia = TinhTongTriGiaHD(hd->hd.dscthd);
                
                cout << "  | " << left << setw(20) << hd->hd.SoHD
                     << " | " << setfill('0') << setw(2) << hd->hd.NgayLap.ngay << "/"
                     << setw(2) << hd->hd.NgayLap.thang << "/"
                     << setw(4) << hd->hd.NgayLap.nam << setfill(' ')
                     << " | " << setw(8) << (hd->hd.Loai == 'N' ? "Nhap" : "Xuat")
                     << " | " << setw(23) << hoTen
                     << " | " << right << setw(13) << fixed << setprecision(2) << triGia << " |" << endl;
                
                count++;
                tongTriGia += triGia;
            }
            hd = hd->next;
        }
    }
    
    cout << "  +" << string(22, '-') << "+" << string(14, '-') << "+"
         << string(10, '-') << "+" << string(25, '-') << "+" << string(15, '-') << "+" << endl;
    cout << "  Tong so hoa don: " << count << endl;
    cout << "  Tong tri gia: " << fixed << setprecision(2) << tongTriGia << endl;
    cout << "  ========================================================" << endl;
}

// Cấu trúc tạm để lưu doanh thu vật tư
struct DoanhThuVatTu {
    char MAVT[MAX_MAVT];
    float doanhThu;
};

// Thống kê 10 vật tư có doanh thu cao nhất
void Top10VatTuDoanhThu(DS_NHANVIEN &dsNV, treeVT root, Date tuDate, Date denDate) {
    // Đếm số vật tư
    int soVT = DemSoLuongVatTu(root);
    if (soVT == 0) {
        cout << "  Khong co vat tu nao!" << endl;
        return;
    }
    
    // Lấy danh sách vật tư
    treeVT* arrVT = new treeVT[soVT];
    int index = 0;
    DuyetInOrder(root, arrVT, index);
    
    // Tạo mảng doanh thu
    DoanhThuVatTu* arrDT = new DoanhThuVatTu[soVT];
    for (int i = 0; i < soVT; i++) {
        strcpy(arrDT[i].MAVT, arrVT[i]->vt.MAVT);
        arrDT[i].doanhThu = 0;
    }
    
    // Tính doanh thu từ các hóa đơn xuất trong khoảng thời gian
    for (int i = 0; i < dsNV.n; i++) {
        PTRHD hd = dsNV.nodes[i]->dshd;
        while (hd != NULL) {
            if (hd->hd.Loai == 'X' && NgayTrongKhoang(hd->hd.NgayLap, tuDate, denDate)) {
                PTRCTHD ct = hd->hd.dscthd;
                while (ct != NULL) {
                    // Tìm vật tư trong mảng và cộng doanh thu
                    for (int j = 0; j < soVT; j++) {
                        if (strcmp(arrDT[j].MAVT, ct->cthd.MAVT) == 0) {
                            arrDT[j].doanhThu += ct->cthd.SoLuong * ct->cthd.DonGia * (1 + ct->cthd.VAT / 100);
                            break;
                        }
                    }
                    ct = ct->next;
                }
            }
            hd = hd->next;
        }
    }
    
    // Sắp xếp giảm dần theo doanh thu (Bubble Sort)
    for (int i = 0; i < soVT - 1; i++) {
        for (int j = 0; j < soVT - i - 1; j++) {
            if (arrDT[j].doanhThu < arrDT[j + 1].doanhThu) {
                DoanhThuVatTu temp = arrDT[j];
                arrDT[j] = arrDT[j + 1];
                arrDT[j + 1] = temp;
            }
        }
    }
    
    // In 10 vật tư có doanh thu cao nhất
    cout << "\n  ========= TOP 10 VAT TU DOANH THU CAO NHAT =========" << endl;
    cout << "  Tu Date: ";
    InDate(tuDate);
    cout << "   Den Date: ";
    InDate(denDate);
    cout << endl;
    
    cout << "\n  +" << string(5, '-') << "+" << string(12, '-') << "+"
         << string(30, '-') << "+" << string(18, '-') << "+" << endl;
    cout << "  | " << left << setw(3) << "STT"
         << " | " << setw(10) << "Ma VT"
         << " | " << setw(28) << "Ten vat tu"
         << " | " << right << setw(16) << "Doanh thu" << " |" << endl;
    cout << "  +" << string(5, '-') << "+" << string(12, '-') << "+"
         << string(30, '-') << "+" << string(18, '-') << "+" << endl;
    
    int top = (soVT < 10) ? soVT : 10;
    for (int i = 0; i < top; i++) {
        treeVT vt = TimKiemVatTu(root, arrDT[i].MAVT);
        cout << "  | " << right << setw(3) << (i + 1)
             << " | " << left << setw(10) << arrDT[i].MAVT
             << " | " << setw(28) << (vt ? vt->vt.TENVT : "N/A")
             << " | " << right << setw(16) << fixed << setprecision(2) << arrDT[i].doanhThu << " |" << endl;
    }
    
    cout << "  +" << string(5, '-') << "+" << string(12, '-') << "+"
         << string(30, '-') << "+" << string(18, '-') << "+" << endl;
    
    delete[] arrVT;
    delete[] arrDT;
}

// Thống kê doanh thu theo tháng trong năm
void ThongKeDoanhThuTheoThang(DS_NHANVIEN &dsNV, int nam) {
    float doanhThu[13] = {0};        // Mảng lưu doanh thu 12 tháng (index 1-12)
    
    // Duyệt tất cả hóa đơn xuất trong năm
    for (int i = 0; i < dsNV.n; i++) {
        PTRHD hd = dsNV.nodes[i]->dshd;
        while (hd != NULL) {
            if (hd->hd.Loai == 'X' && hd->hd.NgayLap.nam == nam) {
                int thang = hd->hd.NgayLap.thang;
                doanhThu[thang] += TinhTongTriGiaHD(hd->hd.dscthd);
            }
            hd = hd->next;
        }
    }
    
    // In bảng thống kê
    cout << "\n  ======== BANG THONG KE DOANH THU NAM " << nam << " ========" << endl;
    cout << "\n  +" << string(10, '-') << "+" << string(20, '-') << "+" << endl;
    cout << "  | " << left << setw(8) << "Thang"
         << " | " << right << setw(18) << "Doanh thu" << " |" << endl;
    cout << "  +" << string(10, '-') << "+" << string(20, '-') << "+" << endl;
    
    float tongNam = 0;
    for (int thang = 1; thang <= 12; thang++) {
        cout << "  | " << right << setw(8) << thang
             << " | " << setw(18) << fixed << setprecision(2) << doanhThu[thang] << " |" << endl;
        tongNam += doanhThu[thang];
    }
    
    cout << "  +" << string(10, '-') << "+" << string(20, '-') << "+" << endl;
    cout << "  | " << left << setw(8) << "TONG"
         << " | " << right << setw(18) << fixed << setprecision(2) << tongNam << " |" << endl;
    cout << "  +" << string(10, '-') << "+" << string(20, '-') << "+" << endl;
}

// ===================== MENU =====================

// Cấu trúc tạm để lưu thông tin hóa đơn cho hiển thị
struct HOADONDisplay {
    PTRHD hd;
    NHANVIEN* nv;
};

// Hàm lấy tất cả hóa đơn từ danh sách nhân viên
int LayTatCaHOADON(DS_NHANVIEN &dsNV, HOADONDisplay* arrHD) {
    int count = 0;
    for (int i = 0; i < dsNV.n; i++) {
        PTRHD hd = dsNV.nodes[i]->dshd;
        while (hd != NULL) {
            arrHD[count].hd = hd;
            arrHD[count].nv = dsNV.nodes[i];
            count++;
            hd = hd->next;
        }
    }
    return count;
}

// Vẽ các đường kẻ dọc CỐ ĐỊNH cho bảng hóa đơn
void VeDuongDocHoaDon() {
    // Vị trí: STT(6) | So HD(14) | Date(12) | Loai(6) | Nhan vien(22) | Tri gia(12) = 72
    int viTriCot[] = {7, 22, 35, 42, 65};
    for (int c = 0; c < 5; c++) {
        for (int y = BANG_DS_Y + 1; y < BANG_DS_Y + BANG_DS_H ; y++) {
            gotoxy(BANG_DS_X + viTriCot[c], y);
            cout << "|";
        }
    }
}

// Hiển thị header bảng hóa đơn
void HienHeaderBangHOADON() {
    // Vẽ đường kẻ dọc CỐ ĐỊNH trước
    VeDuongDocHoaDon();
    
    // Hiển thị tiêu đề các cột
    SetColor(MAU_XANH_NHAT_SANG);
    gotoxy(BANG_DS_X + 2, BANG_DS_Y + 2);
    cout << left << setw(5) << "STT";
    gotoxy(BANG_DS_X + 8, BANG_DS_Y + 2);
    cout << left << setw(13) << "So HD";
    gotoxy(BANG_DS_X + 23, BANG_DS_Y + 2);
    cout << left << setw(11) << "Date lap";
    gotoxy(BANG_DS_X + 36, BANG_DS_Y + 2);
    cout << left << setw(5) << "Loai";
    gotoxy(BANG_DS_X + 43, BANG_DS_Y + 2);
    cout << left << setw(21) << "Nhan vien";
    gotoxy(BANG_DS_X + 66, BANG_DS_Y + 2);
    cout << right << setw(8) << "Tri gia";
    SetColor(MAU_TRANG);
    
    gotoxy(BANG_DS_X + 1, BANG_DS_Y + 3);
    for (int i = 0; i < BANG_DS_W - 2; i++) cout << "-";
}

// Hiển thị 1 dòng hóa đơn
void HienDongHOADON(HOADONDisplay &hdDisp, int stt, int y, bool highlight) {
    // Xóa dòng cũ
    gotoxy(BANG_DS_X + 2, y);
    for (int i = 0; i < BANG_DS_W - 4; i++) cout << " ";
    
    if (highlight) {
        SetBGColor(MAU_XANH_DUONG);
        SetColor(MAU_TRANG_SANG);
    }
    
    char hoTen[50];
    sprintf(hoTen, "%s %s", hdDisp.nv->HO, hdDisp.nv->TEN);
    
    char DateStr[15];
    sprintf(DateStr, "%02d/%02d/%04d", hdDisp.hd->hd.NgayLap.ngay, 
            hdDisp.hd->hd.NgayLap.thang, hdDisp.hd->hd.NgayLap.nam);
    
    // Hiển thị từng cột tại vị trí chính xác
    gotoxy(BANG_DS_X + 2, y);
    cout << left << setw(5) << stt;
    gotoxy(BANG_DS_X + 8, y);
    cout << left << setw(13) << hdDisp.hd->hd.SoHD;
    gotoxy(BANG_DS_X + 23, y);
    cout << left << setw(11) << DateStr;
    gotoxy(BANG_DS_X + 36, y);
    cout << left << setw(5) << (hdDisp.hd->hd.Loai == 'N' ? "Nhap" : "Xuat");
    gotoxy(BANG_DS_X + 43, y);
    cout << left << setw(21) << hoTen;
    gotoxy(BANG_DS_X + 66, y);
    cout << right << setw(8) << fixed << setprecision(0) << TinhTongTriGiaHD(hdDisp.hd->hd.dscthd);
    
    if (highlight) {
        SetBGColor(MAU_DEN);
        SetColor(MAU_TRANG);
    }
}

// Hiển thị danh sách hóa đơn theo trang
void HienDanhSachHOADONTheoTrang(HOADONDisplay* arrHD, int soHD, PhanTrang &pt, int viTriChon) {
    for (int i = 4; i < BANG_DS_H - 1; i++) {
        gotoxy(BANG_DS_X + 1, BANG_DS_Y + i);
        for (int j = 0; j < BANG_DS_W - 2; j++) cout << " ";
    }
    
    if (soHD == 0) {
        gotoxy(BANG_DS_X + 5, BANG_DS_Y + 8);
        SetColor(MAU_XAM);
        cout << "Danh sach hoa don trong!";
        SetColor(MAU_TRANG);
        return;
    }
    
    int batDau = LayViTriBatDau(pt);
    int ketThuc = LayViTriKetThuc(pt);
    
    int y = BANG_DS_Y + 4;
    for (int i = batDau; i <= ketThuc && i < soHD; i++) {
        bool highlight = (i == viTriChon);
        HienDongHOADON(arrHD[i], i + 1, y, highlight);
        y++;
    }
    
    // Vẽ lại đường kẻ dọc CỐ ĐỊNH sau khi cập nhật dữ liệu
    VeDuongDocHoaDon();
    
    // Hiển thị thông tin trang (nằm ngoài bảng, phía trên phím nóng)
    HienThiThongTinTrang(pt, BANG_DS_X + BANG_DS_W - 20, 30);
}

// ===================== GIAO DIỆN LẬP HÓA ĐƠN MỚI =====================

// Hiển thị bảng chọn nhân viên để lập hóa đơn
NHANVIEN* ChonNhanVienLapHD(DS_NHANVIEN &dsNV) {
    clrscr();
    VeKhungCoTieuDe(2, 2, 77, 28, "CHON NHAN VIEN LAP HOA DON");
    
    // Header với vị trí cột rõ ràng
    int baseX = 4;
    gotoxy(baseX, 4);
    SetColor(MAU_XANH_NHAT_SANG);
    cout << left << setw(5) << "STT";
    gotoxy(baseX + 6, 4); cout << "|";
    gotoxy(baseX + 8, 4); cout << setw(10) << "Ma NV";
    gotoxy(baseX + 19, 4); cout << "|";
    gotoxy(baseX + 21, 4); cout << setw(20) << "Ho";
    gotoxy(baseX + 42, 4); cout << "|";
    gotoxy(baseX + 44, 4); cout << setw(12) << "Ten";
    gotoxy(baseX + 57, 4); cout << "|";
    gotoxy(baseX + 59, 4); cout << "Phai";
    SetColor(MAU_TRANG);
    
    gotoxy(3, 5);
    for (int i = 0; i < 73; i++) cout << "-";
    
    // Vẽ đường kẻ dọc cố định
    for (int i = 6; i <= 24; i++) {
        gotoxy(baseX + 6, i); cout << "|";   // Sau STT
        gotoxy(baseX + 19, i); cout << "|";  // Sau Ma NV
        gotoxy(baseX + 42, i); cout << "|";  // Sau Ho
        gotoxy(baseX + 57, i); cout << "|";  // Sau Ten
    }
    
    PhanTrang pt;
    KhoiTaoPhanTrang(pt, dsNV.n, 18);
    
    int viTriChon = 0;
    bool thoat = false;
    
    while (!thoat) {
        // Xóa vùng hiển thị (bao gồm cả đường kẻ dọc)
        for (int i = 6; i < 25; i++) {
            gotoxy(baseX, i);
            for (int j = 0; j < 68; j++) cout << " ";
        }
        
        // Vẽ lại đường kẻ dọc
        for (int i = 6; i < 25; i++) {
            gotoxy(baseX + 6, i); cout << "|";
            gotoxy(baseX + 19, i); cout << "|";
            gotoxy(baseX + 42, i); cout << "|";
            gotoxy(baseX + 57, i); cout << "|";
        }
        
        int batDau = LayViTriBatDau(pt);
        int ketThuc = LayViTriKetThuc(pt);
        
        int y = 6;
        for (int i = batDau; i <= ketThuc && i < dsNV.n; i++) {
            if (i == viTriChon) {
                SetBGColor(MAU_XANH_DUONG);
                SetColor(MAU_TRANG_SANG);
            }
            
            // STT - cột 1
            gotoxy(baseX, y);
            cout << left << setw(5) << (i + 1);
            
            // Ma NV - cột 2
            gotoxy(baseX + 8, y);
            cout << left << setw(10) << dsNV.nodes[i]->MANV;
            
            // Ho - cột 3
            gotoxy(baseX + 21, y);
            cout << left << setw(20) << dsNV.nodes[i]->HO;
            
            // Ten - cột 4
            gotoxy(baseX + 44, y);
            cout << left << setw(12) << dsNV.nodes[i]->TEN;
            
            // Phai - cột 5
            gotoxy(baseX + 59, y);
            cout << dsNV.nodes[i]->PHAI;
            
            if (i == viTriChon) {
                SetBGColor(MAU_DEN);
                SetColor(MAU_TRANG);
            }
            y++;
        }
        
        // Thông tin trang
        gotoxy(4, 26);
        SetColor(MAU_VANG);
        cout << "Trang " << pt.trangHienTai << "/" << pt.tongTrang;
        SetColor(MAU_TRANG);
        
        gotoxy(20, 26);
        SetColor(MAU_XANH_LA);
        cout << "UP/DOWN: Di chuyen | ENTER: Chon | ESC: Thoat | F5/F6: Trang";
        SetColor(MAU_TRANG);
        
        int key = _getch();
        if (key == 0 || key == 224) {
            key = _getch();
            switch (key) {
                case PHIM_LEN:
                    if (viTriChon > 0) {
                        viTriChon--;
                        if (viTriChon < batDau) TrangTruoc(pt);
                    }
                    break;
                case PHIM_XUONG:
                    if (viTriChon < dsNV.n - 1) {
                        viTriChon++;
                        if (viTriChon > ketThuc) TrangSau(pt);
                    }
                    break;
                case PHIM_F5:
                    if (TrangTruoc(pt)) viTriChon = LayViTriBatDau(pt);
                    break;
                case PHIM_F6:
                    if (TrangSau(pt)) viTriChon = LayViTriBatDau(pt);
                    break;
            }
        }
        else if (key == PHIM_ENTER) {
            return dsNV.nodes[viTriChon];
        }
        else if (key == PHIM_ESC) {
            return NULL;
        }
    }
    return NULL;
}

// Vẽ layout màn hình lập hóa đơn (4 bảng)
void VeLayoutLapHoaDon(const char* tieuDe) {
    clrscr();
    
    // Tiêu đề chính
    gotoxy(45, 1);
    SetColor(MAU_XANH_LA_SANG);
    cout << "~~~ " << tieuDe << " ~~~";
    SetColor(MAU_TRANG);
    
    // Bảng thông tin hóa đơn (bên trái, phía trên) - mở rộng xuống
    VeKhung(2, 2, 50, 14);
    
    // Bảng nhập dữ liệu (bên phải, phía trên) - mở rộng xuống
    VeKhungCoTieuDe(52, 2, 118, 14, "THONG TIN HOA DON");
    
    // Bảng GUIDES (bên phải, giữa)
    VeKhungCoTieuDe(52, 16, 118, 24, "~~~GUIDES~~~");
    
    // Hiển thị nội dung GUIDES ngay từ đầu
    gotoxy(54, 18);
    SetColor(MAU_XANH_LA);
    cout << "-> MA HOA DON: Duoc chuong trinh lay ngau nhien.";
    gotoxy(54, 19);
    cout << "-> LOAI      :   N = NHAP, X = XUAT.";
    SetColor(MAU_TRANG);
    
    // Bảng NOTIFICATION (bên phải, dưới)
    VeKhungCoTieuDe(52, 26, 118, 30, "NOTIFICATIONS");
}

// Vẽ layout màn hình chi tiết hóa đơn
void VeLayoutChiTietHD(PTRHD hd, NHANVIEN* nv) {
    clrscr();
    
    // Bảng thông tin hóa đơn (bên trái, phía trên) - mở rộng
    VeKhung(2, 2, 58, 9);
    
    int x = 4, y = 3;
    gotoxy(x, y);
    cout << "SO HOA DON: " << hd->hd.SoHD;
    gotoxy(x, y + 1);
    cout << "MA NHAN VIEN: " << nv->MANV;
    gotoxy(x, y + 2);
    cout << "TEN NHAN VIEN: " << nv->HO << " " << nv->TEN;
    gotoxy(x, y + 3);
    cout << "NGAY: " << hd->hd.NgayLap.ngay 
         << "     THANG: " << hd->hd.NgayLap.thang 
         << "       NAM: " << hd->hd.NgayLap.nam;
    gotoxy(x, y + 4);
    cout << "LOAI: " << (hd->hd.Loai == 'N' ? "NHAP" : "XUAT");
    
    // Bảng chi tiết hóa đơn (bên trái, phía dưới) - mở rộng để chứa DON GIA
    VeKhung(2, 10, 64, 28);
    
    // Header chi tiết với cột rõ ràng
    int baseX = 4;
    gotoxy(baseX, 11);
    SetColor(MAU_XANH_NHAT_SANG);
    cout << left << setw(12) << " MA VT";
    gotoxy(baseX + 13, 11); cout << "|"; 
    gotoxy(baseX + 15, 11); cout << setw(20) << "   TEN VT";
    gotoxy(baseX + 36, 11); cout << "|"; 
    gotoxy(baseX + 38, 11); cout << setw(5) << " SL";
    gotoxy(baseX + 44, 11); cout << "|";
    gotoxy(baseX + 46, 11); cout << setw(4) << "VAT";
    gotoxy(baseX + 51, 11); cout << "|";
    gotoxy(baseX + 53, 11); cout << "DON GIA";
    SetColor(MAU_TRANG);
    
    // Đường kẻ ngang
    gotoxy(3, 12);
    for (int i = 0; i < 60; i++) cout << "-";
    
    // Vẽ đường kẻ dọc cố định cho các cột
    for (int i = 13; i <= 27; i++) {
        gotoxy(baseX + 13, i); cout << "|";  // Sau cột MA VT
        gotoxy(baseX + 36, i); cout << "|";  // Sau cột TEN VT  
        gotoxy(baseX + 44, i); cout << "|";  // Sau cột SL
        gotoxy(baseX + 51, i); cout << "|";  // Sau cột VAT
    }
    
    // Dòng tổng tiền
    gotoxy(4, 30);
    SetColor(MAU_VANG);
    cout << "TONG:";
    SetColor(MAU_TRANG);
    
    // Bảng nhập chi tiết (bên phải, phía trên) - dịch sang phải
    VeKhungCoTieuDe(67, 2, 118, 12, "~~~ CAP NHAT CHI TIET HOA DON ~~~");
    
    // Bảng NOTIFICATION (bên phải, giữa) - dịch sang phải
    VeKhungCoTieuDe(67, 14, 118, 20, "NOTIFICATIONS");
    
    // Bảng GUIDES (bên phải, dưới) - dịch sang phải
    VeKhungCoTieuDe(67, 22, 118, 30, "~~~GUIDES~~~");
    
    // Hiển thị hướng dẫn
    gotoxy(69, 24);
    SetColor(MAU_XANH_LA);
    cout << "-> MA VAT TU : Toi da 10 so.(VD: VT0003, VT0012,.)";
    gotoxy(69, 25);
    cout << "-> THUE      : Toi da 2 so. (VD: 0, 5, 10, 15,..)";
    gotoxy(69, 26);
    cout << "-> SO LUONG  : Toi da 9 so. (VD: 1, 25, 100,..)";
    gotoxy(69, 27);
    cout << "-> DON GIA   : Toi da 9 so. (VD: 1000, 25000,..)";
    SetColor(MAU_TRANG);
    
    // Thanh phím nóng - Màu sắc đẹp hơn
    gotoxy(2, 35);
    cout << "Trang 1/1  ";
    
    // F2 - THEM CT (Xanh lá)
    SetBGColor(MAU_XANH_LA);
    SetColor(MAU_TRANG_SANG);
    cout << " F2: ";
    SetBGColor(MAU_DEN);
    SetColor(MAU_XANH_LA_SANG);
    cout << "THEM CT ";
    SetColor(MAU_TRANG);
    
    // F3 - CHINH SUA (Xanh dương)
    SetBGColor(MAU_XANH_DUONG);
    SetColor(MAU_TRANG_SANG);
    cout << " F3: ";
    SetBGColor(MAU_DEN);
    SetColor(MAU_XANH_DUONG_SANG);
    cout << "CHINH SUA CT ";
    SetColor(MAU_TRANG);
    
    // F4 - XOA (Đỏ)
    SetBGColor(MAU_DO);
    SetColor(MAU_TRANG_SANG);
    cout << " F4: ";
    SetBGColor(MAU_DEN);
    SetColor(MAU_DO_SANG);
    cout << "XOA CT ";
    SetColor(MAU_TRANG);
    
    // F5 - TIM KIEM (Tím)
    SetBGColor(MAU_TIM);
    SetColor(MAU_TRANG_SANG);
    cout << " F5: ";
    SetBGColor(MAU_DEN);
    SetColor(MAU_TIM_SANG);
    cout << "TIM KIEM MA VT ";
    SetColor(MAU_TRANG);
    
    // F7 - THANH TOAN (Vàng)
    SetBGColor(MAU_VANG);
    SetColor(MAU_DEN);
    cout << " F7: ";
    SetBGColor(MAU_DEN);
    SetColor(MAU_VANG_SANG);
    cout << "THANH TOAN ";
    SetColor(MAU_TRANG);
    
    // ESC - THOAT (Đỏ đậm)
    SetBGColor(MAU_DO);
    SetColor(MAU_TRANG_SANG);
    cout << " ESC: ";
    SetBGColor(MAU_DEN);
    SetColor(MAU_TRANG);
    cout << "THOAT ";
    
    // F10 - LUU (Xanh nước biển)
    SetBGColor(MAU_XANH_NHAT);
    SetColor(MAU_DEN);
    cout << " F10: ";
    SetBGColor(MAU_DEN);
    SetColor(MAU_XANH_NHAT_SANG);
    cout << "LUU";
    SetColor(MAU_TRANG);
}

// Hiển thị danh sách chi tiết hóa đơn
void HienDanhSachChiTietHD(PTRHD hd, treeVT root, int viTriChon) {
    int baseX = 4;
    
    // Xóa vùng hiển thị chi tiết (bao gồm cả đường kẻ dọc)
    for (int i = 13; i < 25; i++) {
        gotoxy(baseX, i);
        for (int j = 0; j < 52; j++) cout << " ";
    }
    
    // Vẽ lại đường kẻ dọc
    for (int i = 13; i < 25; i++) {
        gotoxy(baseX + 13, i); cout << "|";
        gotoxy(baseX + 36, i); cout << "|";
        gotoxy(baseX + 44, i); cout << "|";
        gotoxy(baseX + 51, i); cout << "|";
    }
    
    PTRCTHD current = hd->hd.dscthd;
    int stt = 0;
    int y = 13;
    
    while (current != NULL && y < 25) {
        if (stt == viTriChon) {
            SetBGColor(MAU_XANH_DUONG);
            SetColor(MAU_TRANG_SANG);
        }
        
        // Lấy tên vật tư
        treeVT vt = TimKiemVatTu(root, current->cthd.MAVT);
        char tenVT[21] = "";
        if (vt != NULL) {
            strncpy(tenVT, vt->vt.TENVT, 19);
            tenVT[19] = '\0';
        }
        
        // MA VT - cột 1 (độ rộng 12)
        gotoxy(baseX, y);
        cout << left << setw(12) << current->cthd.MAVT;
        
        // TEN VT - cột 2 (độ rộng 20)
        gotoxy(baseX + 15, y);
        cout << left << setw(20) << tenVT;
        
        // SL - cột 3 (độ rộng 5)
        gotoxy(baseX + 38, y);
        cout << right << setw(5) << (int)current->cthd.SoLuong;
        
        // VAT - cột 4 (độ rộng 4)
        gotoxy(baseX + 46, y);
        cout << right << setw(4) << (int)current->cthd.VAT;
        
        // DON GIA - cột 5
        gotoxy(baseX + 53, y);
        cout << fixed << setprecision(0) << current->cthd.DonGia;
        
        if (stt == viTriChon) {
            SetBGColor(MAU_DEN);
            SetColor(MAU_TRANG);
        }
        
        stt++;
        y++;
        current = current->next;
    }
}

// Cập nhật tổng tiền
void CapNhatTongTien(PTRHD hd) {
    float tongTien = TinhTongTriGiaHD(hd->hd.dscthd);
    gotoxy(12, 30);
    SetColor(MAU_VANG);
    cout << fixed << setprecision(0) << tongTien << "          ";
    SetColor(MAU_TRANG);
}

// Hiển thị thông báo trong bảng NOTIFICATION
void HienThongBaoHD(const char* msg, int mau) {
    // Xóa sạch tất cả các dòng trong notification (3 dòng, 49 ký tự)
    for (int row = 16; row <= 18; row++) {
        gotoxy(69, row);
        for (int i = 0; i < 49; i++) cout << " ";
    }
    
    // Hiển thị thông báo mới
    gotoxy(69, 16);
    SetColor(mau);
    cout << msg;
    SetColor(MAU_TRANG);
}

// Form tìm kiếm vật tư theo tên
void FormTimKiemVatTu(treeVT root, char* maVTKetQua) {
    bool tiepTucTimKiem = true;
    
    while (tiepTucTimKiem) {
        clrscr();
        VeKhungCoTieuDe(2, 2, 63, 28, "~~~DANH SACH VAT TU SAU KHI TIM KIEM~~~");
        
        // Header với vị trí cột rõ ràng
        int baseX = 4;
        gotoxy(baseX, 4);
        SetColor(MAU_XANH_NHAT_SANG);
        cout << left << setw(10) << "MA VT";
        gotoxy(baseX + 11, 3); cout << "|";
        gotoxy(baseX + 11, 4); cout << "|";
        gotoxy(baseX + 13, 4); cout << setw(15) << "TEN VT";
        gotoxy(baseX + 29, 3); cout << "|";
        gotoxy(baseX + 29, 4); cout << "|";
        gotoxy(baseX + 31, 4); cout << setw(8) << "DVT";
        gotoxy(baseX + 40, 3); cout << "|";
        gotoxy(baseX + 40, 4); cout << "|";
        gotoxy(baseX + 42, 4); cout << setw(6) << "SL";
        gotoxy(baseX + 49, 3); cout << "|";
        gotoxy(baseX + 49, 4); cout << "|";
        gotoxy(baseX + 51, 4); cout << "TRONG HD";
        SetColor(MAU_TRANG);
        
        gotoxy(3, 5);
        for (int i = 0; i < 59; i++) cout << "-";
        
        // Vẽ đường kẻ dọc cố định
        for (int i = 6; i <= 27; i++) {
            gotoxy(baseX + 11, i); cout << "|";  // Sau MA VT
            gotoxy(baseX + 29, i); cout << "|";  // Sau TEN VT
            gotoxy(baseX + 40, i); cout << "|";  // Sau DVT
            gotoxy(baseX + 49, i); cout << "|";  // Sau SL
        }
        
        // Bảng nhập tìm kiếm - dịch sang phải thêm
        VeKhungCoTieuDe(68, 2, 118, 10, "~~~ TIM KIEM VAT TU ~~~");
        
        // Bảng NOTIFICATION - dịch sang phải thêm
        VeKhungCoTieuDe(68, 12, 118, 18, "NOTIFICATIONS");
        
        // Bảng GUIDES - dịch sang phải thêm
        VeKhungCoTieuDe(68, 20, 118, 28, "~~~GUIDES~~~");
        gotoxy(70, 22);
        SetColor(MAU_XANH_LA);
        cout << "TEN VAT TU: Toi da 20 ky tu. Nhap toan bo ten vat tu";
        gotoxy(70, 23);
        cout << "hoac mot phan ten cua vat tu de lay ma vat tu.";
        SetColor(MAU_TRANG);
        
        // Hướng dẫn
        gotoxy(2, 30);
        cout << "ESC-Thoat, F10 - Tim Kiem khác";
        
        char tenTimKiem[51];
        gotoxy(70, 5);
        SetColor(MAU_XANH_NHAT);
        cout << "Ten Vat Tu";
        SetColor(MAU_TRANG);
        
        gotoxy(86, 5);
        cout << ":";
        
        // Nhập tên tìm kiếm
        NhapChuoiUTF8(88, 5, tenTimKiem, 20, "");
        
        if (strlen(tenTimKiem) == 0) {
            maVTKetQua[0] = '\0';
            return;
        }
        
        // Tìm kiếm
        treeVT* ketQua = new treeVT[100];
        int soKetQua = 0;
        
        TimVatTuTheoTen(root, tenTimKiem, ketQua, soKetQua);
        
        if (soKetQua == 0) {
            gotoxy(70, 14);
            SetColor(MAU_DO);
            cout << "Khong tim thay vat tu nao!";
            SetColor(MAU_TRANG);
            gotoxy(70, 15);
            SetColor(MAU_VANG);
            cout << "Nhan F10 de tim lai, ESC de thoat";
            SetColor(MAU_TRANG);
            
            // Chờ phím F10 hoặc ESC
            while (true) {
                int key = _getch();
                if (key == 0 || key == 224) {
                    key = _getch();
                    if (key == PHIM_F10) {
                        // Tiếp tục tìm kiếm
                        break;
                    }
                }
                else if (key == PHIM_ESC) {
                    maVTKetQua[0] = '\0';
                    delete[] ketQua;
                    return;
                }
            }
            delete[] ketQua;
            continue;  // Quay lại đầu vòng lặp để tìm kiếm mới
        }
        
        // Hiển thị kết quả
        gotoxy(70, 14);
        SetColor(MAU_XANH_LA);
        cout << "SUCCESSFULLY !!!";
        SetColor(MAU_TRANG);
        
        int y = 6;
        for (int i = 0; i < soKetQua && i < 20; i++) {
            // MA VT
            gotoxy(baseX, y);
            cout << left << setw(10) << ketQua[i]->vt.MAVT;
            
            // TEN VT
            gotoxy(baseX + 13, y);
            cout << left << setw(15) << ketQua[i]->vt.TENVT;
            
            // DVT
            gotoxy(baseX + 31, y);
            cout << left << setw(8) << ketQua[i]->vt.DVT;
            
            // SL
            gotoxy(baseX + 42, y);
            cout << right << setw(6) << (int)ketQua[i]->vt.SoLuongTon;
            
            // TRONG HD
            gotoxy(baseX + 51, y);
            cout << "CO";
            
            y++;
        }
        
        // Cho chọn vật tư
        int viTriChon = 0;
        bool chon = false;
        
        while (!chon) {
            // Highlight dòng đang chọn
            for (int i = 0; i < soKetQua && i < 20; i++) {
                if (i == viTriChon) {
                    SetBGColor(MAU_XANH_DUONG);
                    SetColor(MAU_TRANG_SANG);
                }
                
                // MA VT
                gotoxy(baseX, 6 + i);
                cout << left << setw(10) << ketQua[i]->vt.MAVT;
                
                // TEN VT
                gotoxy(baseX + 13, 6 + i);
                cout << left << setw(15) << ketQua[i]->vt.TENVT;
                
                // DVT
                gotoxy(baseX + 31, 6 + i);
                cout << left << setw(8) << ketQua[i]->vt.DVT;
                
                // SL
                gotoxy(baseX + 42, 6 + i);
                cout << right << setw(6) << (int)ketQua[i]->vt.SoLuongTon;
                
                // TRONG HD
                gotoxy(baseX + 51, 6 + i);
                cout << "CO";
                
                if (i == viTriChon) {
                    SetBGColor(MAU_DEN);
                    SetColor(MAU_TRANG);
                }
            }
            
            int key = _getch();
            if (key == 0 || key == 224) {
                key = _getch();
                if (key == PHIM_LEN && viTriChon > 0) viTriChon--;
                if (key == PHIM_XUONG && viTriChon < soKetQua - 1) viTriChon++;
                if (key == PHIM_F10) {
                    // Tìm kiếm lại
                    chon = true;
                    tiepTucTimKiem = true;
                }
            }
            else if (key == PHIM_ENTER) {
                strcpy(maVTKetQua, ketQua[viTriChon]->vt.MAVT);
                chon = true;
                tiepTucTimKiem = false;  // Kết thúc tìm kiếm
            }
            else if (key == PHIM_ESC) {
                maVTKetQua[0] = '\0';
                chon = true;
                tiepTucTimKiem = false;  // Kết thúc tìm kiếm
            }
        }
        
        delete[] ketQua;
    }
}

// Form lập hóa đơn mới - PHIÊN BẢN MỚI
bool FormLapHOADONMoi(treeVT &root, DS_NHANVIEN &dsNV, char loai) {
    if (dsNV.n == 0) {
        HienThiLoi("Chua co nhan vien nao!");
        return false;
    }
    
    // Bước 1: Chọn nhân viên
    NHANVIEN* nvChon = ChonNhanVienLapHD(dsNV);
    if (nvChon == NULL) return false;
    
    // Bước 2: Nhập thông tin hóa đơn
    VeLayoutLapHoaDon("LAP HOA DON");
    
    // Hiển thị thông tin nhân viên đã chọn bên trái
    int x = 4, y = 4;
    gotoxy(x, y);
    cout << "SO HOA DON:";
    gotoxy(x, y + 2);
    cout << "MA NHAN VIEN: " << nvChon->MANV;
    gotoxy(x, y + 4);
    cout << "TEN NHAN VIEN: " << nvChon->HO << " " << nvChon->TEN;
    gotoxy(x, y + 6);
    cout << "NGAY:          THANG:              NAM:";
    gotoxy(x, y + 8);
    cout << "LOAI:";
    
    // Bảng nhập bên phải
    char soHD[MAX_SOHD];
    SinhSoHDTiepTheo(dsNV, soHD);
    
    x = 54; y = 4;
    gotoxy(x, y);
    cout << "Ma Hoa Don";
    gotoxy(x + 20, y);
    cout << ":";
    gotoxy(x + 22, y);
    SetBGColor(MAU_DO);
    cout << soHD;
    SetBGColor(MAU_DEN);
    
    // Cập nhật số hóa đơn bên trái
    gotoxy(16, 4);
    cout << soHD;
    
    // Nhập ngày tháng năm với validation
    Date DateLap;
    gotoxy(x, y + 2);
    cout << "Ngay";
    gotoxy(x + 20, y + 2);
    cout << ":";
    
    gotoxy(x, y + 4);
    cout << "Thang";
    gotoxy(x + 20, y + 4);
    cout << ":";
    
    gotoxy(x, y + 6);
    cout << "Nam";
    gotoxy(x + 20, y + 6);
    cout << ":";
    
    // Gọi hàm nhập có validate, truyền tọa độ ô nhập và notification
    if (!NhapNgayThangNam(x + 22, y + 2, x + 22, y + 4, x + 22, y + 6,
                          DateLap.ngay, DateLap.thang, DateLap.nam, 54, 28)) {
        return false; // User nhấn ESC
    }
    
    // Hiển thị ngày đã nhập ở bảng bên trái
    gotoxy(12, 10);
    if (DateLap.ngay < 10) cout << "0";
    cout << DateLap.ngay;
    
    gotoxy(26, 10);
    if (DateLap.thang < 10) cout << "0";
    cout << DateLap.thang;
    
    gotoxy(46, 10);
    cout << DateLap.nam;
    
    // Nhập loại hóa đơn
    char loaiStr[3];
    gotoxy(x, y + 8);
    cout << "Loai";
    gotoxy(x + 20, y + 8);
    cout << ":";
    
    // Notification
    gotoxy(54, 28);
    SetColor(MAU_VANG);
    cout << "NHAP N HOAC X,Backspace DE XOA !!!";
    SetColor(MAU_TRANG);
    
    NhapChuoiTrongBang(x + 22, y + 8, loaiStr, 1, "");
    
    char loaiHD = (loaiStr[0] == 'X' || loaiStr[0] == 'x') ? 'X' : 'N';
    
    // Hiển thị loại bên trái
    gotoxy(10, 12);
    cout << (loaiHD == 'N' ? "NHAP" : "XUAT");
    
    // Hiển thị loại bên phải
    gotoxy(x + 22, y + 8);
    SetColor(MAU_XANH_LA);
    cout << loaiHD << ": " << (loaiHD == 'N' ? "NHAP" : "XUAT");
    SetColor(MAU_TRANG);
    
    // Tạo hóa đơn
    PTRHD hdMoi = TaoHoaDon(soHD, DateLap, loaiHD);
    
    // Bước 3: Màn hình chi tiết hóa đơn
    VeLayoutChiTietHD(hdMoi, nvChon);
    
    int viTriChon = 0;
    bool thoat = false;
    
    while (!thoat) {
        HienDanhSachChiTietHD(hdMoi, root, viTriChon);
        CapNhatTongTien(hdMoi);
        
        int key = _getch();
        
        if (key == 0 || key == 224) {
            key = _getch();
            
            switch (key) {
                case PHIM_LEN:
                    if (viTriChon > 0) viTriChon--;
                    break;
                    
                case PHIM_XUONG: {
                    int soCT = DemChiTietHD(hdMoi->hd.dscthd);
                    if (viTriChon < soCT - 1) viTriChon++;
                    break;
                }
                
                case PHIM_F2: { // Thêm chi tiết với validation đầy đủ
                    char maVT[MAX_MAVT];
                    char slStr[10], vatStr[3], dgStr[10];
                    treeVT vt = NULL;
                    float vat = 0, soLuong = 0, donGia = 0;
                    bool laSo;
                    
                    // Xóa vùng nhập và thông báo
                    for (int i = 4; i < 10; i++) {
                        gotoxy(69, i);
                        for (int j = 0; j < 46; j++) cout << " ";
                    }
                    for (int i = 16; i < 19; i++) {
                        gotoxy(69, i);
                        for (int j = 0; j < 46; j++) cout << " ";
                    }
                    
                    // ===== NHẬP MÃ VẬT TƯ với validate =====
                    bool maVTHopLe = false;
                    while (!maVTHopLe) {
                        // Xóa ô nhập mã vật tư
                        gotoxy(89, 4);
                        for (int j = 0; j < 26; j++) cout << " ";
                        
                        // Xóa thông báo
                        for (int i = 16; i < 19; i++) {
                            gotoxy(69, i);
                            for (int j = 0; j < 46; j++) cout << " ";
                        }
                        
                        gotoxy(69, 4);
                        cout << "Ma Vat Tu";
                        gotoxy(87, 4);
                        cout << ":";
                        NhapChuoiTrongBang(89, 4, maVT, MAX_MAVT - 1, "");
                        
                        if (strlen(maVT) == 0) {
                            HienThongBaoHD("LOI: MA VAT TU KHONG DUOC DE TRONG!", MAU_DO);
                            Sleep(1500);
                            continue;
                        }
                        
                        if (strlen(maVT) > 10) {
                            HienThongBaoHD("LOI: MA VAT TU TOI DA 10 KI TU!", MAU_DO);
                            Sleep(1500);
                            continue;
                        }
                        
                        if (maVT[0] != 'V' || maVT[1] != 'T') {
                            HienThongBaoHD("LOI: MA VAT TU PHAI BAT DAU BANG 'VT'! (VD: VT0003)", MAU_DO);
                            Sleep(1500);
                            continue;
                        }
                        
                        vt = TimKiemVatTu(root, maVT);
                        if (vt == NULL) {
                            HienThongBaoHD("LOI: MA VAT TU KHONG TON TAI !!!", MAU_DO);
                            Sleep(1500);
                            continue;
                        }
                        
                        maVTHopLe = true;
                    }
                    
                    // ===== NHẬP THUẾ với validate =====
                    bool thueHopLe = false;
                    while (!thueHopLe) {
                        // Xóa ô nhập thuế
                        gotoxy(89, 5);
                        for (int j = 0; j < 26; j++) cout << " ";
                        
                        // Xóa thông báo
                        for (int i = 16; i < 19; i++) {
                            gotoxy(69, i);
                            for (int j = 0; j < 46; j++) cout << " ";
                        }
                        
                        gotoxy(69, 5);
                        cout << "Thue";
                        gotoxy(87, 5);
                        cout << ":";
                        NhapChuoiTrongBang(89, 5, vatStr, 2, "");
                        
                        if (strlen(vatStr) == 0) {
                            HienThongBaoHD("LOI: THUE KHONG DUOC DE TRONG!", MAU_DO);
                            Sleep(1500);
                            continue;
                        }
                        
                        laSo = true;
                        for (int i = 0; i < (int)strlen(vatStr); i++) {
                            if (!isdigit(vatStr[i])) {
                                laSo = false;
                                break;
                            }
                        }
                        if (!laSo) {
                            HienThongBaoHD("LOI: THUE PHAI LA SO NGUYEN", MAU_DO);
                            Sleep(1500);
                            continue;
                        }
                        
                        vat = atof(vatStr);
                        
                        if (vat < 0 || vat > 100) {
                            HienThongBaoHD("LOI: THUE PHAI TU 0 DEN 100!", MAU_DO);
                            Sleep(1500);
                            continue;
                        }
                        
                        thueHopLe = true;
                    }
                    
                    // ===== NHẬP SỐ LƯỢNG với validate =====
                    bool soLuongHopLe = false;
                    while (!soLuongHopLe) {
                        // Xóa ô nhập số lượng
                        gotoxy(89, 6);
                        for (int j = 0; j < 26; j++) cout << " ";
                        
                        // Xóa thông báo
                        for (int i = 16; i < 19; i++) {
                            gotoxy(69, i);
                            for (int j = 0; j < 46; j++) cout << " ";
                        }
                        
                        gotoxy(69, 6);
                        cout << "So Luong";
                        gotoxy(87, 6);
                        cout << ":";
                        NhapChuoiTrongBang(89, 6, slStr, 9, "");
                        
                        if (strlen(slStr) == 0) {
                            HienThongBaoHD("LOI: SO LUONG KHONG DUOC DE TRONG!", MAU_DO);
                            Sleep(1500);
                            continue;
                        }
                        
                        laSo = true;
                        for (int i = 0; i < (int)strlen(slStr); i++) {
                            if (!isdigit(slStr[i])) {
                                laSo = false;
                                break;
                            }
                        }
                        if (!laSo) {
                            HienThongBaoHD("LOI: SO LUONG PHAI LA SO NGUYEN", MAU_DO);
                            Sleep(1500);
                            continue;
                        }
                        
                        soLuong = atof(slStr);
                        
                        if (soLuong <= 0) {
                            HienThongBaoHD("LOI: SO LUONG PHAI LON HON 0!", MAU_DO);
                            Sleep(1500);
                            continue;
                        }
                        
                        if (strlen(slStr) > 9) {
                            HienThongBaoHD("LOI: SO LUONG TOI DA 9 CHU SO!", MAU_DO);
                            Sleep(1500);
                            continue;
                        }
                        
                        if (loaiHD == 'X' && soLuong > vt->vt.SoLuongTon) {
                            char msg[100];
                            sprintf(msg, "LOI: VUOT QUA SO LUONG TON! CHI CON %d", (int)vt->vt.SoLuongTon);
                            HienThongBaoHD(msg, MAU_DO);
                            Sleep(1500);
                            continue;
                        }
                        
                        soLuongHopLe = true;
                    }
                    
                    // ===== NHẬP ĐƠN GIÁ với validate =====
                    bool donGiaHopLe = false;
                    while (!donGiaHopLe) {
                        // Xóa ô nhập đơn giá
                        gotoxy(89, 7);
                        for (int j = 0; j < 26; j++) cout << " ";
                        
                        // Xóa thông báo
                        for (int i = 16; i < 19; i++) {
                            gotoxy(69, i);
                            for (int j = 0; j < 46; j++) cout << " ";
                        }
                        
                        gotoxy(69, 7);
                        cout << "Don Gia";
                        gotoxy(87, 7);
                        cout << ":";
                        NhapChuoiTrongBang(89, 7, dgStr, 9, "");
                        
                        if (strlen(dgStr) == 0) {
                            HienThongBaoHD("LOI: DON GIA KHONG DUOC DE TRONG!", MAU_DO);
                            Sleep(1500);
                            continue;
                        }
                        
                        laSo = true;
                        for (int i = 0; i < (int)strlen(dgStr); i++) {
                            if (!isdigit(dgStr[i])) {
                                laSo = false;
                                break;
                            }
                        }
                        if (!laSo) {
                            HienThongBaoHD("LOI: DON GIA PHAI LA SO NGUYEN", MAU_DO);
                            Sleep(1500);
                            continue;
                        }
                        
                        donGia = atof(dgStr);
                        
                        if (donGia <= 0) {
                            HienThongBaoHD("LOI: DON GIA PHAI LON HON 0!", MAU_DO);
                            Sleep(1500);
                            continue;
                        }
                        
                        if (strlen(dgStr) > 9) {
                            HienThongBaoHD("LOI: DON GIA TOI DA 9 CHU SO!", MAU_DO);
                            Sleep(1500);
                            continue;
                        }
                        
                        donGiaHopLe = true;
                    }
                    
                    // ===== TẤT CẢ VALIDATE ĐÃ PASS - THÊM CHI TIẾT =====
                    ThemChiTietHD(hdMoi->hd.dscthd, maVT, soLuong, donGia, vat);
                    
                    if (loaiHD == 'N') {
                        CapNhatSoLuongTon(root, maVT, soLuong, 'N');
                    } else {
                        CapNhatSoLuongTon(root, maVT, soLuong, 'X');
                    }
                    
                    HienThongBaoHD("DA THEM CHI TIET THANH CONG!", MAU_XANH_LA);
                    Sleep(1000);
                    
                    VeLayoutChiTietHD(hdMoi, nvChon);
                    break;
                }
                
                case PHIM_F3: { // Sửa chi tiết với validation đầy đủ
                    int soCT = DemChiTietHD(hdMoi->hd.dscthd);
                    if (soCT == 0) {
                        HienThongBaoHD("KHONG CO CHI TIET NAO DE CHINH SUA!", MAU_DO);
                        Sleep(1500);
                        break;
                    }
                    
                    // Lấy chi tiết hiện tại đang chọn
                    PTRCTHD ctHienTai = hdMoi->hd.dscthd;
                    for (int i = 0; i < viTriChon && ctHienTai != NULL; i++) {
                        ctHienTai = ctHienTai->next;
                    }
                    
                    if (ctHienTai == NULL) break;
                    
                    // Lưu giá trị cũ để hoàn lại số lượng tồn nếu cần
                    float soLuongCu = ctHienTai->cthd.SoLuong;
                    char maVTCu[MAX_MAVT];
                    strcpy(maVTCu, ctHienTai->cthd.MAVT);
                    
                    char maVT[MAX_MAVT];
                    char slStr[10], vatStr[3], dgStr[10];
                    bool nhapLaiChiTiet = true;
                    bool daCapNhat = false;
                    
                    while (nhapLaiChiTiet) {
                        // Xóa vùng nhập
                        for (int i = 4; i < 10; i++) {
                            gotoxy(69, i);
                            for (int j = 0; j < 46; j++) cout << " ";
                        }
                        
                        // Xóa thông báo cũ
                        for (int i = 16; i < 19; i++) {
                            gotoxy(69, i);
                            for (int j = 0; j < 46; j++) cout << " ";
                        }
                        
                        // Hiển thị thông tin cũ
                        gotoxy(69, 3);
                        SetColor(MAU_VANG_SANG);
                        cout << "[CHINH SUA CHI TIET]";
                        SetColor(MAU_TRANG);
                        
                        // ===== NHẬP MÃ VẬT TƯ với validate =====
                        gotoxy(69, 4);
                        cout << "Ma Vat Tu";
                        gotoxy(87, 4);
                        cout << ":";
                        gotoxy(100, 4);
                        SetColor(MAU_XAM);
                        cout << "(Cu: " << maVTCu << ")";
                        SetColor(MAU_TRANG);
                        
                        NhapChuoiTrongBang(89, 4, maVT, MAX_MAVT - 1, "");
                        
                        // Nếu không nhập gì thì giữ nguyên giá trị cũ
                        if (strlen(maVT) == 0) {
                            strcpy(maVT, maVTCu);
                        }
                        
                        // Validate mã vật tư
                        if (strlen(maVT) > 10) {
                            HienThongBaoHD("LOI: MA VAT TU TOI DA 10 KI TU!", MAU_DO);
                            Sleep(1500);
                            continue;
                        }
                        
                        if (maVT[0] != 'V' || maVT[1] != 'T') {
                            HienThongBaoHD("LOI: MA VT PHAI BAT DAU BANG 'VT' (VD: VT0003)", MAU_DO);
                            Sleep(1500);
                            continue;
                        }
                        
                        treeVT vt = TimKiemVatTu(root, maVT);
                        if (vt == NULL) {
                            HienThongBaoHD("LOI: MA VAT TU KHONG TON TAI !!!", MAU_DO);
                            Sleep(1500);
                            continue;
                        }
                        
                        // ===== NHẬP THUẾ với validate =====
                        gotoxy(69, 5);
                        cout << "Thue";
                        gotoxy(87, 5);
                        cout << ":";
                        gotoxy(100, 5);
                        SetColor(MAU_XAM);
                        cout << "(Cu: " << (int)ctHienTai->cthd.VAT << ")";
                        SetColor(MAU_TRANG);
                        
                        NhapChuoiTrongBang(89, 5, vatStr, 2, "");
                        
                        if (strlen(vatStr) == 0) {
                            sprintf(vatStr, "%d", (int)ctHienTai->cthd.VAT);
                        }
                        
                        bool laSo = true;
                        for (int i = 0; i < (int)strlen(vatStr); i++) {
                            if (!isdigit(vatStr[i])) {
                                laSo = false;
                                break;
                            }
                        }
                        if (!laSo) {
                            HienThongBaoHD("LOI: THUE PHAI LA SO NGUYEN", MAU_DO);
                            Sleep(1500);
                            continue;
                        }
                        
                        float vat = atof(vatStr);
                        if (vat < 0 || vat > 100) {
                            HienThongBaoHD("LOI: THUE PHAI TU 0 DEN 100!", MAU_DO);
                            Sleep(1500);
                            continue;
                        }
                        
                        // ===== NHẬP SỐ LƯỢNG với validate =====
                        gotoxy(69, 6);
                        cout << "So Luong";
                        gotoxy(87, 6);
                        cout << ":";
                        gotoxy(100, 6);
                        SetColor(MAU_XAM);
                        cout << "(Cu: " << (int)ctHienTai->cthd.SoLuong << ")";
                        SetColor(MAU_TRANG);
                        
                        NhapChuoiTrongBang(89, 6, slStr, 9, "");
                        
                        if (strlen(slStr) == 0) {
                            sprintf(slStr, "%d", (int)ctHienTai->cthd.SoLuong);
                        }
                        
                        laSo = true;
                        for (int i = 0; i < (int)strlen(slStr); i++) {
                            if (!isdigit(slStr[i])) {
                                laSo = false;
                                break;
                            }
                        }
                        if (!laSo) {
                            HienThongBaoHD("LOI: SO LUONG PHAI LA SO NGUYEN", MAU_DO);
                            Sleep(1500);
                            continue;
                        }
                        
                        float soLuong = atof(slStr);
                        if (soLuong <= 0) {
                            HienThongBaoHD("LOI: SO LUONG PHAI LON HON 0!", MAU_DO);
                            Sleep(1500);
                            continue;
                        }
                        
                        if (strlen(slStr) > 9) {
                            HienThongBaoHD("LOI: SO LUONG TOI DA 9 CHU SO!", MAU_DO);
                            Sleep(1500);
                            continue;
                        }
                        
                        // Validate số lượng tồn (nếu là hóa đơn xuất)
                        if (loaiHD == 'X') {
                            float slTonThucTe = vt->vt.SoLuongTon;
                            
                            // Nếu vẫn là cùng mã vật tư, cộng lại số lượng cũ đã xuất
                            if (strcmp(maVT, maVTCu) == 0) {
                                slTonThucTe += soLuongCu;
                            }
                            
                            if (soLuong > slTonThucTe) {
                                char msg[100];
                                sprintf(msg, "LOI: VUOT QUA SO LUONG TON! CHI CON %d", (int)slTonThucTe);
                                HienThongBaoHD(msg, MAU_DO);
                                Sleep(1500);
                                continue;
                            }
                        }
                        
                        // ===== NHẬP ĐƠN GIÁ với validate =====
                        gotoxy(69, 7);
                        cout << "Don Gia";
                        gotoxy(87, 7);
                        cout << ":";
                        gotoxy(100, 7);
                        SetColor(MAU_XAM);
                        cout << "(Cu: " << (int)ctHienTai->cthd.DonGia << ")";
                        SetColor(MAU_TRANG);
                        
                        NhapChuoiTrongBang(89, 7, dgStr, 9, "");
                        
                        if (strlen(dgStr) == 0) {
                            sprintf(dgStr, "%d", (int)ctHienTai->cthd.DonGia);
                        }
                        
                        laSo = true;
                        for (int i = 0; i < (int)strlen(dgStr); i++) {
                            if (!isdigit(dgStr[i])) {
                                laSo = false;
                                break;
                            }
                        }
                        if (!laSo) {
                            HienThongBaoHD("LOI: DON GIA PHAI LA SO NGUYEN", MAU_DO);
                            Sleep(1500);
                            continue;
                        }
                        
                        float donGia = atof(dgStr);
                        if (donGia <= 0) {
                            HienThongBaoHD("LOI: DON GIA PHAI LON HON 0!", MAU_DO);
                            Sleep(1500);
                            continue;
                        }
                        
                        if (strlen(dgStr) > 9) {
                            HienThongBaoHD("LOI: DON GIA TOI DA 9 CHU SO!", MAU_DO);
                            Sleep(1500);
                            continue;
                        }
                        
                        // ===== TẤT CẢ VALIDATE ĐÃ PASS - CẬP NHẬT CHI TIẾT =====
                        
                        // Hoàn lại số lượng tồn cũ
                        if (loaiHD == 'N') {
                            CapNhatSoLuongTon(root, maVTCu, soLuongCu, 'X');
                        } else {
                            CapNhatSoLuongTon(root, maVTCu, soLuongCu, 'N');
                        }
                        
                        // Cập nhật chi tiết mới
                        strcpy(ctHienTai->cthd.MAVT, maVT);
                        ctHienTai->cthd.SoLuong = soLuong;
                        ctHienTai->cthd.DonGia = donGia;
                        ctHienTai->cthd.VAT = vat;
                        
                        // Cập nhật số lượng tồn mới
                        if (loaiHD == 'N') {
                            CapNhatSoLuongTon(root, maVT, soLuong, 'N');
                        } else {
                            CapNhatSoLuongTon(root, maVT, soLuong, 'X');
                        }
                        
                        HienThongBaoHD("DA CAP NHAT CHI TIET THANH CONG!", MAU_XANH_LA);
                        Sleep(1000);
                        nhapLaiChiTiet = false;
                        daCapNhat = true;
                    }
                    
                    if (daCapNhat) {
                        VeLayoutChiTietHD(hdMoi, nvChon);
                    }
                    break;
                }
                
                case PHIM_F4: { // Xóa chi tiết
                    int soCT = DemChiTietHD(hdMoi->hd.dscthd);
                    if (soCT > 0) {
                        PTRCTHD ct = hdMoi->hd.dscthd;
                        for (int i = 0; i < viTriChon && ct != NULL; i++) {
                            ct = ct->next;
                        }
                        if (ct != NULL) {
                            // Hoàn lại số lượng tồn
                            if (loaiHD == 'N') {
                                CapNhatSoLuongTon(root, ct->cthd.MAVT, ct->cthd.SoLuong, 'X');
                            } else {
                                CapNhatSoLuongTon(root, ct->cthd.MAVT, ct->cthd.SoLuong, 'N');
                            }
                            XoaChiTietHD(hdMoi->hd.dscthd, ct->cthd.MAVT);
                            if (viTriChon > 0) viTriChon--;
                            HienThongBaoHD("Da xoa chi tiet!", MAU_XANH_LA);
                        }
                    }
                    VeLayoutChiTietHD(hdMoi, nvChon);
                    break;
                }
                
                case PHIM_F5: { // Tìm kiếm mã vật tư
                    char maVTTimKiem[MAX_MAVT];
                    FormTimKiemVatTu(root, maVTTimKiem);
                    
                    if (strlen(maVTTimKiem) > 0) {
                        // Hiển thị mã vật tư tìm được
                        VeLayoutChiTietHD(hdMoi, nvChon);
                        gotoxy(69, 4);
                        cout << "Ma Vat Tu";
                        gotoxy(87, 4);
                        cout << ":";
                        gotoxy(89, 4);
                        SetBGColor(MAU_XAM);
                        cout << maVTTimKiem;
                        SetBGColor(MAU_DEN);
                    } else {
                        VeLayoutChiTietHD(hdMoi, nvChon);
                    }
                    break;
                }
                
                case PHIM_F7: { // Thanh toán
                    CapNhatTongTien(hdMoi);
                    HienThongBaoHD("Da tinh tong tien!", MAU_XANH_LA);
                    break;
                }
                
                case PHIM_F10: { // Lưu
                    ThemHoaDon(nvChon->dshd, hdMoi);
                    HienThongBaoHD("Da luu hoa don thanh cong!", MAU_XANH_LA);
                    Sleep(1500);
                    return true;
                }
            }
        }
        else if (key == PHIM_ESC) {
            // Hỏi xác nhận thoát
            gotoxy(69, 16);
            cout << "Thoat ma khong luu? (Y/N): ";
            char c = _getch();
            if (c == 'Y' || c == 'y') {
                // Hủy hóa đơn, hoàn lại số lượng tồn
                PTRCTHD ct = hdMoi->hd.dscthd;
                while (ct != NULL) {
                    if (loaiHD == 'N') {
                        CapNhatSoLuongTon(root, ct->cthd.MAVT, ct->cthd.SoLuong, 'X');
                    } else {
                        CapNhatSoLuongTon(root, ct->cthd.MAVT, ct->cthd.SoLuong, 'N');
                    }
                    ct = ct->next;
                }
                HuyDanhSachCTHD(hdMoi->hd.dscthd);
                delete hdMoi;
                return false;
            }
            VeLayoutChiTietHD(hdMoi, nvChon);
        }
    }
    
    return true;
}

// ===================== MENU QUẢN LÝ HÓA ĐƠN VỚI LAYOUT 3 BẢNG =====================

// Hiển thị danh sách hóa đơn (in danh sách)
void HienDanhSachHDFullScreen(DS_NHANVIEN &dsNV) {
    HOADONDisplay* arrHD = new HOADONDisplay[1000];
    int soHD = LayTatCaHOADON(dsNV, arrHD);
    
    clrscr();
    VeKhungCoTieuDe(2, 2, 118, 35, "DANH SACH HOA DON (SAP XEP THEO SO HD)");
    
    // Header
    gotoxy(4, 4);
    SetColor(MAU_XANH_NHAT_SANG);
    cout << left << setw(6) << "STT" 
         << setw(12) << "So HD" 
         << setw(12) << "Date Lap" 
         << setw(8) << "Loai" 
         << setw(12) << "Ma NV"
         << right << setw(15) << "Tri Gia";
    SetColor(MAU_TRANG);
    
    gotoxy(3, 5);
    for (int i = 0; i < 68; i++) cout << "-";
    
    PhanTrang pt;
    KhoiTaoPhanTrang(pt, soHD, 25);
    
    bool thoat = false;
    while (!thoat) {
        // Xóa vùng hiển thị
        for (int i = 6; i < 32; i++) {
            gotoxy(4, i);
            for (int j = 0; j < 70; j++) cout << " ";
        }
        
        // Hiển thị theo trang
        int batDau = LayViTriBatDau(pt);
        int ketThuc = LayViTriKetThuc(pt);
        
        int y = 6;
        for (int i = batDau; i <= ketThuc && i < soHD; i++) {
            gotoxy(4, y);
            
            char DateStr[15];
            sprintf(DateStr, "%02d/%02d/%04d", 
                    arrHD[i].hd->hd.NgayLap.ngay, 
                    arrHD[i].hd->hd.NgayLap.thang, 
                    arrHD[i].hd->hd.NgayLap.nam);
            
            cout << left << setw(6) << (i + 1)
                 << setw(12) << arrHD[i].hd->hd.SoHD
                 << setw(12) << DateStr
                 << setw(8) << (arrHD[i].hd->hd.Loai == 'N' ? "Nhap" : "Xuat")
                 << setw(12) << arrHD[i].nv->MANV
                 << right << setw(15) << fixed << setprecision(2) 
                 << TinhTongTriGiaHD(arrHD[i].hd->hd.dscthd);
            y++;
        }
        
        // Thông tin trang (nằm ngoài bảng)
        gotoxy(4, 30);
        cout << "Trang " << pt.trangHienTai << "/" << pt.tongTrang 
             << " | Tong: " << soHD << " hoa don";
        
        gotoxy(4, 32);
        SetColor(MAU_XANH_LA);
        cout << "F5: Trang truoc | F6: Trang sau | ESC: Thoat";
        SetColor(MAU_TRANG);
        
        // Xử lý phím
        int key = _getch();
        if (key == 0 || key == 224) {
            key = _getch();
            switch (key) {
                case PHIM_F5:
                    TrangTruoc(pt);
                    break;
                case PHIM_F6:
                    TrangSau(pt);
                    break;
            }
        }
        else if (key == PHIM_ESC) {
            thoat = true;
        }
    }
    
    delete[] arrHD;
}

// Menu quản lý hóa đơn - phiên bản mới với layout 3 bảng
void MenuQuanLyHoaDon(treeVT &root, DS_NHANVIEN &dsNV) {
    // Hiển thị menu con trước
    clrscr();
    VeKhungCoTieuDe(30, 8, 90, 26, "QUAN LY HOA DON");
    
    const char* menuCon[] = {
        "1. Lap / Xem hoa don                    ",
        "2. TK hoa don theo thoi gian            ",
        "3. Top 10 vat tu doanh thu cao nhat     ",
        "4. TK doanh thu theo thang trong nam    ",
        "5. Quay lai                              "
    };
    
    int luaChon = XuLyMenu(35, 11, menuCon, 5);
    
    if (luaChon == 1) {
        // Thống kê hóa đơn theo thời gian
        Date tuDate, denDate;
        
        clrscr();
        VeKhungCoTieuDe(30, 8, 90, 18, "NHAP KHOANG THOI GIAN");
        
        int x = 35;
        int y = 11;
        
        gotoxy(x, y);
        cout << "Tu ngay  (dd/mm/yyyy):";
        gotoxy(x, y + 2);
        cout << "Den ngay (dd/mm/yyyy):";
        
        // Nhập từ ngày
        if (!NhapNgayThangNam(x + 24, y, x + 27, y, x + 30, y,
                              tuDate.ngay, tuDate.thang, tuDate.nam, x, y + 5)) {
            return; // ESC
        }
        
        // Nhập đến ngày
        if (!NhapNgayThangNam(x + 24, y + 2, x + 27, y + 2, x + 30, y + 2,
                              denDate.ngay, denDate.thang, denDate.nam, x, y + 5)) {
            return; // ESC
        }
        
        // Hiển thị kết quả
        HienThiThongKeHDTheoThoiGian(dsNV, tuDate, denDate);
        return;
    }
    else if (luaChon == 2) {
        // Top 10 vật tư doanh thu cao nhất
        Date tuDate, denDate;
        
        clrscr();
        VeKhungCoTieuDe(30, 8, 90, 18, "NHAP KHOANG THOI GIAN");
        
        int x = 35;
        int y = 11;
        
        gotoxy(x, y);
        cout << "Tu ngay  (dd/mm/yyyy):";
        gotoxy(x, y + 2);
        cout << "Den ngay (dd/mm/yyyy):";
        
        // Nhập từ ngày
        if (!NhapNgayThangNam(x + 24, y, x + 27, y, x + 30, y,
                              tuDate.ngay, tuDate.thang, tuDate.nam, x, y + 5)) {
            return; // ESC
        }
        
        // Nhập đến ngày
        if (!NhapNgayThangNam(x + 24, y + 2, x + 27, y + 2, x + 30, y + 2,
                              denDate.ngay, denDate.thang, denDate.nam, x, y + 5)) {
            return; // ESC
        }
        
        // Hiển thị kết quả
        HienThiTop10VatTuDoanhThu(dsNV, root, tuDate, denDate);
        return;
    }
    else if (luaChon == 3) {
        // Thống kê doanh thu theo tháng trong năm
        int nam;
        
        clrscr();
        VeKhungCoTieuDe(35, 10, 85, 16, "NHAP NAM");
        
        int x = 40;
        int y = 12;
        
        gotoxy(x, y);
        cout << "Nam (yyyy):";
        
        char namStr[10];
        gotoxy(x + 12, y);
        HienConTro();
        SetBGColor(MAU_XAM);
        SetColor(MAU_VANG_SANG);
        
        int len = 0;
        namStr[0] = '\0';
        
        while (true) {
            int ch = _getch();
            if (ch == 13 && len > 0) break; // Enter
            else if (ch == 27) { // ESC
                AnConTro();
                SetBGColor(MAU_DEN);
                SetColor(MAU_TRANG);
                return;
            }
            else if (ch == 8) { // Backspace
                if (len > 0) {
                    len--;
                    namStr[len] = '\0';
                    gotoxy(x + 12 + len, y);
                    cout << " ";
                    gotoxy(x + 12 + len, y);
                }
            }
            else if (ch >= '0' && ch <= '9' && len < 4) {
                namStr[len++] = (char)ch;
                namStr[len] = '\0';
                cout << (char)ch;
            }
        }
        
        AnConTro();
        SetBGColor(MAU_DEN);
        SetColor(MAU_TRANG);
        
        nam = atoi(namStr);
        
        if (nam < 1900 || nam > 2100) {
            gotoxy(x, y + 2);
            SetColor(MAU_DO);
            cout << "LOI: NAM KHONG HOP LE!";
            SetColor(MAU_TRANG);
            Sleep(1500);
            return;
        }
        
        // Hiển thị kết quả
        HienThiThongKeDoanhThuTheoThang(dsNV, nam);
        return;
    }
    else if (luaChon == 4 || luaChon == -1) {
        // Quay lại
        return;
    }
    
    // luaChon == 0: Lập/Xem hóa đơn
    const char* huongDan[] = {
        "UP/DOWN: Di chuyen",
        "F1: Lap hoa don",
        "F2: In hoa don theo so HD",
        "F5: Trang truoc",
        "F6: Trang sau",
        "ESC: Thoat"
    };
    int soDongHD = 6;
    
    // Mảng lưu hóa đơn hiển thị (tối đa 1000 hóa đơn)
    HOADONDisplay* arrHD = new HOADONDisplay[1000];
    int soHD = 0;
    
    // Cập nhật mảng hóa đơn ban đầu
    soHD = LayTatCaHOADON(dsNV, arrHD);
    
    PhanTrang pt;
    KhoiTaoPhanTrang(pt, soHD, SO_DONG_MOT_TRANG);
    
    int viTriChon = 0;
    bool canVeLai = true;
    bool thoat = false;
    
    while (!thoat) {
        if (canVeLai) {
            // Cập nhật mảng hóa đơn
            soHD = LayTatCaHOADON(dsNV, arrHD);
            KhoiTaoPhanTrang(pt, soHD, SO_DONG_MOT_TRANG);
            if (viTriChon >= soHD) viTriChon = soHD > 0 ? soHD - 1 : 0;
            
            VeLayoutChinh("QUAN LY HOA DON");
            VeBangDanhSach("DANH SACH HOA DON");
            HienHeaderBangHOADON();
            HienDanhSachHOADONTheoTrang(arrHD, soHD, pt, viTriChon);
            VeBangHuongDan(huongDan, soDongHD);
            VeBangThongBao();
           
            
            canVeLai = false;
        }
        
        int key = _getch();
        
        if (key == 0 || key == 224) {
            key = _getch();
            
            switch (key) {
                case PHIM_LEN:
                    if (viTriChon > 0) {
                        viTriChon--;
                        int batDau = LayViTriBatDau(pt);
                        if (viTriChon < batDau) {
                            TrangTruoc(pt);
                            canVeLai = true;
                        } else {
                            HienDanhSachHOADONTheoTrang(arrHD, soHD, pt, viTriChon);
                        }
                    }
                    break;
                    
                case PHIM_XUONG:
                    if (viTriChon < soHD - 1) {
                        viTriChon++;
                        int ketThuc = LayViTriKetThuc(pt);
                        if (viTriChon > ketThuc) {
                            TrangSau(pt);
                            canVeLai = true;
                        } else {
                            HienDanhSachHOADONTheoTrang(arrHD, soHD, pt, viTriChon);
                        }
                    }
                    break;
                    
                case PHIM_F1: // Lập hóa đơn
                    {
                        // Gọi trực tiếp form lập hóa đơn (loại sẽ được chọn trong form)
                        FormLapHOADONMoi(root, dsNV, 'N'); // Tham số 'N' không được dùng trong hàm
                        canVeLai = true;
                    }
                    break;
                    
                case PHIM_F2: // In hóa đơn
                    {
                        XoaVungNhapLieu();
                        VeBangNhapLieu("IN HOA DON");
                        
                        int x = BANG_NHAP_X + 2;
                        int y = BANG_NHAP_Y + 2;
                        
                        gotoxy(x, y);
                        cout << "Nhap so hoa don:";
                        
                        char soHD[MAX_SOHD];
                        gotoxy(x + 18, y);
                        HienConTro();
                        SetBGColor(MAU_XAM);
                        SetColor(MAU_VANG_SANG);
                        
                        int len = 0;
                        soHD[0] = '\0';
                        
                        while (true) {
                            int ch = _getch();
                            if (ch == 13) break; // Enter
                            else if (ch == 27) { // ESC
                                AnConTro();
                                SetBGColor(MAU_DEN);
                                SetColor(MAU_TRANG);
                                canVeLai = true;
                                goto skip_print;
                            }
                            else if (ch == 8) { // Backspace
                                if (len > 0) {
                                    len--;
                                    soHD[len] = '\0';
                                    gotoxy(x + 18 + len, y);
                                    cout << " ";
                                    gotoxy(x + 18 + len, y);
                                }
                            }
                            else if (ch >= 32 && ch <= 126 && len < MAX_SOHD - 1) {
                                soHD[len++] = (char)ch;
                                soHD[len] = '\0';
                                cout << (char)ch;
                            }
                        }
                        
                        AnConTro();
                        SetBGColor(MAU_DEN);
                        SetColor(MAU_TRANG);
                        
                        ChuanHoaChuoi(soHD);
                        
                        if (strlen(soHD) == 0) {
                            gotoxy(x, y + 2);
                            SetColor(MAU_DO);
                            cout << "LOI: SO HOA DON KHONG DUOC DE TRONG!";
                            SetColor(MAU_TRANG);
                            Sleep(1500);
                            canVeLai = true;
                            break;
                        }
                        
                        // Tìm hóa đơn
                        PTRHD hdTim = NULL;
                        NHANVIEN* nvTim = NULL;
                        
                        for (int i = 0; i < dsNV.n && hdTim == NULL; i++) {
                            PTRHD hd = dsNV.nodes[i]->dshd;
                            while (hd != NULL) {
                                if (strcmp(hd->hd.SoHD, soHD) == 0) {
                                    hdTim = hd;
                                    nvTim = dsNV.nodes[i];
                                    break;
                                }
                                hd = hd->next;
                            }
                        }
                        
                        if (hdTim == NULL) {
                            gotoxy(x, y + 2);
                            SetColor(MAU_DO);
                            cout << "LOI: KHONG TIM THAY HOA DON!";
                            SetColor(MAU_TRANG);
                            Sleep(1500);
                            canVeLai = true;
                            break;
                        }
                        
                        // In hóa đơn
                        InChiTietHoaDon(hdTim, nvTim, root);
                        canVeLai = true;
                    }
                    skip_print:
                    break;
                    
                case PHIM_F5:
                    if (TrangTruoc(pt)) {
                        viTriChon = LayViTriBatDau(pt);
                        canVeLai = true;
                    }
                    break;
                    
                case PHIM_F6:
                    if (TrangSau(pt)) {
                        viTriChon = LayViTriBatDau(pt);
                        canVeLai = true;
                    }
                    break;
            }
        }
        else if (key == PHIM_ESC) {
            thoat = true;
        }
    }
    
    delete[] arrHD;
}

// Hiển thị thống kê hóa đơn theo thời gian với layout đẹp
void HienThiThongKeHDTheoThoiGian(DS_NHANVIEN &dsNV, Date tuDate, Date denDate) {
    // Thu thập dữ liệu
    HOADONDisplay* arrHD = new HOADONDisplay[1000];
    int soHD = 0;
    float tongTriGia = 0;
    
    for (int i = 0; i < dsNV.n; i++) {
        PTRHD hd = dsNV.nodes[i]->dshd;
        while (hd != NULL) {
            if (NgayTrongKhoang(hd->hd.NgayLap, tuDate, denDate)) {
                arrHD[soHD].hd = hd;
                arrHD[soHD].nv = dsNV.nodes[i];
                tongTriGia += TinhTongTriGiaHD(hd->hd.dscthd);
                soHD++;
            }
            hd = hd->next;
        }
    }
    
    clrscr();
    VeKhung(2, 2, 118, 34);
    
    // Tiêu đề
    gotoxy(25, 3);
    SetColor(MAU_XANH_NHAT_SANG);
    cout << "BANG LIET KE CAC HOA DON TRONG KHOANG THOI GIAN";
    SetColor(MAU_TRANG);
    
    // Hiển thị khoảng thời gian
    gotoxy(35, 5);
    cout << "Tu ngay : ";
    SetColor(MAU_VANG_SANG);
    if (tuDate.ngay < 10) cout << "0";
    cout << tuDate.ngay << "/";
    if (tuDate.thang < 10) cout << "0";
    cout << tuDate.thang << "/" << tuDate.nam;
    SetColor(MAU_TRANG);
    
    gotoxy(60, 5);
    cout << "Den ngay : ";
    SetColor(MAU_VANG_SANG);
    if (denDate.ngay < 10) cout << "0";
    cout << denDate.ngay << "/";
    if (denDate.thang < 10) cout << "0";
    cout << denDate.thang << "/" << denDate.nam;
    SetColor(MAU_TRANG);
    
    // Bảng dữ liệu
    VeKhung(4, 7, 114, 30);
    
    // Header
    int baseX = 6;
    gotoxy(baseX, 8);
    SetColor(MAU_XANH_NHAT_SANG);
    cout << left << setw(12) << "So HD";
    gotoxy(baseX + 13, 8); cout << "|";
    gotoxy(baseX + 15, 8); cout << setw(14) << "Ngay lap";
    gotoxy(baseX + 30, 8); cout << "|";
    gotoxy(baseX + 32, 8); cout << setw(10) << "Loai HD";
    gotoxy(baseX + 43, 8); cout << "|";
    gotoxy(baseX + 45, 8); cout << setw(30) << "Ho ten NV lap";
    gotoxy(baseX + 76, 8); cout << "|";
    gotoxy(baseX + 78, 8); cout << setw(18) << "Tri gia hoa don";
    SetColor(MAU_TRANG);
    
    gotoxy(5, 9);
    for (int i = 0; i < 108; i++) cout << "-";
    
    // Vẽ đường kẻ dọc
    for (int i = 10; i <= 28; i++) {
        gotoxy(baseX + 12, i); cout << "|";
        gotoxy(baseX + 29, i); cout << "|";
        gotoxy(baseX + 42, i); cout << "|";
        gotoxy(baseX + 75, i); cout << "|";
    }
    
    // Phân trang
    PhanTrang pt;
    KhoiTaoPhanTrang(pt, soHD, 18);
    
    bool thoat = false;
    
    while (!thoat) {
        // Xóa vùng dữ liệu
        for (int i = 10; i <= 28; i++) {
            gotoxy(baseX, i);
            for (int j = 0; j < 12; j++) cout << " ";
            gotoxy(baseX + 15, i);
            for (int j = 0; j < 14; j++) cout << " ";
            gotoxy(baseX + 32, i);
            for (int j = 0; j < 10; j++) cout << " ";
            gotoxy(baseX + 45, i);
            for (int j = 0; j < 30; j++) cout << " ";
            gotoxy(baseX + 78, i);
            for (int j = 0; j < 18; j++) cout << " ";
        }
        
        // Hiển thị dữ liệu theo trang
        int batDau = LayViTriBatDau(pt);
        int ketThuc = LayViTriKetThuc(pt);
        int y = 10;
        
        for (int i = batDau; i <= ketThuc && i < soHD; i++) {
            PTRHD hd = arrHD[i].hd;
            NHANVIEN* nv = arrHD[i].nv;
            
            char hoTen[50];
            sprintf(hoTen, "%s %s", nv->HO, nv->TEN);
            if (strlen(hoTen) > 30) hoTen[30] = '\0';
            
            float triGia = TinhTongTriGiaHD(hd->hd.dscthd);
            
            gotoxy(baseX, y);
            cout << left << setw(12) << hd->hd.SoHD;
            
            gotoxy(baseX + 15, y);
            if (hd->hd.NgayLap.ngay < 10) cout << "0";
            cout << hd->hd.NgayLap.ngay << "/";
            if (hd->hd.NgayLap.thang < 10) cout << "0";
            cout << hd->hd.NgayLap.thang << "/" << hd->hd.NgayLap.nam;
            
            gotoxy(baseX + 32, y);
            cout << setw(10) << (hd->hd.Loai == 'N' ? "Nhap" : "Xuat");
            
            gotoxy(baseX + 45, y);
            cout << setw(30) << hoTen;
            
            gotoxy(baseX + 78, y);
            cout << right << setw(18) << fixed << setprecision(0) << triGia;
            
            y++;
        }
        
        // Footer - Tổng kết
        gotoxy(5, 29);
        for (int i = 0; i < 108; i++) cout << "-";
        
        gotoxy(6, 31);
        SetColor(MAU_VANG);
        cout << "Tong so hoa don: " << soHD;
        gotoxy(50, 31);
        cout << "Tong tri gia: " << fixed << setprecision(0) << tongTriGia;
        SetColor(MAU_TRANG);
        
        // Thông tin trang
        gotoxy(6, 32);
        cout << "Trang " << pt.trangHienTai << "/" << pt.tongTrang;
        
        gotoxy(50, 32);
        SetColor(MAU_XANH_LA);
        cout << "F5: Trang truoc | F6: Trang sau | ESC: Thoat";
        SetColor(MAU_TRANG);
        
        // Xử lý phím
        int key = _getch();
        if (key == 0 || key == 224) {
            key = _getch();
            switch (key) {
                case PHIM_F5:
                    TrangTruoc(pt);
                    break;
                case PHIM_F6:
                    TrangSau(pt);
                    break;
            }
        }
        else if (key == PHIM_ESC) {
            thoat = true;
        }
    }
    
    delete[] arrHD;
}

// Hiển thị Top 10 vật tư có doanh thu cao nhất với layout đẹp
void HienThiTop10VatTuDoanhThu(DS_NHANVIEN &dsNV, treeVT root, Date tuDate, Date denDate) {
    // Đếm số vật tư
    int soVT = DemSoLuongVatTu(root);
    if (soVT == 0) {
        clrscr();
        VeKhungCoTieuDe(35, 15, 85, 20, "THONG BAO");
        gotoxy(40, 17);
        cout << "Khong co vat tu nao!";
        Sleep(1500);
        return;
    }
    
    // Lấy danh sách vật tư
    treeVT* arrVT = new treeVT[soVT];
    int index = 0;
    DuyetInOrder(root, arrVT, index);
    
    // Tạo mảng doanh thu
    DoanhThuVatTu* arrDT = new DoanhThuVatTu[soVT];
    for (int i = 0; i < soVT; i++) {
        strcpy(arrDT[i].MAVT, arrVT[i]->vt.MAVT);
        arrDT[i].doanhThu = 0;
    }
    
    // Tính doanh thu từ các hóa đơn xuất trong khoảng thời gian
    for (int i = 0; i < dsNV.n; i++) {
        PTRHD hd = dsNV.nodes[i]->dshd;
        while (hd != NULL) {
            if (hd->hd.Loai == 'X' && NgayTrongKhoang(hd->hd.NgayLap, tuDate, denDate)) {
                PTRCTHD ct = hd->hd.dscthd;
                while (ct != NULL) {
                    for (int j = 0; j < soVT; j++) {
                        if (strcmp(arrDT[j].MAVT, ct->cthd.MAVT) == 0) {
                            arrDT[j].doanhThu += ct->cthd.SoLuong * ct->cthd.DonGia * (1 + ct->cthd.VAT / 100);
                            break;
                        }
                    }
                    ct = ct->next;
                }
            }
            hd = hd->next;
        }
    }
    
    // Sắp xếp giảm dần theo doanh thu
    for (int i = 0; i < soVT - 1; i++) {
        for (int j = 0; j < soVT - i - 1; j++) {
            if (arrDT[j].doanhThu < arrDT[j + 1].doanhThu) {
                DoanhThuVatTu temp = arrDT[j];
                arrDT[j] = arrDT[j + 1];
                arrDT[j + 1] = temp;
            }
        }
    }
    
    // Đếm số vật tư có doanh thu > 0
    int soVTCoDoanhThu = 0;
    for (int i = 0; i < soVT; i++) {
        if (arrDT[i].doanhThu > 0) {
            soVTCoDoanhThu++;
        }
    }
    
    // Hiển thị
    clrscr();
    VeKhung(2, 2, 118, 34);
    
    // Tiêu đề
    gotoxy(25, 3);
    SetColor(MAU_XANH_NHAT_SANG);
    cout << "TOP 10 VAT TU CO DOANH THU CAO NHAT";
    SetColor(MAU_TRANG);
    
    // Khoảng thời gian
    gotoxy(35, 5);
    cout << "Tu ngay : ";
    SetColor(MAU_VANG_SANG);
    if (tuDate.ngay < 10) cout << "0";
    cout << tuDate.ngay << "/";
    if (tuDate.thang < 10) cout << "0";
    cout << tuDate.thang << "/" << tuDate.nam;
    SetColor(MAU_TRANG);
    
    gotoxy(60, 5);
    cout << "Den ngay : ";
    SetColor(MAU_VANG_SANG);
    if (denDate.ngay < 10) cout << "0";
    cout << denDate.ngay << "/";
    if (denDate.thang < 10) cout << "0";
    cout << denDate.thang << "/" << denDate.nam;
    SetColor(MAU_TRANG);
    
    // Kiểm tra nếu không có vật tư nào được bán
    if (soVTCoDoanhThu == 0) {
        // Bảng rỗng
        VeKhung(4, 7, 114, 22);
        
        // Header
        int baseX = 6;
        gotoxy(baseX, 8);
        SetColor(MAU_XANH_NHAT_SANG);
        cout << left << setw(5) << "STT";
        gotoxy(baseX + 6, 8); cout << "|";
        gotoxy(baseX + 8, 8); cout << setw(12) << "Ma VT";
        gotoxy(baseX + 21, 8); cout << "|";
        gotoxy(baseX + 23, 8); cout << setw(40) << "Ten vat tu";
        gotoxy(baseX + 64, 8); cout << "|";
        gotoxy(baseX + 66, 8); cout << setw(20) << "Doanh thu";
        SetColor(MAU_TRANG);
        
        gotoxy(5, 9);
        for (int i = 0; i < 108; i++) cout << "-";
        
        // Thông báo không có dữ liệu
        gotoxy(35, 14);
        SetColor(MAU_DO);
        cout << "~~~ KHONG CO DU LIEU (CUA HANG E) ~~~";
        SetColor(MAU_TRANG);
        
        // Footer
        gotoxy(5, 20);
        for (int i = 0; i < 108; i++) cout << "-";
    } else {
        // Có dữ liệu - Hiển thị bảng
        // Tính số dòng cần thiết để vẽ bảng (tối thiểu 10 dòng, tối đa theo số vật tư có doanh thu)
        int soDongBang = (soVTCoDoanhThu < 10) ? 10 : soVTCoDoanhThu;
        if (soDongBang > 10) soDongBang = 10; // Chỉ hiển thị top 10
        
        int chieuCaoBang = 13 + soDongBang; // 7 (header) + soDongBang + 3 (footer)
        VeKhung(4, 7, 114, chieuCaoBang);
        
        // Header
        int baseX = 6;
        gotoxy(baseX, 8);
        SetColor(MAU_XANH_NHAT_SANG);
        cout << left << setw(5) << "STT";
        gotoxy(baseX + 6, 8); cout << "|";
        gotoxy(baseX + 8, 8); cout << setw(12) << "Ma VT";
        gotoxy(baseX + 21, 8); cout << "|";
        gotoxy(baseX + 23, 8); cout << setw(40) << "Ten vat tu";
        gotoxy(baseX + 64, 8); cout << "|";
        gotoxy(baseX + 66, 8); cout << setw(20) << "Doanh thu";
        SetColor(MAU_TRANG);
        
        gotoxy(5, 9);
        for (int i = 0; i < 108; i++) cout << "-";
        
        // Vẽ đường kẻ dọc
        int dongCuoi = 9 + soDongBang;
        for (int i = 10; i <= dongCuoi; i++) {
            gotoxy(baseX + 5, i); cout << "|";
            gotoxy(baseX + 20, i); cout << "|";
            gotoxy(baseX + 63, i); cout << "|";
        }
        
        // Hiển thị dữ liệu - chỉ hiển thị những vật tư có doanh thu > 0
        int top = (soVTCoDoanhThu < 10) ? soVTCoDoanhThu : 10;
        int y = 10;
        
        for (int i = 0; i < top; i++) {
            treeVT vt = TimKiemVatTu(root, arrDT[i].MAVT);
            
            gotoxy(baseX, y);
            cout << right << setw(5) << (i + 1);
            
            gotoxy(baseX + 8, y);
            cout << left << setw(12) << arrDT[i].MAVT;
            
            gotoxy(baseX + 23, y);
            if (vt) {
                char tenVT[41];
                strncpy(tenVT, vt->vt.TENVT, 40);
                tenVT[40] = '\0';
                cout << setw(40) << tenVT;
            } else {
                cout << setw(40) << "N/A";
            }
            
            gotoxy(baseX + 66, y);
            cout << right << setw(20) << fixed << setprecision(0) << arrDT[i].doanhThu;
            
            y++;
        }
        
        // Footer
        gotoxy(5, dongCuoi + 1);
        for (int i = 0; i < 108; i++) cout << "-";
    }
    
    gotoxy(6, 24);
    SetColor(MAU_XANH_LA);
    cout << "Nhan ESC de thoat...";
    SetColor(MAU_TRANG);
    
    delete[] arrVT;
    delete[] arrDT;
    
    // Chờ phím
    while (true) {
        int key = _getch();
        if (key == PHIM_ESC) break;
    }
}

// Hiển thị thống kê doanh thu theo tháng với layout đẹp
void HienThiThongKeDoanhThuTheoThang(DS_NHANVIEN &dsNV, int nam) {
    float doanhThu[13] = {0};
    
    // Tính doanh thu từ hóa đơn xuất
    for (int i = 0; i < dsNV.n; i++) {
        PTRHD hd = dsNV.nodes[i]->dshd;
        while (hd != NULL) {
            if (hd->hd.Loai == 'X' && hd->hd.NgayLap.nam == nam) {
                int thang = hd->hd.NgayLap.thang;
                doanhThu[thang] += TinhTongTriGiaHD(hd->hd.dscthd);
            }
            hd = hd->next;
        }
    }
    
    // Hiển thị
    clrscr();
    VeKhung(2, 2, 118, 34);
    
    // Tiêu đề
    gotoxy(35, 3);
    SetColor(MAU_XANH_NHAT_SANG);
    cout << "BANG THONG KE DOANH THU NAM ";
    SetColor(MAU_VANG_SANG);
    cout << nam;
    SetColor(MAU_TRANG);
    
    // Bảng
    VeKhung(35, 6, 85, 23);
    
    // Header
    gotoxy(37, 7);
    SetColor(MAU_XANH_NHAT_SANG);
    cout << left << setw(15) << "THANG";
    gotoxy(53, 7); cout << "|";
    gotoxy(55, 7); cout << setw(25) << "DOANH THU";
    SetColor(MAU_TRANG);
    
    gotoxy(36, 8);
    for (int i = 0; i < 48; i++) cout << "-";
    
    // Vẽ đường kẻ dọc
    for (int i = 9; i <= 20; i++) {
        gotoxy(53, i); cout << "|";
    }
    
    // Hiển thị dữ liệu
    int y = 9;
    float tongNam = 0;
    
    for (int thang = 1; thang <= 12; thang++) {
        gotoxy(37, y);
        cout << "Thang " << setw(2) << thang;
        
        gotoxy(55, y);
        cout << right << setw(25) << fixed << setprecision(0) << doanhThu[thang];
        
        tongNam += doanhThu[thang];
        y++;
    }
    
    // Dòng phân cách
    gotoxy(36, 21);
    for (int i = 0; i < 48; i++) cout << "-";
    
    // Tổng
    gotoxy(37, 22);
    SetColor(MAU_VANG);
    cout << left << setw(15) << "TONG";
    gotoxy(55, 22);
    cout << right << setw(25) << fixed << setprecision(0) << tongNam;
    SetColor(MAU_TRANG);
    
    gotoxy(6, 26);
    SetColor(MAU_XANH_LA);
    cout << "Nhan ESC de thoat...";
    SetColor(MAU_TRANG);
    
    // Chờ phím
    while (true) {
        int key = _getch();
        if (key == PHIM_ESC) break;
    }
}

// In chi tiết hóa đơn với phân trang
void InChiTietHoaDon(PTRHD hd, NHANVIEN* nv, treeVT root) {
    clrscr();
    
    // Đếm số chi tiết
    int soCT = DemChiTietHD(hd->hd.dscthd);
    
    // Khung chính
    VeKhung(2, 2, 118, 34);
    
    // Tiêu đề
    gotoxy(40, 3);
    SetColor(MAU_XANH_NHAT_SANG);
    cout << "~~~ CHI TIET HOA DON ~~~";
    SetColor(MAU_TRANG);
    
    // Thông tin hóa đơn
    gotoxy(4, 5);
    cout << "So Hoa Don: ";
    SetColor(MAU_VANG_SANG);
    cout << hd->hd.SoHD;
    SetColor(MAU_TRANG);
    
    gotoxy(4, 6);
    cout << "Ngay Lap: ";
    SetColor(MAU_VANG_SANG);
    if (hd->hd.NgayLap.ngay < 10) cout << "0";
    cout << hd->hd.NgayLap.ngay << "/";
    if (hd->hd.NgayLap.thang < 10) cout << "0";
    cout << hd->hd.NgayLap.thang << "/" << hd->hd.NgayLap.nam;
    SetColor(MAU_TRANG);
    
    gotoxy(4, 7);
    cout << "Loai: ";
    SetColor(MAU_VANG_SANG);
    cout << (hd->hd.Loai == 'N' ? "NHAP" : "XUAT");
    SetColor(MAU_TRANG);
    
    gotoxy(50, 5);
    cout << "Ho Ten NV: ";
    SetColor(MAU_VANG_SANG);
    cout << nv->HO << " " << nv->TEN;
    SetColor(MAU_TRANG);
    
    gotoxy(50, 6);
    cout << "Ma NV: ";
    SetColor(MAU_VANG_SANG);
    cout << nv->MANV;
    SetColor(MAU_TRANG);
    
    // Bảng chi tiết
    VeKhung(4, 9, 114, 29);
    
    // Header
    int baseX = 6;
    gotoxy(baseX, 10);
    SetColor(MAU_XANH_NHAT_SANG);
    cout << left << setw(5) << "STT";
    gotoxy(baseX + 6, 10); cout << "|";
    gotoxy(baseX + 8, 10); cout << setw(12) << "Ma VT";
    gotoxy(baseX + 21, 10); cout << "|";
    gotoxy(baseX + 23, 10); cout << setw(30) << "Ten Vat Tu";
    gotoxy(baseX + 54, 10); cout << "|";
    gotoxy(baseX + 56, 10); cout << setw(10) << "So Luong";
    gotoxy(baseX + 67, 10); cout << "|";
    gotoxy(baseX + 69, 10); cout << setw(12) << "Don Gia";
    gotoxy(baseX + 82, 10); cout << "|";
    gotoxy(baseX + 84, 10); cout << setw(6) << "VAT %";
    gotoxy(baseX + 91, 10); cout << "|";
    gotoxy(baseX + 93, 10); cout << setw(15) << "Tri Gia";
    SetColor(MAU_TRANG);
    
    gotoxy(5, 11);
    for (int i = 0; i < 108; i++) cout << "-";
    
    // Vẽ đường kẻ dọc
    for (int i = 12; i <= 27; i++) {
        gotoxy(baseX + 6, i); cout << "|";
        gotoxy(baseX + 21, i); cout << "|";
        gotoxy(baseX + 54, i); cout << "|";
        gotoxy(baseX + 67, i); cout << "|";
        gotoxy(baseX + 82, i); cout << "|";
        gotoxy(baseX + 91, i); cout << "|";
    }
    
    // Phân trang
    PhanTrang pt;
    KhoiTaoPhanTrang(pt, soCT, 16);
    
    bool thoat = false;
    
    while (!thoat) {
        // Xóa vùng hiển thị
        for (int i = 12; i <= 27; i++) {
            gotoxy(baseX, i);
            for (int j = 0; j < 103; j++) cout << " ";
        }
        
        // Vẽ lại đường kẻ dọc
        for (int i = 12; i <= 27; i++) {
            gotoxy(baseX + 6, i); cout << "|";
            gotoxy(baseX + 21, i); cout << "|";
            gotoxy(baseX + 54, i); cout << "|";
            gotoxy(baseX + 67, i); cout << "|";
            gotoxy(baseX + 82, i); cout << "|";
            gotoxy(baseX + 91, i); cout << "|";
        }
        
        // Hiển thị chi tiết theo trang
        int batDau = LayViTriBatDau(pt);
        int ketThuc = LayViTriKetThuc(pt);
        
        PTRCTHD ct = hd->hd.dscthd;
        for (int i = 0; i < batDau && ct != NULL; i++) {
            ct = ct->next;
        }
        
        int y = 12;
        int stt = batDau;
        while (ct != NULL && stt <= ketThuc && y <= 27) {
            // STT
            gotoxy(baseX, y);
            cout << left << setw(5) << (stt + 1);
            
            // Ma VT
            gotoxy(baseX + 8, y);
            cout << left << setw(12) << ct->cthd.MAVT;
            
            // Ten VT
            treeVT vt = TimKiemVatTu(root, ct->cthd.MAVT);
            char tenVT[31] = "N/A";
            if (vt != NULL) {
                strncpy(tenVT, vt->vt.TENVT, 29);
                tenVT[29] = '\0';
            }
            gotoxy(baseX + 23, y);
            cout << left << setw(30) << tenVT;
            
            // So Luong
            gotoxy(baseX + 56, y);
            cout << right << setw(10) << (int)ct->cthd.SoLuong;
            
            // Don Gia
            gotoxy(baseX + 69, y);
            cout << right << setw(12) << (int)ct->cthd.DonGia;
            
            // VAT
            gotoxy(baseX + 84, y);
            cout << right << setw(6) << (int)ct->cthd.VAT;
            
            // Tri Gia
            float triGia = ct->cthd.SoLuong * ct->cthd.DonGia * (1 + ct->cthd.VAT / 100.0);
            gotoxy(baseX + 93, y);
            cout << right << setw(15) << fixed << setprecision(0) << triGia;
            
            ct = ct->next;
            stt++;
            y++;
        }
        
        // Tổng trị giá
        gotoxy(4, 30);
        SetColor(MAU_VANG);
        cout << "TONG TRI GIA HOA DON: ";
        SetColor(MAU_VANG_SANG);
        cout << fixed << setprecision(0) << TinhTongTriGiaHD(hd->hd.dscthd);
        SetColor(MAU_TRANG);
        
        // Thanh phím nóng
        gotoxy(4, 32);
        cout << "Trang " << pt.trangHienTai << "/" << pt.tongTrang << "  ";
        
        SetBGColor(MAU_TIM);
        SetColor(MAU_TRANG_SANG);
        cout << " F5: ";
        SetBGColor(MAU_DEN);
        SetColor(MAU_TIM_SANG);
        cout << "TRANG TRUOC ";
        SetColor(MAU_TRANG);
        
        SetBGColor(MAU_TIM);
        SetColor(MAU_TRANG_SANG);
        cout << " F6: ";
        SetBGColor(MAU_DEN);
        SetColor(MAU_TIM_SANG);
        cout << "TRANG SAU ";
        SetColor(MAU_TRANG);
        
        SetBGColor(MAU_DO);
        SetColor(MAU_TRANG_SANG);
        cout << " ESC: ";
        SetBGColor(MAU_DEN);
        SetColor(MAU_TRANG);
        cout << "THOAT";
        
        // Xử lý phím
        int key = _getch();
        
        if (key == 0 || key == 224) {
            key = _getch();
            if (key == PHIM_F5) {
                TrangTruoc(pt);
            } else if (key == PHIM_F6) {
                TrangSau(pt);
            }
        } else if (key == PHIM_ESC) {
            thoat = true;
        }
    }
}

// Menu thống kê báo cáo - phiên bản mới
void MenuThongKeBaoCao(treeVT root, DS_NHANVIEN &dsNV) {
    const char* huongDan[] = {
        "1: TK HD theo thoi gian",
        "2: Top 10 VT doanh thu",
        "3: Doanh thu theo thang",
        "ESC: Thoat"
    };
    int soDongHD = 4;
    
    bool thoat = false;
    
    while (!thoat) {
        VeLayoutChinh("THONG KE BAO CAO");
        
        // Menu chọn loại thống kê trong bảng nhập liệu
        VeBangNhapLieu("CHON LOAI THONG KE");
        
        int x = BANG_NHAP_X + 2;
        int y = BANG_NHAP_Y + 2;
        
        gotoxy(x, y);
        cout << "1. TK hoa don theo thoi gian";
        gotoxy(x, y + 1);
        cout << "2. Top 10 VT doanh thu cao";
        gotoxy(x, y + 2);
        cout << "3. Doanh thu theo thang";
        gotoxy(x, y + 4);
        cout << "0. Quay lai";
        
        VeBangHuongDan(huongDan, soDongHD);
        VeBangThongBao();
        
        int key = _getch();
        
        if (key == PHIM_ESC || key == '0') {
            thoat = true;
        }
        else if (key == '1') {
            // Nhập khoảng thời gian
            Date tuDate, denDate;
            
            XoaVungNhapLieu();
            VeBangNhapLieu("TK HOA DON THEO TG");
            
            tuDate.ngay = NhapSoNguyenTrongBang(x, y, "Tu Date:");
            tuDate.thang = NhapSoNguyenTrongBang(x + 14, y, "Thang:");
            tuDate.nam = NhapSoNguyenTrongBang(x + 26, y, "Nam:");
            
            denDate.ngay = NhapSoNguyenTrongBang(x, y + 2, "Den Date:");
            denDate.thang = NhapSoNguyenTrongBang(x + 14, y + 2, "Thang:");
            denDate.nam = NhapSoNguyenTrongBang(x + 26, y + 2, "Nam:");
            
            // Hiển thị kết quả trong console (tạm thời dùng giao diện cũ)
            clrscr();
            ThongKeHOADONTheoThoiGian(dsNV, tuDate, denDate);
            cout << "\n  Nhan phim bat ky...";
            _getch();
        }
        else if (key == '2') {
            Date tuDate, denDate;
            
            XoaVungNhapLieu();
            VeBangNhapLieu("TOP 10 VT DOANH THU");
            
            tuDate.ngay = NhapSoNguyenTrongBang(x, y, "Tu Date:");
            tuDate.thang = NhapSoNguyenTrongBang(x + 14, y, "Thang:");
            tuDate.nam = NhapSoNguyenTrongBang(x + 26, y, "Nam:");
            
            denDate.ngay = NhapSoNguyenTrongBang(x, y + 2, "Den Date:");
            denDate.thang = NhapSoNguyenTrongBang(x + 14, y + 2, "Thang:");
            denDate.nam = NhapSoNguyenTrongBang(x + 26, y + 2, "Nam:");
            
            clrscr();
            Top10VatTuDoanhThu(dsNV, root, tuDate, denDate);
            cout << "\n  Nhan phim bat ky...";
            _getch();
        }
        else if (key == '3') {
            int nam;
            
            XoaVungNhapLieu();
            VeBangNhapLieu("DOANH THU THEO THANG");
            
            nam = NhapSoNguyenTrongBang(x, y, "Nhap nam:");
            
            clrscr();
            ThongKeDoanhThuTheoThang(dsNV, nam);
            cout << "\n  Nhan phim bat ky...";
            _getch();
        }
    }
}
















