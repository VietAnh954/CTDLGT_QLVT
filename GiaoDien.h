/*
    File: GiaoDien.h
    Mô tả: Khai báo các hàm vẽ giao diện Console
    Bao gồm: Vẽ khung, menu thanh sáng, xử lý phím bấm
*/

#ifndef GIAODIEN_H
#define GIAODIEN_H

#include "mylib.h"

// ===================== HẰNG SỐ MÀU SẮC =====================
// Định nghĩa mã màu cho console

#define MAU_DEN 0
#define MAU_XANH_DUONG 1
#define MAU_XANH_LA 2
#define MAU_XANH_NHAT 3
#define MAU_DO 4
#define MAU_TIM 5
#define MAU_VANG 6
#define MAU_TRANG 7
#define MAU_XAM 8
#define MAU_XANH_DUONG_SANG 9
#define MAU_XANH_LA_SANG 10
#define MAU_XANH_NHAT_SANG 11
#define MAU_DO_SANG 12
#define MAU_TIM_SANG 13
#define MAU_VANG_SANG 14
#define MAU_TRANG_SANG 15

// ===================== HẰNG SỐ PHÍM =====================
// Mã phím đặc biệt

#define PHIM_LEN 72
#define PHIM_XUONG 80
#define PHIM_TRAI 75
#define PHIM_PHAI 77
#define PHIM_ENTER 13
#define PHIM_ESC 27
#define PHIM_SPECIAL 224

// Phím chức năng F1-F10
#define PHIM_F1 59
#define PHIM_F2 60
#define PHIM_F3 61
#define PHIM_F4 62
#define PHIM_F5 63
#define PHIM_F6 64
#define PHIM_F7 65
#define PHIM_F8 66
#define PHIM_F9 67
#define PHIM_F10 68

// ===================== CẤU TRÚC PHÂN TRANG =====================
// Quản lý phân trang cho danh sách dữ liệu

#define SO_DONG_MOT_TRANG 20

struct PhanTrang {
    int trangHienTai;      // Trang đang hiển thị (bắt đầu từ 1)
    int tongTrang;         // Tổng số trang
    int tongSoDong;        // Tổng số dòng dữ liệu
    int soDongMotTrang;    // Số dòng hiển thị trên 1 trang
};

// ===================== HẰNG SỐ VỊ TRÍ LAYOUT =====================
// Tọa độ cố định cho layout 3 bảng

// Bảng danh sách bên trái
#define BANG_DS_X 2
#define BANG_DS_Y 3
#define BANG_DS_W 75
#define BANG_DS_H 25

// Bảng nhập liệu bên phải trên
#define BANG_NHAP_X 80
#define BANG_NHAP_Y 3
#define BANG_NHAP_W 38
#define BANG_NHAP_H 12

// Bảng hướng dẫn bên phải dưới
#define BANG_GUIDE_X 80
#define BANG_GUIDE_Y 16
#define BANG_GUIDE_W 38
#define BANG_GUIDE_H 8

// Bảng thông báo
#define BANG_NOTIFY_X 80
#define BANG_NOTIFY_Y 25
#define BANG_NOTIFY_W 38
#define BANG_NOTIFY_H 4

// ===================== HÀM VẼ KHUNG =====================

// Vẽ khung hình chữ nhật với ký tự đặc biệt
void VeKhung(int x1, int y1, int x2, int y2);

// Vẽ khung với tiêu đề
void VeKhungCoTieuDe(int x1, int y1, int x2, int y2, const char* tieuDe);

// Vẽ đường kẻ ngang
void VeDuongNgang(int x1, int x2, int y);

// Vẽ các đường kẻ dọc cho bảng (tại các vị trí cột cố định)
void VeDuongDocCot(int x, int y1, int y2, int viTri[], int soCot);

// ===================== HÀM VẼ MENU =====================

// Vẽ menu thanh sáng (highlight)
// Tham số:
//   x, y: Tọa độ góc trên trái của menu
//   items[]: Mảng các mục menu
//   soMuc: Số lượng mục
//   viTriChon: Vị trí đang được chọn (0-indexed)
void VeMenu(int x, int y, const char* items[], int soMuc, int viTriChon);

// Xử lý menu thanh sáng và trả về lựa chọn
// Trả về index của mục được chọn (0-indexed), -1 nếu nhấn ESC
int XuLyMenu(int x, int y, const char* items[], int soMuc);

// ===================== HÀM VẼ BẢNG =====================

// Vẽ header bảng dữ liệu
void VeHeaderBang(int x, int y, const char* headers[], int soCot, int doCot[]);

// Vẽ dòng kẻ bảng
void VeDongKeBang(int x, int y, int soCot, int doCot[]);

// ===================== HÀM XỬ LÝ PHÍM =====================

// Đọc một phím từ bàn phím (xử lý cả phím mũi tên)
int DocPhim();

// Chờ người dùng nhấn phím bất kỳ
void ChoPhimBatKy();

// ===================== HÀM HIỂN THỊ =====================

// Hiển thị thông báo tại vị trí
void HienThongBao(int x, int y, const char* thongBao, int mauChu = MAU_TRANG);

// Hiển thị thông báo lỗi
void HienThongBaoLoi(const char* thongBao);

// Hiển thị thông báo thành công
void HienThongBaoThanhCong(const char* thongBao);

// Xóa dòng tại vị trí y
void XoaDong(int y);

// ===================== HÀM TIỆN ÍCH =====================

// Căn giữa chuỗi trong độ rộng cho trước
void InCanGiua(const char* s, int doRong);

// Thiết lập console (ẩn con trỏ, thiết lập kích thước)
void ThietLapConsole();

// Ẩn/hiện con trỏ nhấp nháy
void AnConTro();
void HienConTro();

// ===================== HÀM MENU CHÍNH =====================

// Hiển thị màn hình chào
void HienManHinhChao();

// Hiển thị menu chính của chương trình
int HienMenuChinh();

// Hiển thị logo/banner chương trình
void HienLogo(int x, int y);

// ===================== HÀM PHÂN TRANG =====================

// Khởi tạo phân trang
void KhoiTaoPhanTrang(PhanTrang &pt, int tongSoDong, int soDongMotTrang = SO_DONG_MOT_TRANG);

// Tính tổng số trang
int TinhTongTrang(int tongSoDong, int soDongMotTrang);

// Chuyển trang trước (F5)
bool TrangTruoc(PhanTrang &pt);

// Chuyển trang sau (F6)
bool TrangSau(PhanTrang &pt);

// Lấy vị trí bắt đầu của trang hiện tại (0-indexed)
int LayViTriBatDau(PhanTrang &pt);

// Lấy vị trí kết thúc của trang hiện tại (0-indexed)
int LayViTriKetThuc(PhanTrang &pt);

// ===================== HÀM VẼ LAYOUT 3 BẢNG =====================

// Vẽ layout chính với 3 bảng
void VeLayoutChinh(const char* tieuDe);

// Vẽ bảng danh sách bên trái
void VeBangDanhSach(const char* tieuDe);

// Vẽ bảng nhập liệu bên phải
void VeBangNhapLieu(const char* tieuDe);

// Vẽ bảng hướng dẫn
void VeBangHuongDan(const char* huongDan[], int soDong);

// Vẽ bảng thông báo
void VeBangThongBao();

// Hiển thị thông báo trong bảng thông báo
void HienThiThongBao(const char* thongBao, int mau = MAU_TRANG);

// Hiển thị thông báo lỗi trong bảng
void HienThiLoi(const char* thongBao);

// Hiển thị thông báo thành công trong bảng  
void HienThiThanhCong(const char* thongBao);

// ===================== HÀM VẼ THANH PHÍM NÓNG =====================

// Vẽ thanh phím nóng ở dưới bảng danh sách
void VeThanhPhimNong();

// Vẽ thanh phím nóng tùy chỉnh
void VeThanhPhimNongTuyChinh(const char* phimNong[], int soPhim, int y);

// Hiển thị thông tin trang hiện tại
void HienThiThongTinTrang(PhanTrang &pt, int x, int y);

// ===================== HÀM CHUẨN HÓA CHUỖI =====================

// Chuẩn hóa khoảng trắng: xóa đầu/cuối và thu gọn nhiều khoảng trắng thành 1
void ChuanHoaKhoangTrang(char* s);

// Chuyển chuỗi thành CHỮ HOA (cho ASCII)
void ChuyenChuHoa(char* s);

// Chuyển tiếng Việt UTF-8 có dấu thành CHỮ HOA (GIỮ NGUYÊN DẤU)
void ChuyenChuHoaUTF8(char* s);

// Chuyển ký tự tiếng Việt UTF-8 có dấu thành ASCII không dấu
void ChuyenVietThanhASCII(char* s);

// Hàm master: chuẩn hóa chuỗi hoàn chỉnh (bỏ dấu -> chữ hoa -> xóa khoảng trắng)
void ChuanHoaChuoi(char* s);

// ===================== HÀM NHẬP LIỆU TRONG BẢNG =====================

// Kiểm tra chuỗi chỉ chứa chữ cái và khoảng trắng
bool ChiChuaChuCai(const char* s);

// Kiểm tra chuỗi chỉ chứa số
bool ChiChuaSo(const char* s);

// Nhập chuỗi UTF-8 hỗ trợ tiếng Việt có dấu (GIỮ NGUYÊN DẤU)
void NhapChuoiUTF8(int x, int y, char* s, int maxLen, const char* label);

// Nhập chuỗi tại vị trí trong bảng nhập liệu (BỎ DẤU, CHỮ HOA)
void NhapChuoiTrongBang(int x, int y, char* s, int maxLen, const char* label);

// Nhập chuỗi có validate (yêu cầu không rỗng, có thể yêu cầu chỉ chữ cái)
bool NhapChuoiCoValidate(int x, int y, char* s, int maxLen, const char* label, bool chiChuCai);

// Nhập số nguyên tại vị trí trong bảng nhập liệu
int NhapSoNguyenTrongBang(int x, int y, const char* label);

// Nhập số thực tại vị trí trong bảng nhập liệu
float NhapSoThucTrongBang(int x, int y, const char* label);

// Nhập ngày/tháng/năm với validation đầy đủ
bool NhapNgayThangNam(int xNgay, int yNgay, int xThang, int yThang, int xNam, int yNam,
                      int& ngay, int& thang, int& nam, int xNotify, int yNotify);

// Xóa nội dung vùng nhập liệu
void XoaVungNhapLieu();

// ===================== HÀM MENU CON =====================

// Hiển thị menu con với 2 lựa chọn
int HienMenuCon(const char* tieuDe, const char* luaChon1, const char* luaChon2);

// Hiển thị menu con dạng popup
int HienMenuConPopup(int x, int y, const char* tieuDe, const char* items[], int soMuc);

#endif // GIAODIEN_H
