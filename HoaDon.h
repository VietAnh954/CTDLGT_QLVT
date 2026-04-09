/*
    File: HoaDon.h
    Mô tả: Khai báo các hàm xử lý Hóa đơn và Chi tiết hóa đơn
    Bao gồm: Lập hóa đơn nhập/xuất, thêm/xóa chi tiết, in hóa đơn, thống kê
*/

#ifndef HOADON_H
#define HOADON_H

#include "CauTruc.h"

// ===================== HÀM XỬ LÝ CHI TIẾT HÓA ĐƠN =====================

// Tạo chi tiết hóa đơn mới
PTRCTHD TaoChiTietHD(const char* maVT, float soLuong, float donGia, float vat);

// Thêm chi tiết vào cuối danh sách chi tiết hóa đơn
void ThemChiTietHD(PTRCTHD &head, const char* maVT, float soLuong, float donGia, float vat);

// Xóa chi tiết hóa đơn theo mã vật tư (chỉ dùng khi đang lập hóa đơn)
bool XoaChiTietHD(PTRCTHD &head, const char* maVT);

// Tìm chi tiết hóa đơn theo mã vật tư
PTRCTHD TimChiTietHD(PTRCTHD head, const char* maVT);

// Tính tổng trị giá của một hóa đơn (dựa trên danh sách chi tiết)
float TinhTongTriGiaHD(PTRCTHD head);

// Đếm số chi tiết trong hóa đơn
int DemChiTietHD(PTRCTHD head);

// Giải phóng danh sách chi tiết hóa đơn
void HuyDanhSachCTHD(PTRCTHD &head);

// ===================== HÀM XỬ LÝ HÓA ĐƠN =====================

// Tạo hóa đơn mới
PTRHD TaoHoaDon(const char* soHD, Date DateLap, char loai);

// Thêm hóa đơn vào cuối danh sách hóa đơn của nhân viên
void ThemHoaDon(PTRHD &head, PTRHD hdMoi);

// Tìm hóa đơn theo số hóa đơn (tìm trong toàn bộ danh sách nhân viên)
// Tham số: dsNV - danh sách nhân viên, soHD - số hóa đơn cần tìm
// Trả về: con trỏ đến hóa đơn nếu tìm thấy, NULL nếu không
PTRHD TimHoaDon(DS_NHANVIEN &dsNV, const char* soHD);

// Tìm hóa đơn trong danh sách của một nhân viên
PTRHD TimHoaDonTrongDS(PTRHD head, const char* soHD);

// Kiểm tra số hóa đơn có trùng không (tìm trong toàn bộ)
bool KiemTraTrungSoHD(DS_NHANVIEN &dsNV, const char* soHD);

// Đếm số hóa đơn của một nhân viên
int DemHoaDon(PTRHD head);

// Sinh số hóa đơn tiếp theo (HD0001, HD0002, ...)
void SinhSoHDTiepTheo(DS_NHANVIEN &dsNV, char* soHD);

// Kiểm tra năm nhuận
bool LaNamNhuan(int nam);

// Kiểm tra ngày hợp lệ (dd/mm/yyyy)
bool KiemTraDateHopLe(int Date, int thang, int nam);

// Giải phóng danh sách hóa đơn
void HuyDanhSachHoaDon(PTRHD &head);

// ===================== HÀM LẬP HÓA ĐƠN =====================

// Lập hóa đơn nhập kho (Loại 'N')
// Tham số: root - cây vật tư (để cập nhật số lượng tồn)
//          dsNV - danh sách nhân viên (để lưu hóa đơn)
//          maNV - mã nhân viên lập hóa đơn
void LapHoaDonNhap(treeVT &root, DS_NHANVIEN &dsNV, const char* maNV);

// Lập hóa đơn xuất kho (Loại 'X')
// Tương tự như hóa đơn nhập nhưng kiểm tra số lượng tồn trước khi xuất
void LapHoaDonXuat(treeVT &root, DS_NHANVIEN &dsNV, const char* maNV);

// ===================== HÀM IN HÓA ĐƠN =====================

// In chi tiết một hóa đơn theo số hóa đơn
void InHoaDon(DS_NHANVIEN &dsNV, treeVT root, const char* soHD);

// In danh sách tất cả hóa đơn của một nhân viên
void InDanhSachHoaDonNV(PTRHD head);

// ===================== HÀM THỐNG KÊ =====================

// Thống kê hóa đơn trong khoảng thời gian
void ThongKeHoaDonTheoThoiGian(DS_NHANVIEN &dsNV, Date tuDate, Date denDate);

// In 10 vật tư có doanh thu cao nhất trong khoảng thời gian
void Top10VatTuDoanhThu(DS_NHANVIEN &dsNV, treeVT root, Date tuDate, Date denDate);

// Thống kê doanh thu theo từng tháng trong năm
void ThongKeDoanhThuTheoThang(DS_NHANVIEN &dsNV, int nam);

// ===================== HÀM MENU =====================

// Menu quản lý hóa đơn
void MenuQuanLyHoaDon(treeVT &root, DS_NHANVIEN &dsNV);

// In chi tiết hóa đơn với phân trang
void InChiTietHoaDon(PTRHD hd, NHANVIEN* nv, treeVT root);

// Hiển thị thống kê hóa đơn theo thời gian
void HienThiThongKeHDTheoThoiGian(DS_NHANVIEN &dsNV, Date tuDate, Date denDate);

// Hiển thị Top 10 vật tư có doanh thu cao nhất
void HienThiTop10VatTuDoanhThu(DS_NHANVIEN &dsNV, treeVT root, Date tuDate, Date denDate);

// Hiển thị thống kê doanh thu theo tháng trong năm
void HienThiThongKeDoanhThuTheoThang(DS_NHANVIEN &dsNV, int nam);

// Menu thống kê báo cáo
void MenuThongKeBaoCao(treeVT root, DS_NHANVIEN &dsNV);

#endif // HOADON_H


