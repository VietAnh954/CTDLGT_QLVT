/*
    File: NhanVien.h
    Mô tả: Khai báo các hàm xử lý mảng con trỏ Nhân viên
    Theo cấu trúc: DS_NHANVIEN với n và nodes[]
*/

#ifndef NHANVIEN_H
#define NHANVIEN_H

#include "CauTruc.h"

// ===================== HÀM KHỞI TẠO =====================

// Tạo nhân viên mới
NHANVIEN* TaoNhanVien(const char* maNV, const char* ho, const char* ten, const char* phai);

// Sinh mã nhân viên tiếp theo (NV0001, NV0002, ...)
void SinhMaNVTiepTheo(DS_NHANVIEN &ds, char* maNV);

// ===================== HÀM THÊM NHÂN VIÊN =====================

// Thêm nhân viên vào danh sách, đảm bảo sắp xếp theo Tên + Họ
// Trả về true nếu thêm thành công, false nếu danh sách đầy hoặc mã trùng
bool ThemNhanVien(DS_NHANVIEN &ds, const char* maNV, const char* ho, const char* ten, const char* phai);

// Kiểm tra mã nhân viên có trùng không
bool KiemTraTrungMaNV(DS_NHANVIEN &ds, const char* maNV);

// ===================== HÀM TÌM KIẾM =====================

// Tìm nhân viên theo mã
// Trả về chỉ số trong mảng nếu tìm thấy, -1 nếu không tìm thấy
int TimNhanVienTheoMa(DS_NHANVIEN &ds, const char* maNV);

// Lấy con trỏ nhân viên theo mã
NHANVIEN* LayNhanVien(DS_NHANVIEN &ds, const char* maNV);

// ===================== HÀM XÓA NHÂN VIÊN =====================

// Xóa nhân viên theo mã
// Trả về true nếu xóa thành công
bool XoaNhanVien(DS_NHANVIEN &ds, const char* maNV);

// ===================== HÀM SẮP XẾP =====================

// So sánh 2 nhân viên theo Tên + Họ
// Trả về < 0 nếu nv1 đứng trước nv2, > 0 nếu sau, = 0 nếu bằng
int SoSanhNhanVien(NHANVIEN* nv1, NHANVIEN* nv2);

// Sắp xếp danh sách nhân viên theo Tên + Họ tăng dần
void SapXepNhanVien(DS_NHANVIEN &ds);

// Chèn nhân viên vào đúng vị trí đã sắp xếp
void ChenNhanVienCoThuTu(DS_NHANVIEN &ds, NHANVIEN* nv);

// ===================== HÀM HIỆU CHỈNH =====================

// Hiệu chỉnh thông tin nhân viên
bool HieuChinhNhanVien(DS_NHANVIEN &ds, const char* maNV, const char* hoMoi, const char* tenMoi, const char* phaiMoi);

// ===================== HÀM SẮP XẾP THEO MÃ =====================

// Sắp xếp danh sách nhân viên theo mã NV tăng dần
void SapXepNhanVienTheoMa(DS_NHANVIEN &ds);

// ===================== HÀM XUẤT DANH SÁCH =====================

// Xuất danh sách nhân viên ra màn hình
void XuatDanhSachNhanVien(DS_NHANVIEN &ds);

// Xuất thông tin 1 nhân viên
void XuatMotNhanVien(NHANVIEN* nv);

// ===================== HÀM HỦY DANH SÁCH =====================

// Giải phóng toàn bộ bộ nhớ danh sách nhân viên
void HuyDanhSachNhanVien(DS_NHANVIEN &ds);

// ===================== HÀM NHẬP TỪ BÀN PHÍM =====================

// Nhập thông tin nhân viên mới từ bàn phím
void NhapNhanVienMoi(DS_NHANVIEN &ds);

// Menu quản lý nhân viên
void MenuQuanLyNhanVien(DS_NHANVIEN &ds);

#endif // NHANVIEN_H
