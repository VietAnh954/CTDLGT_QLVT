/*
    File: NhanVien.cpp
    Mô tả: Định nghĩa các hàm xử lý mảng con trỏ Nhân viên
    Bao gồm: Thêm, Xóa, Sửa, Tìm kiếm, Sắp xếp theo Tên+Họ
*/

#include "NhanVien.h"
#include "GiaoDien.h"
#include "mylib.h"
#include "Undo.h"
#include <iostream>
#include <iomanip>
using namespace std;

// Các hằng số kích thước
const int MAX_MANV = 11;
const int MAX_TEN_NV = 31;  // HO có thể dài hơn
const int MAX_PHAI = 10;

// Hướng dẫn nhập liệu nhân viên
const char* HUONGDAN_NHAP_NV[] = {
    "Ma NV: Tu dong (NV0001)",
    "Ho: Toi da 10 ky tu chu",
    "Ten: Toi da 10 ky tu chu",
    "Phai: NAM hoac NU",
    "---",
    "ESC: Huy nhap lieu"
};
const int SO_DONG_HD_NV = 6;

// ===================== HÀM KHỞI TẠO =====================

// Tạo nhân viên mới với thông tin được cung cấp
NHANVIEN* TaoNhanVien(const char* maNV, const char* ho, const char* ten, const char* phai) {
    NHANVIEN* nv = new NHANVIEN;  // Cấp phát bộ nhớ
    
    strcpy(nv->MANV, maNV);
    strcpy(nv->HO, ho);
    strcpy(nv->TEN, ten);
    strcpy(nv->PHAI, phai);
    nv->dshd = NULL;                 // Ban đầu chưa có hóa đơn nào
    
    return nv;
}

// Lấy số từ mã nhân viên (VD: "NV0023" -> 23)
int LaySoTuMaNV(const char* maNV) {
    if (strlen(maNV) <= 2) return 0;
    return atoi(maNV + 2);  // Bỏ qua "NV"
}

// Sinh mã nhân viên tiếp theo (NV0001, NV0002, ...)
void SinhMaNVTiepTheo(DS_NHANVIEN &ds, char* maNV) {
    int maxSo = 0;
    
    // Tìm số lớn nhất trong danh sách
    for (int i = 0; i < ds.n; i++) {
        int so = LaySoTuMaNV(ds.nodes[i]->MANV);
        if (so > maxSo) {
            maxSo = so;
        }
    }
    
    // Sinh mã tiếp theo với định dạng NV + 4 số
    sprintf(maNV, "NV%04d", maxSo + 1);
}

// ===================== HÀM SO SÁNH =====================

// So sánh 2 nhân viên theo thứ tự: Tên trước, Họ sau
// Trả về < 0 nếu nv1 đứng trước nv2
// Trả về > 0 nếu nv1 đứng sau nv2
// Trả về = 0 nếu bằng nhau
int SoSanhNhanVien(NHANVIEN* nv1, NHANVIEN* nv2) {
    // So sánh Tên trước (không phân biệt hoa thường)
    int cmpTen = _stricmp(nv1->TEN, nv2->TEN);
    
    if (cmpTen != 0) {
        return cmpTen;               // Nếu tên khác nhau, trả về kết quả so sánh tên
    }
    
    // Nếu tên bằng nhau, so sánh Họ
    return _stricmp(nv1->HO, nv2->HO);
}

// ===================== HÀM KIỂM TRA =====================

// Kiểm tra mã nhân viên có trùng không
bool KiemTraTrungMaNV(DS_NHANVIEN &ds, const char* maNV) {
    for (int i = 0; i < ds.n; i++) {
        if (strcmp(ds.nodes[i]->MANV, maNV) == 0) {
            return true;             // Mã đã tồn tại
        }
    }
    return false;                    // Mã chưa tồn tại
}

// ===================== HÀM TÌM KIẾM =====================

// Tìm nhân viên theo mã, trả về chỉ số trong mảng
int TimNhanVienTheoMa(DS_NHANVIEN &ds, const char* maNV) {
    for (int i = 0; i < ds.n; i++) {
        if (strcmp(ds.nodes[i]->MANV, maNV) == 0) {
            return i;                // Trả về vị trí tìm thấy
        }
    }
    return -1;                       // Không tìm thấy
}

// Lấy con trỏ nhân viên theo mã
NHANVIEN* LayNhanVien(DS_NHANVIEN &ds, const char* maNV) {
    int idx = TimNhanVienTheoMa(ds, maNV);
    if (idx >= 0) {
        return ds.nodes[idx];
    }
    return NULL;
}

// ===================== HÀM THÊM =====================

// So sánh mã nhân viên để sắp xếp theo mã tăng dần
int SoSanhMaNV(const char* ma1, const char* ma2) {
    return strcmp(ma1, ma2);
}

// Chèn nhân viên vào đúng vị trí để duy trì thứ tự sắp xếp theo mã
void ChenNhanVienCoThuTu(DS_NHANVIEN &ds, NHANVIEN* nv) {
    // Tìm vị trí chèn thích hợp (sắp xếp theo mã NV tăng dần)
    int viTriChen = ds.n;      // Mặc định chèn cuối
    
    for (int i = 0; i < ds.n; i++) {
        if (SoSanhMaNV(nv->MANV, ds.nodes[i]->MANV) < 0) {
            viTriChen = i;           // Tìm thấy vị trí đầu tiên mà nv nhỏ hơn
            break;
        }
    }
    
    // Dịch chuyển các phần tử từ viTriChen về sau
    for (int i = ds.n; i > viTriChen; i--) {
        ds.nodes[i] = ds.nodes[i - 1];
    }
    
    // Chèn nhân viên mới vào vị trí
    ds.nodes[viTriChen] = nv;
    ds.n++;
}

// Thêm nhân viên vào danh sách
bool ThemNhanVien(DS_NHANVIEN &ds, const char* maNV, const char* ho, const char* ten, const char* phai) {
    // Kiểm tra danh sách đầy
    if (ds.n >= MAX_NV) {
        return false;                // Danh sách đầy
    }
    
    // Kiểm tra mã trùng
    if (KiemTraTrungMaNV(ds, maNV)) {
        return false;                // Mã đã tồn tại
    }
    
    // Kiểm tra thông tin không được rỗng
    if (strlen(ho) == 0 || strlen(ten) == 0 || strlen(phai) == 0) {
        return false;                // Thông tin không hợp lệ
    }
    
    // Tạo nhân viên mới
    NHANVIEN* nv = TaoNhanVien(maNV, ho, ten, phai);
    
    // Chèn vào đúng vị trí để duy trì thứ tự theo mã
    ChenNhanVienCoThuTu(ds, nv);
    
    return true;
}

// ===================== HÀM XÓA =====================

// Xóa nhân viên theo mã
bool XoaNhanVien(DS_NHANVIEN &ds, const char* maNV) {
    int idx = TimNhanVienTheoMa(ds, maNV);
    
    if (idx < 0) {
        return false;                // Không tìm thấy
    }
    
    // Giải phóng bộ nhớ nhân viên
    // Lưu ý: Cần giải phóng danh sách hóa đơn của nhân viên trước
    // (Sẽ implement sau khi có module HoaDon)
    delete ds.nodes[idx];
    
    // Dịch chuyển các phần tử sau về trước
    for (int i = idx; i < ds.n - 1; i++) {
        ds.nodes[i] = ds.nodes[i + 1];
    }
    
    ds.n--;
    ds.nodes[ds.n] = NULL;        // Xóa con trỏ cuối
    
    return true;
}

// ===================== HÀM SẮP XẾP =====================

// Sắp xếp danh sách nhân viên theo Tên + Họ (Insertion Sort) - dùng để in danh sách
void SapXepNhanVien(DS_NHANVIEN &ds) {
    for (int i = 1; i < ds.n; i++) {
        NHANVIEN* key = ds.nodes[i];
        int j = i - 1;
        
        // Dịch chuyển các phần tử lớn hơn key về sau
        while (j >= 0 && SoSanhNhanVien(ds.nodes[j], key) > 0) {
            ds.nodes[j + 1] = ds.nodes[j];
            j--;
        }
        ds.nodes[j + 1] = key;
    }
}

// Sắp xếp danh sách nhân viên theo mã NV tăng dần (Insertion Sort)
void SapXepNhanVienTheoMa(DS_NHANVIEN &ds) {
    for (int i = 1; i < ds.n; i++) {
        NHANVIEN* key = ds.nodes[i];
        int j = i - 1;
        
        // Dịch chuyển các phần tử có mã lớn hơn key về sau
        while (j >= 0 && SoSanhMaNV(ds.nodes[j]->MANV, key->MANV) > 0) {
            ds.nodes[j + 1] = ds.nodes[j];
            j--;
        }
        ds.nodes[j + 1] = key;
    }
}

// ===================== HÀM HIỆU CHỈNH =====================

// Hiệu chỉnh thông tin nhân viên
bool HieuChinhNhanVien(DS_NHANVIEN &ds, const char* maNV, const char* hoMoi, const char* tenMoi, const char* phaiMoi) {
    NHANVIEN* nv = LayNhanVien(ds, maNV);
    
    if (nv == NULL) {
        return false;                // Không tìm thấy
    }
    
    // Cập nhật thông tin mới (nếu không rỗng)
    if (strlen(hoMoi) > 0) {
        strcpy(nv->HO, hoMoi);
    }
    if (strlen(tenMoi) > 0) {
        strcpy(nv->TEN, tenMoi);
    }
    if (strlen(phaiMoi) > 0) {
        strcpy(nv->PHAI, phaiMoi);
    }
    
    return true;
}

// ===================== HÀM XUẤT DANH SÁCH =====================

// Xuất thông tin 1 nhân viên
void XuatMotNhanVien(NHANVIEN* nv) {
    if (nv == NULL) return;
    
    cout << "| " << right << setw(6) << nv->MANV;
    cout << " | " << left << setw(20) << nv->HO;
    cout << " | " << setw(15) << nv->TEN;
    cout << " | " << setw(5) << nv->PHAI;
    cout << " |" << endl;
}

// Xuất danh sách nhân viên
void XuatDS_NHANVIEN(DS_NHANVIEN &ds) {
    if (ds.n == 0) {
        cout << "\n  Danh sach nhan vien trong!" << endl;
        return;
    }
    
    // In header bảng
    cout << "\n  +" << string(8, '-') << "+" << string(22, '-') << "+"
         << string(17, '-') << "+" << string(7, '-') << "+" << endl;
    cout << "  | " << right << setw(6) << "Ma NV"
         << " | " << left << setw(20) << "Ho"
         << " | " << setw(15) << "Ten"
         << " | " << setw(5) << "Phai" << " |" << endl;
    cout << "  +" << string(8, '-') << "+" << string(22, '-') << "+"
         << string(17, '-') << "+" << string(7, '-') << "+" << endl;
    
    // In từng nhân viên
    for (int i = 0; i < ds.n; i++) {
        cout << "  ";
        XuatMotNhanVien(ds.nodes[i]);
    }
    
    cout << "  +" << string(8, '-') << "+" << string(22, '-') << "+"
         << string(17, '-') << "+" << string(7, '-') << "+" << endl;
    cout << "  Tong cong: " << ds.n << " nhan vien" << endl;
}

// ===================== HÀM HỦY DANH SÁCH =====================

// Giải phóng toàn bộ bộ nhớ danh sách nhân viên
void HuyDanhSachNhanVien(DS_NHANVIEN &ds) {
    for (int i = 0; i < ds.n; i++) {
        if (ds.nodes[i] != NULL) {
            // TODO: Giải phóng danh sách hóa đơn của nhân viên trước
            delete ds.nodes[i];
            ds.nodes[i] = NULL;
        }
    }
    ds.n = 0;
}

// ===================== HÀM NHẬP TỪ BÀN PHÍM =====================

// Đọc chuỗi có khoảng trắng (dùng nội bộ)
void DocChuoiNV(char* s, int maxLen) {
    cin.ignore();
    cin.getline(s, maxLen);
}

// ===================== HÀM HIỂN THỊ TRONG BẢNG =====================

// Vẽ các đường kẻ dọc CỐ ĐỊNH cho bảng nhân viên
void VeDuongDocNhanVien() {
    // Vị trí: STT(6) | Ma NV(12) | Ho(25) | Ten(18) | Phai(10) = 71
    int viTriCot[] = {7, 20, 46, 65};
    for (int c = 0; c < 4; c++) {
        for (int y = BANG_DS_Y + 1; y < BANG_DS_Y + BANG_DS_H; y++) {
            gotoxy(BANG_DS_X + viTriCot[c], y);
            cout << "|";
        }
    }
}

// Hiển thị header bảng nhân viên trong vùng danh sách
void HienHeaderBangNhanVien() {
    // Vẽ đường kẻ dọc CỐ ĐỊNH trước
    VeDuongDocNhanVien();
    
    // Hiển thị tiêu đề các cột
    SetColor(MAU_XANH_NHAT_SANG);
    gotoxy(BANG_DS_X + 2, BANG_DS_Y + 2);
    cout << left << setw(5) << "STT";
    gotoxy(BANG_DS_X + 8, BANG_DS_Y + 2);
    cout << left << setw(11) << "Ma NV";
    gotoxy(BANG_DS_X + 21, BANG_DS_Y + 2);
    cout << left << setw(24) << "Ho";
    gotoxy(BANG_DS_X + 47, BANG_DS_Y + 2);
    cout << left << setw(17) << "Ten";
    gotoxy(BANG_DS_X + 66, BANG_DS_Y + 2);
    cout << left << setw(8) << "Phai";
    SetColor(MAU_TRANG);
    
    // Vẽ đường kẻ ngang dưới header
    gotoxy(BANG_DS_X + 1, BANG_DS_Y + 3);
    for (int i = 0; i < BANG_DS_W - 2; i++) cout << "-";
}

// Hiển thị 1 dòng nhân viên trong bảng
void HienDongNhanVien(NHANVIEN* nv, int stt, int y, bool highlight) {
    // Xóa dòng cũ
    gotoxy(BANG_DS_X + 2, y);
    for (int i = 0; i < BANG_DS_W - 4; i++) cout << " ";
    
    if (highlight) {
        SetBGColor(MAU_XANH_DUONG);
        SetColor(MAU_TRANG_SANG);
    }
    
    // Hiển thị từng cột tại vị trí chính xác
    gotoxy(BANG_DS_X + 2, y);
    cout << left << setw(5) << stt;
    gotoxy(BANG_DS_X + 8, y);
    cout << left << setw(11) << nv->MANV;
    gotoxy(BANG_DS_X + 21, y);
    cout << left << setw(24) << nv->HO;
    gotoxy(BANG_DS_X + 47, y);
    cout << left << setw(17) << nv->TEN;
    gotoxy(BANG_DS_X + 66, y);
    cout << left << setw(8) << nv->PHAI;
    
    if (highlight) {
        SetBGColor(MAU_DEN);
        SetColor(MAU_TRANG);
    }
}

// Hiển thị danh sách nhân viên theo trang
void HienDS_NHANVIENTheoTrang(DS_NHANVIEN &ds, PhanTrang &pt, int viTriChon) {
    // Xóa vùng danh sách (trừ header)
    for (int i = 4; i < BANG_DS_H - 1; i++) {
        gotoxy(BANG_DS_X + 1, BANG_DS_Y + i);
        for (int j = 0; j < BANG_DS_W - 2; j++) cout << " ";
    }
    
    if (ds.n == 0) {
        gotoxy(BANG_DS_X + 5, BANG_DS_Y + 8);
        SetColor(MAU_XAM);
        cout << "Danh sach nhan vien trong!";
        SetColor(MAU_TRANG);
        return;
    }
    
    int batDau = LayViTriBatDau(pt);
    int ketThuc = LayViTriKetThuc(pt);
    
    int y = BANG_DS_Y + 4;
    for (int i = batDau; i <= ketThuc && i < ds.n; i++) {
        bool highlight = (i == viTriChon);
        HienDongNhanVien(ds.nodes[i], i + 1, y, highlight);
        y++;
    }
    
    // Vẽ lại đường kẻ dọc CỐ ĐỊNH sau khi cập nhật dữ liệu
    VeDuongDocNhanVien();
    
    // Hiển thị thông tin trang (nằm ngoài bảng, phía trên phím nóng)
    HienThiThongTinTrang(pt, BANG_DS_X + BANG_DS_W - 20, 30);
}

// Form nhập nhân viên mới trong bảng nhập liệu
bool FormNhapNhanVienMoi(DS_NHANVIEN &ds) {
    XoaVungNhapLieu();
    VeBangNhapLieu("THEM NHAN VIEN MOI");
    
    // Hiển thị hướng dẫn nhập liệu
    VeBangHuongDan(HUONGDAN_NHAP_NV, SO_DONG_HD_NV);
    
    // Kiểm tra danh sách đầy
    if (ds.n >= MAX_NV) {
        HienThiLoi("Danh sach nhan vien da day!");
        return false;
    }
    
    char maNV[MAX_MANV];
    char ho[MAX_TEN_NV], ten[MAX_TEN_NV], phai[MAX_PHAI + 1];
    
    int x = BANG_NHAP_X + 2;
    int y = BANG_NHAP_Y + 2;
    
    // Tự động sinh mã nhân viên
    SinhMaNVTiepTheo(ds, maNV);
    
    // Hiển thị mã nhân viên (tự động)
    gotoxy(x, y);
    SetColor(MAU_XANH_LA_SANG);
    cout << "Ma NV: " << maNV << " (tu dong)";
    SetColor(MAU_TRANG);
    
    // Nhập họ nhân viên - validate không rỗng, tối thiểu 2 ký tự
    while (true) {
        NhapChuoiUTF8(x, y + 2, ho, MAX_TEN_NV - 1, "Ho:");
        
        if (strlen(ho) == 0) {
            HienThiLoi("Ho khong duoc rong!");
            gotoxy(x + strlen("Ho:") + 1, y + 2);
            SetBGColor(MAU_XAM);
            for (int i = 0; i < MAX_TEN_NV; i++) cout << " ";
            SetBGColor(MAU_DEN);
            continue;
        }
        
        if (strlen(ho) < 2) {
            HienThiLoi("Ho phai co it nhat 2 ky tu!");
            gotoxy(x + strlen("Ho:") + 1, y + 2);
            SetBGColor(MAU_XAM);
            for (int i = 0; i < MAX_TEN_NV; i++) cout << " ";
            SetBGColor(MAU_DEN);
            continue;
        }
        
        break;
    }
    
    // Nhập tên nhân viên - validate không rỗng, tối thiểu 2 ký tự
    while (true) {
        NhapChuoiUTF8(x, y + 4, ten, MAX_TEN_NV - 1, "Ten:");
        
        if (strlen(ten) == 0) {
            HienThiLoi("Ten khong duoc rong!");
            gotoxy(x + strlen("Ten:") + 1, y + 4);
            SetBGColor(MAU_XAM);
            for (int i = 0; i < MAX_TEN_NV; i++) cout << " ";
            SetBGColor(MAU_DEN);
            continue;
        }
        
        if (strlen(ten) < 2) {
            HienThiLoi("Ten phai co it nhat 2 ky tu!");
            gotoxy(x + strlen("Ten:") + 1, y + 4);
            SetBGColor(MAU_XAM);
            for (int i = 0; i < MAX_TEN_NV; i++) cout << " ";
            SetBGColor(MAU_DEN);
            continue;
        }
        
        break;
    }
    
    // Nhập phái (NAM/NU) - lặp cho đến khi nhập đúng
    while (true) {
        NhapChuoiUTF8(x, y + 6, phai, 10, "Phai:");
        
        if (strlen(phai) == 0) {
            HienThiLoi("De nghi nhap noi dung!");
            gotoxy(x + strlen("Phai:") + 1, y + 6);
            SetBGColor(MAU_XAM);
            for (int i = 0; i < 10; i++) cout << " ";
            SetBGColor(MAU_DEN);
            continue;
        }
        
        // Chuyển sang chữ hoa để hiển thị và validate
        ChuyenChuHoaUTF8(phai);
        
        // Validate phái
        if (strcmp(phai, "NAM") != 0 && strcmp(phai, "NU") != 0) {
            HienThiLoi("Ban nhap sai quy tac! Chi NAM hoac NU.");
            gotoxy(x + strlen("Phai:") + 1, y + 6);
            SetBGColor(MAU_XAM);
            for (int i = 0; i < 10; i++) cout << " ";
            SetBGColor(MAU_DEN);
            continue;
        }
        
        break; // Nhập đúng, thoát vòng lặp
    }
    
    // Thêm vào danh sách
    if (ThemNhanVien(ds, maNV, ho, ten, phai)) {
        HienThiThanhCong("Them nhan vien thanh cong!");
        return true;
    }
    else {
        HienThiLoi("Khong the them nhan vien!");
        return false;
    }
}

// Form hiệu chỉnh nhân viên
bool FormHieuChinhNhanVien(DS_NHANVIEN &ds, NHANVIEN* nv) {
    if (nv == NULL) {
        HienThiLoi("Chua chon nhan vien!");
        return false;
    }
    
    XoaVungNhapLieu();
    VeBangNhapLieu("HIEU CHINH NHAN VIEN");
    
    char hoMoi[MAX_TEN_NV], tenMoi[MAX_TEN_NV], phaiMoi[MAX_PHAI];
    
    int x = BANG_NHAP_X + 2;
    int y = BANG_NHAP_Y + 2;
    
    // Hiển thị mã nhân viên (không sửa được)
    gotoxy(x, y);
    SetColor(MAU_XAM);
    cout << "Ma NV: " << nv->MANV << " (khong doi)";
    SetColor(MAU_TRANG);
    
    // Hiển thị họ tên hiện tại
    gotoxy(x, y + 1);
    SetColor(MAU_XAM);
    cout << "Ho ten hien tai: " << nv->HO << " " << nv->TEN;
    SetColor(MAU_TRANG);
    
    // Nhập họ mới - validate không rỗng, tối thiểu 2 ký tự
    while (true) {
        NhapChuoiUTF8(x, y + 3, hoMoi, MAX_TEN_NV - 1, "Ho moi:");
        
        if (strlen(hoMoi) == 0) {
            HienThiLoi("Ho khong duoc rong!");
            gotoxy(x + strlen("Ho moi:") + 1, y + 3);
            SetBGColor(MAU_XAM);
            for (int i = 0; i < MAX_TEN_NV; i++) cout << " ";
            SetBGColor(MAU_DEN);
            continue;
        }
        
        if (strlen(hoMoi) < 2) {
            HienThiLoi("Ho phai co it nhat 2 ky tu!");
            gotoxy(x + strlen("Ho moi:") + 1, y + 3);
            SetBGColor(MAU_XAM);
            for (int i = 0; i < MAX_TEN_NV; i++) cout << " ";
            SetBGColor(MAU_DEN);
            continue;
        }
        
        break;
    }
    
    // Nhập tên mới - validate không rỗng, tối thiểu 2 ký tự
    while (true) {
        NhapChuoiUTF8(x, y + 5, tenMoi, MAX_TEN_NV - 1, "Ten moi:");
        
        if (strlen(tenMoi) == 0) {
            HienThiLoi("Ten khong duoc rong!");
            gotoxy(x + strlen("Ten moi:") + 1, y + 5);
            SetBGColor(MAU_XAM);
            for (int i = 0; i < MAX_TEN_NV; i++) cout << " ";
            SetBGColor(MAU_DEN);
            continue;
        }
        
        if (strlen(tenMoi) < 2) {
            HienThiLoi("Ten phai co it nhat 2 ky tu!");
            gotoxy(x + strlen("Ten moi:") + 1, y + 5);
            SetBGColor(MAU_XAM);
            for (int i = 0; i < MAX_TEN_NV; i++) cout << " ";
            SetBGColor(MAU_DEN);
            continue;
        }
        
        break;
    }
    
    // Nhập phái mới - validate NAM/NU
    while (true) {
        NhapChuoiTrongBang(x, y + 7, phaiMoi, MAX_PHAI - 1, "Phai moi:");
        
        if (strlen(phaiMoi) == 0) {
            HienThiLoi("Phai khong duoc rong!");
            gotoxy(x + strlen("Phai moi:") + 1, y + 7);
            SetBGColor(MAU_XAM);
            for (int i = 0; i < MAX_PHAI; i++) cout << " ";
            SetBGColor(MAU_DEN);
            continue;
        }
        
        // Validate phái - NAM/NU only
        if (strcmp(phaiMoi, "NAM") != 0 && strcmp(phaiMoi, "NU") != 0) {
            HienThiLoi("Phai chi duoc NAM hoac NU!");
            gotoxy(x + strlen("Phai moi:") + 1, y + 7);
            SetBGColor(MAU_XAM);
            for (int i = 0; i < MAX_PHAI; i++) cout << " ";
            SetBGColor(MAU_DEN);
            continue;
        }
        
        break;
    }
    
    // Cập nhật thông tin
    if (HieuChinhNhanVien(ds, nv->MANV, hoMoi, tenMoi, phaiMoi)) {
        HienThiThanhCong("Hieu chinh thanh cong!");
        return true;
    }
    else {
        HienThiLoi("Khong the hieu chinh!");
        return false;
    }
}

// Form xóa nhân viên
bool FormXoaNhanVien(DS_NHANVIEN &ds, NHANVIEN* nv) {
    if (nv == NULL) {
        HienThiLoi("Chua chon nhan vien!");
        return false;
    }
    
    XoaVungNhapLieu();
    VeBangNhapLieu("XOA NHAN VIEN");
    
    int x = BANG_NHAP_X + 2;
    int y = BANG_NHAP_Y + 2;
    
    // Hiển thị thông tin nhân viên sẽ xóa
    gotoxy(x, y);
    cout << "Ma NV: " << nv->MANV;
    gotoxy(x, y + 1);
    cout << "Ho ten: " << nv->HO << " " << nv->TEN;
    gotoxy(x, y + 2);
    cout << "Phai: " << nv->PHAI;
    
    gotoxy(x, y + 4);
    SetColor(MAU_DO_SANG);
    cout << "Xac nhan xoa? (Y/N): ";
    SetColor(MAU_TRANG);
    
    HienConTro();
    char c = _getch();
    AnConTro();
    
    if (c == 'y' || c == 'Y') {
        char maNV[MAX_MANV];
        strcpy(maNV, nv->MANV);
        
        if (XoaNhanVien(ds, maNV)) {
            HienThiThanhCong("Xoa nhan vien thanh cong!");
            return true;
        }
        else {
            HienThiLoi("Khong the xoa nhan vien!");
            return false;
        }
    }
    else {
        HienThiThongBao("Da huy xoa.", MAU_VANG);
        return false;
    }
}

// Hàm thực hiện UNDO cho nhân viên
bool ThucHienUndoNhanVien(DS_NHANVIEN &ds, UndoStack<NHANVIEN>& undoStack) {
    if (undoStack.Rong()) {
        HienThiLoi("Khong co thao tac nao de Undo!");
        return false;
    }
    
    UndoAction<NHANVIEN> hanhDong;
    if (!undoStack.LayHanhDong(hanhDong)) {
        return false;
    }
    
    switch (hanhDong.loaiHanhDong) {
        case HANH_DONG_THEM: {
            // Undo THÊM = XÓA nhân viên vừa thêm
            if (XoaNhanVien(ds, hanhDong.duLieuMoi.MANV)) {
                HienThiThanhCong("Undo: Da xoa nhan vien vua them!");
                return true;
            }
            break;
        }
        case HANH_DONG_XOA: {
            // Undo XÓA = THÊM lại nhân viên đã xóa
            if (ThemNhanVien(ds, hanhDong.duLieuCu.MANV, 
                            hanhDong.duLieuCu.HO, 
                            hanhDong.duLieuCu.TEN, 
                            hanhDong.duLieuCu.PHAI)) {
                HienThiThanhCong("Undo: Da them lai nhan vien da xoa!");
                return true;
            }
            break;
        }
        case HANH_DONG_SUA: {
            // Undo SỬA = Khôi phục thông tin cũ
            if (HieuChinhNhanVien(ds, hanhDong.duLieuCu.MANV, 
                                 hanhDong.duLieuCu.HO, 
                                 hanhDong.duLieuCu.TEN, 
                                 hanhDong.duLieuCu.PHAI)) {
                HienThiThanhCong("Undo: Da phuc hoi thong tin cu!");
                return true;
            }
            break;
        }
    }
    
    HienThiLoi("Khong the thuc hien Undo!");
    return false;
}

// Nhập thông tin nhân viên mới từ bàn phím (phiên bản cũ)
void NhapNhanVienMoi(DS_NHANVIEN &ds) {
    char maNV[MAX_MANV];
    char ho[MAX_TEN_NV], ten[MAX_TEN_NV], phai[MAX_PHAI];
    
    cout << "\n  === NHAP NHAN VIEN MOI ===" << endl;
    
    // Kiểm tra danh sách đầy
    if (ds.n >= MAX_NV) {
        cout << "  [Loi] Danh sach nhan vien da day!" << endl;
        return;
    }
    
    // Tự động sinh mã nhân viên
    SinhMaNVTiepTheo(ds, maNV);
    cout << "  Ma nhan vien (tu dong): " << maNV << endl;
    
    // Nhập họ nhân viên
    do {
        cout << "  Nhap ho nhan vien (toi da 10 ky tu): ";
        DocChuoiNV(ho, MAX_TEN_NV);
        
        if (strlen(ho) == 0) {
            cout << "  [Loi] Ho khong duoc rong!" << endl;
        }
        else if (strlen(ho) > MAX_TEN_NV - 1) {
            cout << "  [Loi] Ho toi da 10 ky tu!" << endl;
        }
        else break;
    } while (true);
    
    // Nhập tên nhân viên
    do {
        cout << "  Nhap ten nhan vien (toi da 10 ky tu): ";
        cin.ignore();
        cin.getline(ten, MAX_TEN_NV);
        
        // Xóa khoảng trắng thừa
        ChuanHoaKhoangTrang(ten);
        
        if (strlen(ten) == 0) {
            cout << "  [Loi] Ten khong duoc rong!" << endl;
        }
        else break;
    } while (true);
    
    // Nhập phái
    do {
        cout << "  Nhap phai (NAM/NU): ";
        cin.getline(phai, MAX_PHAI);
        
        // Chuyển thành chữ hoa
        for (int i = 0; phai[i]; i++) {
            phai[i] = toupper(phai[i]);
        }
        
        if (strcmp(phai, "NAM") != 0 && strcmp(phai, "NU") != 0) {
            cout << "  [Loi] Phai chi duoc NAM hoac NU!" << endl;
        }
        else break;
    } while (true);
    
    // Thêm vào danh sách
    if (ThemNhanVien(ds, maNV, ho, ten, phai)) {
        cout << "  [OK] Them nhan vien thanh cong!" << endl;
    }
    else {
        cout << "  [Loi] Khong the them nhan vien!" << endl;
    }
}

// ===================== MENU QUẢN LÝ NHÂN VIÊN VỚI LAYOUT 3 BẢNG =====================

// Hướng dẫn chức năng nhân viên
const char* HUONGDAN_CHUCNANG_NV[] = {
    "UP/DOWN: Di chuyen",
    "F1: Them nhan vien",
    "F2: Sua nhan vien",
    "F3: Xoa nhan vien",
    "F5: Trang truoc",
    "F6: Trang sau",
    "ESC: Thoat"
};
const int SO_DONG_CN_NV = 7;

// ===================== HÀM HỖ TRỢ IN CHUỖI UTF-8 VỚI ĐỘ RỘNG CỐ ĐỊNH =====================

// Đếm số ký tự hiển thị của chuỗi UTF-8 (không phải số byte)
int DemKyTuHienThi_NV(const char* str) {
    int count = 0;
    int i = 0;
    while (str[i] != '\0') {
        unsigned char c = (unsigned char)str[i];
        if (c < 0x80) {
            count++;
            i++;
        } else if ((c & 0xE0) == 0xC0) {
            count++;
            i += 2;
        } else if ((c & 0xF0) == 0xE0) {
            count++;
            i += 3;
        } else if ((c & 0xF8) == 0xF0) {
            count++;
            i += 4;
        } else {
            i++;
        }
    }
    return count;
}

// In chuỗi UTF-8 với độ rộng cố định (căn trái)
void InChuoiDoRongCoDinh_NV(const char* str, int doRong) {
    cout << str;
    int soKyTu = DemKyTuHienThi_NV(str);
    for (int i = soKyTu; i < doRong; i++) {
        cout << " ";
    }
}

// In số với độ rộng cố định (căn phải)
void InSoDoRongCoDinh_NV(int so, int doRong) {
    char buffer[20];
    sprintf(buffer, "%d", so);
    int len = strlen(buffer);
    for (int i = len; i < doRong; i++) {
        cout << " ";
    }
    cout << so;
}

// Hiển thị danh sách nhân viên theo tên+họ (in danh sách)
void HienDanhSachNVTheoTenHo(DS_NHANVIEN &ds) {
    // Tạo bản sao để sắp xếp theo Tên+Họ
    DS_NHANVIEN dsTam;
    dsTam.n = ds.n;
    for (int i = 0; i < ds.n; i++) {
        dsTam.nodes[i] = ds.nodes[i];
    }
    
    // Sắp xếp theo Tên + Họ
    SapXepNhanVien(dsTam);
    
    clrscr();
    
    // Định nghĩa độ rộng các cột cố định
    const int COL_STT = 5;
    const int COL_MANV = 10;
    const int COL_HO = 20;
    const int COL_TEN = 15;
    const int COL_PHAI = 8;
    const int TONG_RONG = COL_STT + COL_MANV + COL_HO + COL_TEN + COL_PHAI + 6;
    
    int startX = 20;
    int startY = 2;
    
    // Vẽ đường viền trên
    gotoxy(startX, startY);
    SetColor(MAU_XANH_NHAT_SANG);
    cout << "+";
    for (int i = 0; i < COL_STT; i++) cout << "-";
    cout << "+";
    for (int i = 0; i < COL_MANV; i++) cout << "-";
    cout << "+";
    for (int i = 0; i < COL_HO; i++) cout << "-";
    cout << "+";
    for (int i = 0; i < COL_TEN; i++) cout << "-";
    cout << "+";
    for (int i = 0; i < COL_PHAI; i++) cout << "-";
    cout << "+";
    
    // Tiêu đề bảng
    gotoxy(startX, startY + 1);
    cout << "|";
    SetColor(MAU_VANG_SANG);
    cout << " ";
    InChuoiDoRongCoDinh_NV("STT", COL_STT - 1);
    SetColor(MAU_XANH_NHAT_SANG);
    cout << "|";
    SetColor(MAU_VANG_SANG);
    cout << " ";
    InChuoiDoRongCoDinh_NV("Ma NV", COL_MANV - 1);
    SetColor(MAU_XANH_NHAT_SANG);
    cout << "|";
    SetColor(MAU_VANG_SANG);
    cout << " ";
    InChuoiDoRongCoDinh_NV("Ho", COL_HO - 1);
    SetColor(MAU_XANH_NHAT_SANG);
    cout << "|";
    SetColor(MAU_VANG_SANG);
    cout << " ";
    InChuoiDoRongCoDinh_NV("Ten", COL_TEN - 1);
    SetColor(MAU_XANH_NHAT_SANG);
    cout << "|";
    SetColor(MAU_VANG_SANG);
    cout << " ";
    InChuoiDoRongCoDinh_NV("Phai", COL_PHAI - 1);
    SetColor(MAU_XANH_NHAT_SANG);
    cout << "|";
    
    // Đường kẻ dưới tiêu đề
    gotoxy(startX, startY + 2);
    cout << "+";
    for (int i = 0; i < COL_STT; i++) cout << "-";
    cout << "+";
    for (int i = 0; i < COL_MANV; i++) cout << "-";
    cout << "+";
    for (int i = 0; i < COL_HO; i++) cout << "-";
    cout << "+";
    for (int i = 0; i < COL_TEN; i++) cout << "-";
    cout << "+";
    for (int i = 0; i < COL_PHAI; i++) cout << "-";
    cout << "+";
    SetColor(MAU_TRANG);
    
    PhanTrang pt;
    KhoiTaoPhanTrang(pt, dsTam.n, 20);
    
    bool thoat = false;
    while (!thoat) {
        // Xóa toàn bộ vùng bảng và dưới bảng
        for (int i = 3; i < 30; i++) {
            gotoxy(startX - 2, startY + i);
            for (int j = 0; j < TONG_RONG + 10; j++) cout << " ";
        }
        
        // Hiển thị theo trang
        int batDau = LayViTriBatDau(pt);
        int ketThuc = LayViTriKetThuc(pt);
        
        int y = startY + 3;
        for (int i = batDau; i <= ketThuc && i < dsTam.n; i++) {
            gotoxy(startX, y);
            SetColor(MAU_XANH_NHAT_SANG);
            cout << "|";
            SetColor(MAU_TRANG);
            
            // STT
            InSoDoRongCoDinh_NV(i + 1, COL_STT - 1);
            cout << " ";
            SetColor(MAU_XANH_NHAT_SANG);
            cout << "|";
            SetColor(MAU_XANH_LA_SANG);
            
            // Mã NV
            cout << " ";
            InChuoiDoRongCoDinh_NV(dsTam.nodes[i]->MANV, COL_MANV - 1);
            SetColor(MAU_XANH_NHAT_SANG);
            cout << "|";
            SetColor(MAU_TRANG);
            
            // Họ
            cout << " ";
            InChuoiDoRongCoDinh_NV(dsTam.nodes[i]->HO, COL_HO - 1);
            SetColor(MAU_XANH_NHAT_SANG);
            cout << "|";
            SetColor(MAU_TRANG);
            
            // Tên
            cout << " ";
            InChuoiDoRongCoDinh_NV(dsTam.nodes[i]->TEN, COL_TEN - 1);
            SetColor(MAU_XANH_NHAT_SANG);
            cout << "|";
            SetColor(MAU_VANG_SANG);
            
            // Phái
            cout << " ";
            InChuoiDoRongCoDinh_NV(dsTam.nodes[i]->PHAI, COL_PHAI - 1);
            SetColor(MAU_XANH_NHAT_SANG);
            cout << "|";
            SetColor(MAU_TRANG);
            
            y++;
        }
        
        // Đường viền dưới bảng
        gotoxy(startX, y);
        SetColor(MAU_XANH_NHAT_SANG);
        cout << "+";
        for (int i = 0; i < COL_STT; i++) cout << "-";
        cout << "+";
        for (int i = 0; i < COL_MANV; i++) cout << "-";
        cout << "+";
        for (int i = 0; i < COL_HO; i++) cout << "-";
        cout << "+";
        for (int i = 0; i < COL_TEN; i++) cout << "-";
        cout << "+";
        for (int i = 0; i < COL_PHAI; i++) cout << "-";
        cout << "+";
        SetColor(MAU_TRANG);
        
        // Thông tin trang
        gotoxy(startX, y + 2);
        SetColor(MAU_XANH_NHAT_SANG);
        cout << "Trang " << pt.trangHienTai << "/" << pt.tongTrang 
             << " | Tong: " << dsTam.n << " nhan vien";
        SetColor(MAU_TRANG);
        
        gotoxy(startX, y + 3);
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
}

// Menu quản lý nhân viên - phiên bản mới với layout 3 bảng
void MenuQuanLyNhanVien(DS_NHANVIEN &ds) {
    // Hiển thị menu con trước
    clrscr();
    VeKhungCoTieuDe(35, 10, 85, 20, "QUAN LY NHAN VIEN");
    
    const char* menuCon[] = {
        "1. Them / Hieu chinh nhan vien",
        "2. In danh sach nhan vien     ",
        "3. Quay lai                   "
    };
    
    int luaChon = XuLyMenu(40, 13, menuCon, 3);
    
    if (luaChon == 1) {
        // In danh sách nhân viên theo Tên+Họ
        HienDanhSachNVTheoTenHo(ds);
        return;
    }
    else if (luaChon == 2 || luaChon == -1) {
        // Quay lại
        return;
    }
    
    // luaChon == 0: Thêm/Hiệu chỉnh
    // Hướng dẫn sử dụng
    const char* huongDan[] = {
        "UP/DOWN: Di chuyen",
        "F1: Them nhan vien",
        "F2: Sua nhan vien",
        "F3: Xoa nhan vien",
        "Ctrl+Z: Undo",
        "F5/F6: Chuyen trang",
        "ESC: Thoat"
    };
    int soDongHD = 7;
    
    // Khởi tạo Undo Stack cho session này
    UndoStack<NHANVIEN> undoNhanVien;
    
    // Khởi tạo phân trang
    PhanTrang pt;
    KhoiTaoPhanTrang(pt, ds.n, SO_DONG_MOT_TRANG);
    
    int viTriChon = 0;
    bool canVeLai = true;
    bool thoat = false;
    int soNVTruoc = ds.n;  // Lưu số lượng nhân viên để phát hiện thay đổi
    
    while (!thoat) {
        if (canVeLai) {
            // Chỉ cập nhật lại phân trang khi số lượng dữ liệu thay đổi
            if (ds.n != soNVTruoc) {
                KhoiTaoPhanTrang(pt, ds.n, SO_DONG_MOT_TRANG);
                soNVTruoc = ds.n;
            }
            if (viTriChon >= ds.n) viTriChon = ds.n > 0 ? ds.n - 1 : 0;
            
            // Vẽ layout chính
            VeLayoutChinh("QUAN LY NHAN VIEN");
            
            // Vẽ bảng danh sách
            VeBangDanhSach("DANH SACH NHAN VIEN");
            HienHeaderBangNhanVien();
            HienDS_NHANVIENTheoTrang(ds, pt, viTriChon);
            
            // Vẽ bảng hướng dẫn
            VeBangHuongDan(huongDan, soDongHD);
            
            // Vẽ bảng thông báo
            VeBangThongBao();
            
            // Vẽ thanh phím nóng
            VeThanhPhimNong();
            
            canVeLai = false;
        }
        
        // Đợi phím nhấn
        int key = _getch();
        
        // Xử lý phím đặc biệt (2 byte)
        if (key == 0 || key == 224) {
            key = _getch();
            
            switch (key) {
                case PHIM_LEN: // Mũi tên lên
                    if (viTriChon > 0) {
                        viTriChon--;
                        int batDau = LayViTriBatDau(pt);
                        if (viTriChon < batDau) {
                            TrangTruoc(pt);
                            canVeLai = true;
                        } else {
                            HienDS_NHANVIENTheoTrang(ds, pt, viTriChon);
                        }
                    }
                    break;
                    
                case PHIM_XUONG: // Mũi tên xuống
                    if (viTriChon < ds.n - 1) {
                        viTriChon++;
                        int ketThuc = LayViTriKetThuc(pt);
                        if (viTriChon > ketThuc) {
                            TrangSau(pt);
                            canVeLai = true;
                        } else {
                            HienDS_NHANVIENTheoTrang(ds, pt, viTriChon);
                        }
                    }
                    break;
                    
                case PHIM_F1: { // Thêm nhân viên
                    // Lưu số lượng trước để biết nhân viên mới
                    int soNVTruocThem = ds.n;
                    
                    if (FormNhapNhanVienMoi(ds)) {
                        // Tìm nhân viên vừa thêm (là nhân viên cuối theo mã)
                        if (ds.n > soNVTruocThem) {
                            // Tìm nhân viên có mã lớn nhất (vừa thêm)
                            NHANVIEN* nvMoi = ds.nodes[ds.n - 1];
                            for (int i = 0; i < ds.n; i++) {
                                if (strcmp(ds.nodes[i]->MANV, nvMoi->MANV) > 0) {
                                    nvMoi = ds.nodes[i];
                                }
                            }
                            
                            // Lưu vào undo stack
                            undoNhanVien.LuuThemMoi(SaoChepNhanVien(*nvMoi));
                        }
                    }
                    canVeLai = true;
                    break;
                }
                    
                case PHIM_F2: { // Sửa nhân viên
                    if (ds.n > 0) {
                        // Lưu thông tin cũ trước khi sửa
                        NHANVIEN nvCu = SaoChepNhanVien(*ds.nodes[viTriChon]);
                        
                        if (FormHieuChinhNhanVien(ds, ds.nodes[viTriChon])) {
                            // Tìm lại nhân viên theo mã (vì có thể đã sắp xếp lại)
                            int viTriMoi = TimNhanVienTheoMa(ds, nvCu.MANV);
                            if (viTriMoi >= 0) {
                                NHANVIEN nvMoi = SaoChepNhanVien(*ds.nodes[viTriMoi]);
                                undoNhanVien.LuuSua(nvCu, nvMoi);
                            }
                        }
                    } else {
                        HienThiLoi("Chua co nhan vien de sua!");
                    }
                    canVeLai = true;
                    break;
                }
                    
                case PHIM_F3: { // Xóa nhân viên
                    if (ds.n > 0) {
                        // Lưu thông tin trước khi xóa
                        NHANVIEN nvBiXoa = SaoChepNhanVien(*ds.nodes[viTriChon]);
                        
                        if (FormXoaNhanVien(ds, ds.nodes[viTriChon])) {
                            // Lưu vào undo stack
                            undoNhanVien.LuuXoa(nvBiXoa);
                        }
                    } else {
                        HienThiLoi("Chua co nhan vien de xoa!");
                    }
                    canVeLai = true;
                    break;
                }
                    
                case PHIM_F5: // Trang trước
                    if (TrangTruoc(pt)) {
                        viTriChon = LayViTriBatDau(pt);
                        canVeLai = true;
                    }
                    break;
                    
                case PHIM_F6: // Trang sau
                    if (TrangSau(pt)) {
                        viTriChon = LayViTriBatDau(pt);
                        canVeLai = true;
                    }
                    break;
            }
        }
        else if (key == PHIM_ESC) { // ESC để thoát
            thoat = true;
        }
        else if (key == PHIM_CTRL_Z) { // Ctrl+Z để UNDO
            if (ThucHienUndoNhanVien(ds, undoNhanVien)) {
                // Cập nhật viTriChon nếu cần
                if (viTriChon >= ds.n) {
                    viTriChon = ds.n > 0 ? ds.n - 1 : 0;
                }
            }
            canVeLai = true;
        }
        else if (key == PHIM_ENTER) { // Enter để xem chi tiết
            if (ds.n > 0) {
                // Hiển thị chi tiết nhân viên trong bảng nhập liệu
                XoaVungNhapLieu();
                VeBangNhapLieu("CHI TIET NHAN VIEN");
                
                NHANVIEN* nv = ds.nodes[viTriChon];
                int x = BANG_NHAP_X + 2;
                int y = BANG_NHAP_Y + 2;
                
                gotoxy(x, y);
                cout << "Ma NV: " << nv->MANV;
                gotoxy(x, y + 1);
                cout << "Ho: " << nv->HO;
                gotoxy(x, y + 2);
                cout << "Ten: " << nv->TEN;
                gotoxy(x, y + 3);
                cout << "Phai: " << nv->PHAI;
                
                gotoxy(x, y + 5);
                SetColor(MAU_XAM);
                cout << "Nhan phim bat ky...";
                SetColor(MAU_TRANG);
                _getch();
                
                canVeLai = true;
            }
        }
    }
}




