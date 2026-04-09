/*
    File: XuLyFile.h
    Mô tả: Khai báo các hàm đọc/ghi file cho tất cả dữ liệu
    Bao gồm: Vật tư, Nhân viên, Hóa đơn, Chi tiết hóa đơn
*/

#ifndef XULYFILE_H
#define XULYFILE_H

#include "CauTruc.h"

// ===================== ĐƯỜNG DẪN FILE =====================
// Các file dữ liệu được lưu trong cùng thư mục với chương trình

#define FILE_VATTU "data_vattu.txt"
#define FILE_NHANVIEN "data_nhanvien.txt"
#define FILE_HOADON "data_hoadon.txt"

// ===================== HÀM LƯU FILE =====================

// Lưu cây vật tư vào file (duyệt PreOrder)
void LuuFileVatTu(treeVT root, const char* tenFile = FILE_VATTU);

// Lưu danh sách nhân viên vào file (không bao gồm hóa đơn)
void LuuFileNhanVien(DS_NHANVIEN &ds, const char* tenFile = FILE_NHANVIEN);

// Lưu tất cả hóa đơn của tất cả nhân viên vào file
void LuuFileHoaDon(DS_NHANVIEN &ds, const char* tenFile = FILE_HOADON);

// Lưu tất cả dữ liệu vào file
void LuuTatCaFile(treeVT root, DS_NHANVIEN &dsNV);
void LuuTatCaFile(struct VatTu* root, DS_NHANVIEN &dsNV);

// ===================== HÀM ĐỌC FILE =====================

// Đọc cây vật tư từ file
void DocFileVatTu(treeVT &root, const char* tenFile = FILE_VATTU);

// Đọc danh sách nhân viên từ file
void DocFileNhanVien(DS_NHANVIEN &ds, const char* tenFile = FILE_NHANVIEN);

// Đọc tất cả hóa đơn từ file và liên kết với nhân viên
void DocFileHoaDon(DS_NHANVIEN &ds, const char* tenFile = FILE_HOADON);

// Đọc tất cả dữ liệu từ file
void DocTatCaFile(treeVT &root, DS_NHANVIEN &dsNV);

// ===================== HÀM HỖ TRỢ =====================

// Kiểm tra file có tồn tại không
bool KiemTraFileTonTai(const char* tenFile);

#endif // XULYFILE_H

