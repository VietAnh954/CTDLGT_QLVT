/*
    File: GiaoDien.cpp
    Mô tả: Định nghĩa các hàm vẽ giao diện Console
    Bao gồm: Vẽ khung, menu thanh sáng, xử lý phím bấm
*/

#include "GiaoDien.h"
#include <iostream>
#include <iomanip>
#include <string.h>
#include <ctime>
using namespace std;

// ===================== HÀM TIỆN ÍCH =====================

// Thiết lập console
void ThietLapConsole() {
    // Thiết lập kích thước cửa sổ console
    system("mode con: cols=120 lines=40");
    
    // Thiết lập tiêu đề console
    system("title QUAN LY VAT TU - Do An CTDL & GT");
    
    // Ẩn con trỏ nhấp nháy
    AnConTro();
}

// Ẩn con trỏ nhấp nháy
void AnConTro() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hConsole, &cursorInfo);
    cursorInfo.bVisible = FALSE;     // Ẩn con trỏ
    SetConsoleCursorInfo(hConsole, &cursorInfo);
}

// Hiện con trỏ nhấp nháy
void HienConTro() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hConsole, &cursorInfo);
    cursorInfo.bVisible = TRUE;      // Hiện con trỏ
    SetConsoleCursorInfo(hConsole, &cursorInfo);
}

// In chuỗi căn giữa
void InCanGiua(const char* s, int doRong) {
    int len = strlen(s);
    int padding = (doRong - len) / 2;
    
    for (int i = 0; i < padding; i++) cout << " ";
    cout << s;
    for (int i = 0; i < doRong - len - padding; i++) cout << " ";
}

// ===================== HÀM XỬ LÝ PHÍM =====================

// Đọc một phím từ bàn phím
int DocPhim() {
    int phim = _getch();
    
    // Nếu là phím đặc biệt (mũi tên), đọc thêm byte thứ 2
    if (phim == 0 || phim == PHIM_SPECIAL) {
        phim = _getch();
    }
    
    return phim;
}

// Chờ người dùng nhấn phím bất kỳ
void ChoPhimBatKy() {
    cout << "\n  Nhan phim bat ky de tiep tuc...";
    _getch();
}

// ===================== HÀM VẼ KHUNG =====================

// Vẽ khung hình chữ nhật
// Sử dụng ký tự box drawing: ┌ ┐ └ ┘ ─ │
void VeKhung(int x1, int y1, int x2, int y2) {
    // Vẽ góc trên trái
    gotoxy(x1, y1);
    cout << "+";
    
    // Vẽ cạnh trên
    for (int i = x1 + 1; i < x2; i++) {
        cout << "-";
    }
    
    // Vẽ góc trên phải
    cout << "+";
    
    // Vẽ 2 cạnh dọc
    for (int j = y1 + 1; j < y2; j++) {
        gotoxy(x1, j);
        cout << "|";
        gotoxy(x2, j);
        cout << "|";
    }
    
    // Vẽ góc dưới trái
    gotoxy(x1, y2);
    cout << "+";
    
    // Vẽ cạnh dưới
    for (int i = x1 + 1; i < x2; i++) {
        cout << "-";
    }
    
    // Vẽ góc dưới phải
    cout << "+";
}

// Vẽ khung với tiêu đề
void VeKhungCoTieuDe(int x1, int y1, int x2, int y2, const char* tieuDe) {
    // Vẽ khung trước
    VeKhung(x1, y1, x2, y2);
    
    // Vẽ tiêu đề ở giữa cạnh trên
    int doRong = x2 - x1 - 1;
    int lenTieuDe = strlen(tieuDe);
    int viTriTieuDe = x1 + (doRong - lenTieuDe) / 2;
    
    gotoxy(viTriTieuDe, y1);
    SetColor(MAU_VANG_SANG);
    cout << " " << tieuDe << " ";
    SetColor(MAU_TRANG);
}

// Vẽ đường kẻ ngang
void VeDuongNgang(int x1, int x2, int y) {
    gotoxy(x1, y);
    cout << "+";
    for (int i = x1 + 1; i < x2; i++) {
        cout << "-";
    }
    cout << "+";
}

// Vẽ các đường kẻ dọc cho bảng (tại các vị trí cột cố định)
void VeDuongDocCot(int x, int y1, int y2, int viTri[], int soCot) {
    // Vẽ các đường dọc tại các vị trí được chỉ định
    for (int i = 0; i < soCot; i++) {
        int posX = x + viTri[i];
        for (int y = y1; y <= y2; y++) {
            gotoxy(posX, y);
            cout << "|";
        }
    }
}

// ===================== HÀM VẼ MENU =====================

// Vẽ menu với mục được chọn được highlight
void VeMenu(int x, int y, const char* items[], int soMuc, int viTriChon) {
    for (int i = 0; i < soMuc; i++) {
        gotoxy(x, y + i);
        
        if (i == viTriChon) {
            // Mục đang được chọn: nền sáng
            SetBGColor(MAU_TRANG);
            SetColor(MAU_DEN);
            cout << " >> " << items[i] << " << ";
            SetBGColor(MAU_DEN);
            SetColor(MAU_TRANG);
        }
        else {
            // Mục bình thường
            SetColor(MAU_TRANG);
            cout << "    " << items[i] << "    ";
        }
    }
}

// Xử lý menu thanh sáng và trả về lựa chọn
int XuLyMenu(int x, int y, const char* items[], int soMuc) {
    int viTriChon = 0;
    int phim;
    
    // Vẽ menu lần đầu
    VeMenu(x, y, items, soMuc, viTriChon);
    
    while (true) {
        phim = DocPhim();
        
        switch (phim) {
            case PHIM_LEN:
                // Di chuyển lên
                viTriChon--;
                if (viTriChon < 0) viTriChon = soMuc - 1;
                VeMenu(x, y, items, soMuc, viTriChon);
                break;
                
            case PHIM_XUONG:
                // Di chuyển xuống
                viTriChon++;
                if (viTriChon >= soMuc) viTriChon = 0;
                VeMenu(x, y, items, soMuc, viTriChon);
                break;
                
            case PHIM_ENTER:
                // Chọn mục hiện tại
                return viTriChon;
                
            case PHIM_ESC:
                // Thoát menu
                return -1;
        }
    }
}

// ===================== HÀM HIỂN THỊ =====================

// Hiển thị thông báo tại vị trí
void HienThongBao(int x, int y, const char* thongBao, int mauChu) {
    gotoxy(x, y);
    SetColor(mauChu);
    cout << thongBao;
    SetColor(MAU_TRANG);
}

// Hiển thị thông báo lỗi
void HienThongBaoLoi(const char* thongBao) {
    SetColor(MAU_DO_SANG);
    cout << "  [LOI] " << thongBao << endl;
    SetColor(MAU_TRANG);
}

// Hiển thị thông báo thành công
void HienThongBaoThanhCong(const char* thongBao) {
    SetColor(MAU_XANH_LA_SANG);
    cout << "  [OK] " << thongBao << endl;
    SetColor(MAU_TRANG);
}

// Xóa dòng tại vị trí y
void XoaDong(int y) {
    gotoxy(0, y);
    for (int i = 0; i < 120; i++) cout << " ";
    gotoxy(0, y);
}

// ===================== HÀM VẼ BẢNG =====================

// Vẽ header bảng
void VeHeaderBang(int x, int y, const char* headers[], int soCot, int doCot[]) {
    gotoxy(x, y);
    cout << "+";
    for (int i = 0; i < soCot; i++) {
        for (int j = 0; j < doCot[i]; j++) cout << "-";
        cout << "+";
    }
    
    gotoxy(x, y + 1);
    cout << "|";
    for (int i = 0; i < soCot; i++) {
        SetColor(MAU_VANG_SANG);
        InCanGiua(headers[i], doCot[i]);
        SetColor(MAU_TRANG);
        cout << "|";
    }
    
    gotoxy(x, y + 2);
    cout << "+";
    for (int i = 0; i < soCot; i++) {
        for (int j = 0; j < doCot[i]; j++) cout << "-";
        cout << "+";
    }
}

// Vẽ dòng kẻ bảng
void VeDongKeBang(int x, int y, int soCot, int doCot[]) {
    gotoxy(x, y);
    cout << "+";
    for (int i = 0; i < soCot; i++) {
        for (int j = 0; j < doCot[i]; j++) cout << "-";
        cout << "+";
    }
}

// ===================== HÀM MENU CHÍNH =====================

// Hiển thị logo chương trình
void HienLogo(int x, int y) {
    SetColor(MAU_XANH_NHAT_SANG);
    
    gotoxy(x, y);
    cout << " _____ _   _ _____ _   _   _    __   __  ___  _____   _____ _   _ ";
    gotoxy(x, y + 1);
    cout << "|  _  | | | |  _  | \\ | | | |   \\ \\ / / / _ \\|_   _| |_   _| | | |";
    gotoxy(x, y + 2);
    cout << "| | | | | | | |_| |  \\| | | |    \\ V / / /_\\ \\ | |     | | | | | |";
    gotoxy(x, y + 3);
    cout << "| | | | | | |  _  | . ` | | |     \\ /  |  _  | | |     | | | | | |";
    gotoxy(x, y + 4);
    cout << "\\ \\/' / |_| | | | | |\\  | | |____ | |  | | | | | |     | | | |_| |";
    gotoxy(x, y + 5);
    cout << " \\_/\\_\\\\___/\\_| |_|_| \\_/ \\_____/ \\_/  \\_| |_/ \\_/     \\_/  \\___/ ";
    
    SetColor(MAU_TRANG);
}

// Hiển thị màn hình chào
void HienManHinhChao() {
    clrscr();
    VeKhung(5, 2, 115, 35);
    
    // Tiêu đề
    SetColor(MAU_VANG_SANG);
    gotoxy(35, 5);
    cout << "DO AN MON HOC";
    gotoxy(28, 7);
    cout << "CAU TRUC DU LIEU & GIAI THUAT";
    SetColor(MAU_TRANG);
    
    // Tên đề tài
    SetColor(MAU_XANH_NHAT_SANG);
    gotoxy(30, 11);
    cout << "DE TAI: QUAN LY VAT TU";
    SetColor(MAU_TRANG);
    
    // Thông tin
    gotoxy(35, 15);
    cout << "Sinh vien thuc hien:";
    gotoxy(35, 17);
    cout << "Ho va ten: [Ten sinh vien]";
    gotoxy(35, 19);
    cout << "MSSV: [Ma so sinh vien]";
    gotoxy(35, 21);
    cout << "Lop: [Ten lop]";
    
    // Thời gian
    gotoxy(35, 25);
    cout << "Nam hoc: 2025 - 2026";
    
    // Thông báo
    SetColor(MAU_XANH_LA_SANG);
    gotoxy(30, 30);
    cout << "Nhan phim bat ky de tiep tuc...";
    SetColor(MAU_TRANG);
    
    _getch();
}

// Hiển thị menu chính
int HienMenuChinh() {
    clrscr();
    
    // Vẽ khung ngoài
    VeKhungCoTieuDe(5, 2, 115, 35, "QUAN LY VAT TU");
    
    // Các mục menu
    const char* menuItems[] = {
        "1. Quan ly Vat tu       ",
        "2. Quan ly Nhan vien    ",
        "3. Quan ly Hoa don      ",
        "4. Doc du lieu          ",
        "0. Luu & Thoat          "
    };
    
    int soMuc = 5;
    
    // Hiển thị hướng dẫn
    gotoxy(10, 30);
    SetColor(MAU_XAM);
    cout << "Su dung phim mui ten LEN/XUONG de di chuyen, ENTER de chon, ESC de thoat";
    SetColor(MAU_TRANG);
    
    // Xử lý menu và trả về lựa chọn
    int luaChon = XuLyMenu(40, 10, menuItems, soMuc);
    
    // Chuyển đổi từ index sang mã chức năng
    switch (luaChon) {
        case 0: return 1;    // Quản lý vật tư
        case 1: return 2;    // Quản lý nhân viên
        case 2: return 3;    // Quản lý hóa đơn
        case 3: return 4;    // Đọc dữ liệu
        case 4: return 0;    // Lưu & Thoát
        default: return -1;  // ESC (cũng là thoát)
    }
}

// ===================== HÀM PHÂN TRANG =====================

// Khởi tạo phân trang
void KhoiTaoPhanTrang(PhanTrang &pt, int tongSoDong, int soDongMotTrang) {
    pt.tongSoDong = tongSoDong;
    pt.soDongMotTrang = soDongMotTrang;
    pt.trangHienTai = 1;
    pt.tongTrang = TinhTongTrang(tongSoDong, soDongMotTrang);
    if (pt.tongTrang == 0) pt.tongTrang = 1;  // Ít nhất 1 trang
}

// Tính tổng số trang
int TinhTongTrang(int tongSoDong, int soDongMotTrang) {
    if (tongSoDong == 0) return 1;
    return (tongSoDong + soDongMotTrang - 1) / soDongMotTrang;
}

// Chuyển trang trước (F5)
bool TrangTruoc(PhanTrang &pt) {
    if (pt.trangHienTai > 1) {
        pt.trangHienTai--;
        return true;
    }
    return false;
}

// Chuyển trang sau (F6)
bool TrangSau(PhanTrang &pt) {
    if (pt.trangHienTai < pt.tongTrang) {
        pt.trangHienTai++;
        return true;
    }
    return false;
}

// Lấy vị trí bắt đầu của trang hiện tại (0-indexed)
int LayViTriBatDau(PhanTrang &pt) {
    return (pt.trangHienTai - 1) * pt.soDongMotTrang;
}

// Lấy vị trí kết thúc của trang hiện tại (0-indexed)
int LayViTriKetThuc(PhanTrang &pt) {
    int viTriKetThuc = pt.trangHienTai * pt.soDongMotTrang - 1;
    if (viTriKetThuc >= pt.tongSoDong) {
        viTriKetThuc = pt.tongSoDong - 1;
    }
    return viTriKetThuc;
}

// ===================== HÀM VẼ LAYOUT 3 BẢNG =====================

// Vẽ layout chính với 3 bảng
void VeLayoutChinh(const char* tieuDe) {
    clrscr();
    
    // Vẽ tiêu đề chương trình ở trên cùng
    SetColor(MAU_XANH_NHAT_SANG);
    gotoxy(BANG_DS_X, 1);
    cout << "~~~" << tieuDe << "~~~";
    SetColor(MAU_TRANG);
    
    // Vẽ bảng danh sách bên trái
    VeKhung(BANG_DS_X, BANG_DS_Y, BANG_DS_X + BANG_DS_W, BANG_DS_Y + BANG_DS_H);
    
    // Vẽ bảng nhập liệu bên phải trên
    VeKhung(BANG_NHAP_X, BANG_NHAP_Y, BANG_NHAP_X + BANG_NHAP_W, BANG_NHAP_Y + BANG_NHAP_H);
    
    // Vẽ bảng hướng dẫn bên phải dưới
    VeKhung(BANG_GUIDE_X, BANG_GUIDE_Y, BANG_GUIDE_X + BANG_GUIDE_W, BANG_GUIDE_Y + BANG_GUIDE_H);
    
    // Vẽ bảng thông báo
    VeKhung(BANG_NOTIFY_X, BANG_NOTIFY_Y, BANG_NOTIFY_X + BANG_NOTIFY_W, BANG_NOTIFY_Y + BANG_NOTIFY_H);
}

// Vẽ bảng danh sách bên trái với tiêu đề
void VeBangDanhSach(const char* tieuDe) {
    VeKhungCoTieuDe(BANG_DS_X, BANG_DS_Y, BANG_DS_X + BANG_DS_W, BANG_DS_Y + BANG_DS_H, tieuDe);
}

// Vẽ bảng nhập liệu bên phải
void VeBangNhapLieu(const char* tieuDe) {
    VeKhungCoTieuDe(BANG_NHAP_X, BANG_NHAP_Y, BANG_NHAP_X + BANG_NHAP_W, BANG_NHAP_Y + BANG_NHAP_H, tieuDe);
}

// Vẽ bảng hướng dẫn với nội dung
void VeBangHuongDan(const char* huongDan[], int soDong) {
    VeKhungCoTieuDe(BANG_GUIDE_X, BANG_GUIDE_Y, BANG_GUIDE_X + BANG_GUIDE_W, BANG_GUIDE_Y + BANG_GUIDE_H, "~~~GUIDES~~~");
    
    SetColor(MAU_XANH_LA);
    for (int i = 0; i < soDong && i < BANG_GUIDE_H - 2; i++) {
        gotoxy(BANG_GUIDE_X + 2, BANG_GUIDE_Y + 1 + i);
        cout << huongDan[i];
    }
    SetColor(MAU_TRANG);
}

// Vẽ bảng thông báo
void VeBangThongBao() {
    VeKhungCoTieuDe(BANG_NOTIFY_X, BANG_NOTIFY_Y, BANG_NOTIFY_X + BANG_NOTIFY_W, BANG_NOTIFY_Y + BANG_NOTIFY_H, "NOTIFICATIONS");
}

// Hiển thị thông báo trong bảng thông báo
void HienThiThongBao(const char* thongBao, int mau) {
    // Xóa nội dung cũ
    for (int i = 1; i < BANG_NOTIFY_H - 1; i++) {
        gotoxy(BANG_NOTIFY_X + 1, BANG_NOTIFY_Y + i);
        for (int j = 0; j < BANG_NOTIFY_W - 2; j++) cout << " ";
    }
    
    // Hiển thị thông báo mới
    gotoxy(BANG_NOTIFY_X + 2, BANG_NOTIFY_Y + 2);
    SetColor(mau);
    cout << thongBao;
    SetColor(MAU_TRANG);
}

// Hiển thị thông báo lỗi trong bảng với độ trễ 3 giây
void HienThiLoi(const char* thongBao) {
    HienThiThongBao(thongBao, MAU_DO_SANG);
    Sleep(3000); // Đợi 3 giây để người dùng đọc lỗi
    
    // Xóa thông báo sau 3 giây
    gotoxy(BANG_NOTIFY_X + 2, BANG_NOTIFY_Y + 2);
    for (int i = 0; i < BANG_NOTIFY_W - 4; i++) cout << " ";
}

// Hiển thị thông báo thành công trong bảng
void HienThiThanhCong(const char* thongBao) {
    HienThiThongBao(thongBao, MAU_XANH_LA_SANG);
}

// ===================== HÀM VẼ THANH PHÍM NÓNG =====================

// Vẽ thanh phím nóng ở dưới bảng danh sách
void VeThanhPhimNong() {
    int y = BANG_DS_Y + BANG_DS_H + 1;
    
    gotoxy(BANG_DS_X, y);
    
    // F1: Thêm
    SetBGColor(MAU_DO);
    SetColor(MAU_TRANG_SANG);
    cout << " F1 ";
    SetBGColor(MAU_DEN);
    SetColor(MAU_TRANG);
    cout << " THEM ";
    
    cout << " ";
    
    // F2: Sửa
    SetBGColor(MAU_XANH_LA);
    SetColor(MAU_TRANG_SANG);
    cout << " F2 ";
    SetBGColor(MAU_DEN);
    SetColor(MAU_TRANG);
    cout << " SUA ";
    
    cout << " ";
    
    // F3: Xóa
    SetBGColor(MAU_VANG);
    SetColor(MAU_DEN);
    cout << " F3 ";
    SetBGColor(MAU_DEN);
    SetColor(MAU_TRANG);
    cout << " XOA ";
    
    cout << " ";
    
    // F5: Trang trước
    SetBGColor(MAU_XANH_DUONG);
    SetColor(MAU_TRANG_SANG);
    cout << " F5 ";
    SetBGColor(MAU_DEN);
    SetColor(MAU_TRANG);
    cout << " TR.TRUOC ";
    
    cout << " ";
    
    // F6: Trang sau
    SetBGColor(MAU_XANH_DUONG);
    SetColor(MAU_TRANG_SANG);
    cout << " F6 ";
    SetBGColor(MAU_DEN);
    SetColor(MAU_TRANG);
    cout << " TR.SAU ";
    
    cout << " ";
    
    // ESC: Thoát
    SetBGColor(MAU_XAM);
    SetColor(MAU_TRANG_SANG);
    cout << " ESC ";
    SetBGColor(MAU_DEN);
    SetColor(MAU_TRANG);
    cout << " THOAT ";
    
    // F10: Lưu
    gotoxy(BANG_DS_X + BANG_DS_W - 12, y);
    SetBGColor(MAU_TIM);
    SetColor(MAU_TRANG_SANG);
    cout << " F10 ";
    SetBGColor(MAU_DEN);
    SetColor(MAU_TRANG);
    cout << " LUU ";
}

// Hiển thị thông tin trang hiện tại
void HienThiThongTinTrang(PhanTrang &pt, int x, int y) {
    gotoxy(x, y);
    SetColor(MAU_VANG);
    cout << "Trang " << pt.trangHienTai << " / " << pt.tongTrang << "   ";
    SetColor(MAU_TRANG);
}

// ===================== HÀM CHUẨN HÓA CHUỖI =====================

// Chuẩn hóa khoảng trắng: xóa đầu/cuối và thu gọn nhiều khoảng trắng thành 1
void ChuanHoaKhoangTrang(char* s) {
    if (s == NULL || strlen(s) == 0) return;
    
    char temp[256];
    int j = 0;
    bool trongKhoangTrang = false;
    bool daBatDau = false;
    
    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] == ' ' || s[i] == '\t') {
            if (daBatDau && !trongKhoangTrang) {
                temp[j++] = ' ';
                trongKhoangTrang = true;
            }
        } else {
            temp[j++] = s[i];
            trongKhoangTrang = false;
            daBatDau = true;
        }
    }
    
    // Xóa khoảng trắng cuối nếu có
    if (j > 0 && temp[j-1] == ' ') {
        j--;
    }
    
    temp[j] = '\0';
    strcpy(s, temp);
}

// Chuyển chuỗi thành CHỮ HOA (cho ASCII)
void ChuyenChuHoa(char* s) {
    if (s == NULL) return;
    
    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] >= 'a' && s[i] <= 'z') {
            s[i] = s[i] - 'a' + 'A';
        }
    }
}

// Chuyển tiếng Việt UTF-8 có dấu thành CHỮ HOA (GIỮ NGUYÊN DẤU)
void ChuyenChuHoaUTF8(char* s) {
    if (s == NULL || strlen(s) == 0) return;
    
    // Bảng ánh xạ: chữ thường -> chữ HOA (giữ nguyên dấu)
    const char* vietLower[] = {
        "à", "á", "ả", "ã", "ạ",
        "ă", "ằ", "ắ", "ẳ", "ẵ", "ặ",
        "â", "ầ", "ấ", "ẩ", "ẫ", "ậ",
        "è", "é", "ẻ", "ẽ", "ẹ",
        "ê", "ề", "ế", "ể", "ễ", "ệ",
        "ì", "í", "ỉ", "ĩ", "ị",
        "ò", "ó", "ỏ", "õ", "ọ",
        "ô", "ồ", "ố", "ổ", "ỗ", "ộ",
        "ơ", "ờ", "ớ", "ở", "ỡ", "ợ",
        "ù", "ú", "ủ", "ũ", "ụ",
        "ư", "ừ", "ứ", "ử", "ữ", "ự",
        "ỳ", "ý", "ỷ", "ỹ", "ỵ",
        "đ"
    };
    
    const char* vietUpper[] = {
        "À", "Á", "Ả", "Ã", "Ạ",
        "Ă", "Ằ", "Ắ", "Ẳ", "Ẵ", "Ặ",
        "Â", "Ầ", "Ấ", "Ẩ", "Ẫ", "Ậ",
        "È", "É", "Ẻ", "Ẽ", "Ẹ",
        "Ê", "Ề", "Ế", "Ể", "Ễ", "Ệ",
        "Ì", "Í", "Ỉ", "Ĩ", "Ị",
        "Ò", "Ó", "Ỏ", "Õ", "Ọ",
        "Ô", "Ồ", "Ố", "Ổ", "Ỗ", "Ộ",
        "Ơ", "Ờ", "Ớ", "Ở", "Ỡ", "Ợ",
        "Ù", "Ú", "Ủ", "Ũ", "Ụ",
        "Ư", "Ừ", "Ứ", "Ử", "Ữ", "Ự",
        "Ỳ", "Ý", "Ỷ", "Ỹ", "Ỵ",
        "Đ"
    };
    
    const int soKyTu = 67;
    
    char result[512];
    int ri = 0;
    int len = strlen(s);
    
    for (int i = 0; i < len; ) {
        bool timThay = false;
        unsigned char c = (unsigned char)s[i];
        
        // Xử lý ký tự UTF-8 đa byte
        if (c >= 0xC0) {
            int seqLen = 2;
            if (c >= 0xE0) seqLen = 3;
            if (c >= 0xF0) seqLen = 4;
            
            if (i + seqLen <= len) {
                // Tìm trong bảng chữ thường và thay bằng chữ HOA
                for (int j = 0; j < soKyTu && !timThay; j++) {
                    int vietLen = strlen(vietLower[j]);
                    if (i + vietLen <= len && strncmp(s + i, vietLower[j], vietLen) == 0) {
                        // Copy chữ HOA tương ứng
                        strcpy(result + ri, vietUpper[j]);
                        ri += strlen(vietUpper[j]);
                        i += vietLen;
                        timThay = true;
                    }
                }
            }
        }
        
        // Nếu không phải tiếng Việt, xử lý ASCII thường
        if (!timThay) {
            if (s[i] >= 'a' && s[i] <= 'z') {
                result[ri++] = s[i] - 'a' + 'A';
            } else {
                result[ri++] = s[i];
            }
            i++;
        }
    }
    
    result[ri] = '\0';
    strcpy(s, result);
}

// Chuyển ký tự tiếng Việt UTF-8 có dấu thành ASCII không dấu
void ChuyenVietThanhASCII(char* s) {
    if (s == NULL || strlen(s) == 0) return;
    
    // Bảng ánh xạ: tiếng Việt UTF-8 -> ASCII
    const char* vietLower[] = {
        "à", "á", "ả", "ã", "ạ",
        "ă", "ằ", "ắ", "ẳ", "ẵ", "ặ",
        "â", "ầ", "ấ", "ẩ", "ẫ", "ậ",
        "è", "é", "ẻ", "ẽ", "ẹ",
        "ê", "ề", "ế", "ể", "ễ", "ệ",
        "ì", "í", "ỉ", "ĩ", "ị",
        "ò", "ó", "ỏ", "õ", "ọ",
        "ô", "ồ", "ố", "ổ", "ỗ", "ộ",
        "ơ", "ờ", "ớ", "ở", "ỡ", "ợ",
        "ù", "ú", "ủ", "ũ", "ụ",
        "ư", "ừ", "ứ", "ử", "ữ", "ự",
        "ỳ", "ý", "ỷ", "ỹ", "ỵ",
        "đ"
    };
    
    const char* vietUpper[] = {
        "À", "Á", "Ả", "Ã", "Ạ",
        "Ă", "Ằ", "Ắ", "Ẳ", "Ẵ", "Ặ",
        "Â", "Ầ", "Ấ", "Ẩ", "Ẫ", "Ậ",
        "È", "É", "Ẻ", "Ẽ", "Ẹ",
        "Ê", "Ề", "Ế", "Ể", "Ễ", "Ệ",
        "Ì", "Í", "Ỉ", "Ĩ", "Ị",
        "Ò", "Ó", "Ỏ", "Õ", "Ọ",
        "Ô", "Ồ", "Ố", "Ổ", "Ỗ", "Ộ",
        "Ơ", "Ờ", "Ớ", "Ở", "Ỡ", "Ợ",
        "Ù", "Ú", "Ủ", "Ũ", "Ụ",
        "Ư", "Ừ", "Ứ", "Ử", "Ữ", "Ự",
        "Ỳ", "Ý", "Ỷ", "Ỹ", "Ỵ",
        "Đ"
    };
    
    const char asciiMap[] = {
        'A', 'A', 'A', 'A', 'A',
        'A', 'A', 'A', 'A', 'A', 'A',
        'A', 'A', 'A', 'A', 'A', 'A',
        'E', 'E', 'E', 'E', 'E',
        'E', 'E', 'E', 'E', 'E', 'E',
        'I', 'I', 'I', 'I', 'I',
        'O', 'O', 'O', 'O', 'O',
        'O', 'O', 'O', 'O', 'O', 'O',
        'O', 'O', 'O', 'O', 'O', 'O',
        'U', 'U', 'U', 'U', 'U',
        'U', 'U', 'U', 'U', 'U', 'U',
        'Y', 'Y', 'Y', 'Y', 'Y',
        'D'
    };
    
    const int soKyTu = 67;
    
    char result[512];
    int ri = 0;
    int len = strlen(s);
    
    for (int i = 0; i < len; ) {
        bool timThay = false;
        unsigned char c = (unsigned char)s[i];
        
        if (c >= 0xC0) {
            int seqLen = (c >= 0xE0) ? 3 : 2;
            if (c >= 0xF0) seqLen = 4;
            
            if (i + seqLen <= len) {
                for (int j = 0; j < soKyTu && !timThay; j++) {
                    if (strncmp(s + i, vietLower[j], strlen(vietLower[j])) == 0) {
                        result[ri++] = asciiMap[j];
                        i += strlen(vietLower[j]);
                        timThay = true;
                    }
                    else if (strncmp(s + i, vietUpper[j], strlen(vietUpper[j])) == 0) {
                        result[ri++] = asciiMap[j];
                        i += strlen(vietUpper[j]);
                        timThay = true;
                    }
                }
            }
        }
        
        if (!timThay) {
            result[ri++] = s[i++];
        }
    }
    
    result[ri] = '\0';
    strcpy(s, result);
}

// Hàm master: chuẩn hóa chuỗi hoàn chỉnh
void ChuanHoaChuoi(char* s) {
    if (s == NULL || strlen(s) == 0) return;
    
    ChuyenVietThanhASCII(s);  // Bước 1: Bỏ dấu Việt
    ChuyenChuHoa(s);          // Bước 2: Chữ hoa
    ChuanHoaKhoangTrang(s);   // Bước 3: Xóa khoảng trắng thừa
}

// ===================== HÀM NHẬP LIỆU TRONG BẢNG =====================

// Xóa nội dung vùng nhập liệu
void XoaVungNhapLieu() {
    for (int i = 1; i < BANG_NHAP_H - 1; i++) {
        gotoxy(BANG_NHAP_X + 1, BANG_NHAP_Y + i);
        for (int j = 0; j < BANG_NHAP_W - 2; j++) cout << " ";
    }
}

// Kiểm tra chuỗi chỉ chứa chữ cái và khoảng trắng
bool ChiChuaChuCai(const char* s) {
    for (int i = 0; s[i] != '\0'; i++) {
        unsigned char c = (unsigned char)s[i];
        // Cho phép chữ cái ASCII và khoảng trắng
        if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == ' ')) {
            // Kiểm tra nếu là ký tự UTF-8 (tiếng Việt) - cho phép
            if (c < 0x80) {
                return false; // Ký tự ASCII không hợp lệ (số, ký tự đặc biệt)
            }
        }
    }
    return true;
}

// Kiểm tra chuỗi chỉ chứa số
bool ChiChuaSo(const char* s) {
    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] < '0' || s[i] > '9') {
            if (s[i] != '.' && s[i] != '-') { // Cho phép dấu chấm và dấu trừ
                return false;
            }
        }
    }
    return true;
}

// Nhập chuỗi UTF-8 hỗ trợ tiếng Việt có dấu (GIỮ NGUYÊN DẤU)
void NhapChuoiUTF8(int x, int y, char* s, int maxLen, const char* label) {
    gotoxy(x, y);
    SetColor(MAU_XANH_NHAT);
    cout << label;
    SetColor(MAU_TRANG);
    
    // Vẽ ô nhập liệu
    int inputX = x + strlen(label) + 1;
    gotoxy(inputX, y);
    SetBGColor(MAU_XAM);
    for (int i = 0; i < maxLen; i++) cout << " ";
    SetBGColor(MAU_DEN);
    
    // Đặt con trỏ và nhập
    gotoxy(inputX, y);
    HienConTro();
    SetBGColor(MAU_XAM);
    SetColor(MAU_VANG_SANG);
    
    // Nhập từng ký tự, hỗ trợ UTF-8
    int len = 0;
    int displayLen = 0; // Độ dài hiển thị (số ký tự trên màn hình)
    s[0] = '\0';
    
    while (true) {
        int ch = _getch();
        
        if (ch == 13) { // Enter
            break;
        }
        else if (ch == 27) { // ESC
            s[0] = '\0';
            break;
        }
        else if (ch == 8) { // Backspace
            if (len > 0) {
                // Xử lý xóa ký tự UTF-8 (có thể nhiều byte)
                len--;
                // Tìm byte đầu của ký tự UTF-8
                while (len > 0 && (s[len] & 0xC0) == 0x80) {
                    len--;
                }
                s[len] = '\0';
                
                // Xóa trên màn hình
                displayLen--;
                gotoxy(inputX, y);
                for (int i = 0; i < maxLen; i++) cout << " ";
                gotoxy(inputX, y);
                cout << s;
            }
        }
        else if (len < maxLen - 4) { // Để chừa chỗ cho ký tự UTF-8 (tối đa 4 bytes)
            if (ch >= 32 && ch <= 126) { // ASCII thường
                s[len++] = (char)ch;
                s[len] = '\0';
                cout << (char)ch;
                displayLen++;
            }
            else if ((unsigned char)ch >= 0xC0) { // Byte đầu UTF-8
                s[len++] = (char)ch;
                // Đọc các byte tiếp theo của ký tự UTF-8
                int extraBytes = 0;
                if ((ch & 0xE0) == 0xC0) extraBytes = 1; // 2-byte UTF-8
                else if ((ch & 0xF0) == 0xE0) extraBytes = 2; // 3-byte UTF-8
                else if ((ch & 0xF8) == 0xF0) extraBytes = 3; // 4-byte UTF-8
                
                for (int i = 0; i < extraBytes && len < maxLen - 1; i++) {
                    ch = _getch();
                    s[len++] = (char)ch;
                }
                s[len] = '\0';
                
                // Hiển thị lại toàn bộ chuỗi
                gotoxy(inputX, y);
                cout << s;
                displayLen++;
            }
            else if (ch == 0 || ch == 224) { // Phím đặc biệt
                _getch(); // Bỏ qua byte thứ 2
            }
        }
    }
    
    // Chuẩn hóa: xóa khoảng trắng thừa và CHUYỂN CHỮ HOA (giữ nguyên dấu)
    ChuanHoaKhoangTrang(s);
    ChuyenChuHoaUTF8(s);  // Chuyển thành CHỮ HOA nhưng GIỮ dấu tiếng Việt
    
    // Hiển thị lại sau khi chuẩn hóa
    gotoxy(inputX, y);
    for (int i = 0; i < maxLen; i++) cout << " ";
    gotoxy(inputX, y);
    cout << s;
    
    SetBGColor(MAU_DEN);
    SetColor(MAU_TRANG);
    AnConTro();
}

// Nhập chuỗi tại vị trí trong bảng nhập liệu (BỎ DẤU, CHỮ HOA)
void NhapChuoiTrongBang(int x, int y, char* s, int maxLen, const char* label) {
    gotoxy(x, y);
    SetColor(MAU_XANH_NHAT);
    cout << label;
    SetColor(MAU_TRANG);
    
    // Vẽ ô nhập liệu
    int inputX = x + strlen(label) + 1;
    gotoxy(inputX, y);
    SetBGColor(MAU_XAM);
    for (int i = 0; i < maxLen; i++) cout << " ";
    SetBGColor(MAU_DEN);
    
    // Đặt con trỏ và nhập
    gotoxy(inputX, y);
    HienConTro();
    SetBGColor(MAU_XAM);
    SetColor(MAU_VANG_SANG);
    
    // Nhập từng ký tự để kiểm soát tốt hơn
    int len = 0;
    s[0] = '\0';
    
    while (true) {
        int ch = _getch();
        
        if (ch == 13) { // Enter
            break;
        }
        else if (ch == 27) { // ESC
            s[0] = '\0';
            break;
        }
        else if (ch == 8) { // Backspace
            if (len > 0) {
                len--;
                s[len] = '\0';
                gotoxy(inputX + len, y);
                cout << " ";
                gotoxy(inputX + len, y);
            }
        }
        else if (ch >= 32 && ch <= 126 && len < maxLen) { // Ký tự in được ASCII
            s[len++] = (char)ch;
            s[len] = '\0';
            cout << (char)ch;
        }
        else if (ch == 0 || ch == 224) { // Phím đặc biệt - bỏ qua
            _getch(); // Đọc byte thứ 2
        }
    }
    
    // Chuẩn hóa sau khi nhấn Enter: bỏ dấu Việt, chữ hoa, xóa khoảng trắng thừa
    ChuanHoaChuoi(s);
    
    // Hiển thị lại chuỗi đã chuẩn hóa
    gotoxy(inputX, y);
    for (int i = 0; i < maxLen; i++) cout << " ";
    gotoxy(inputX, y);
    cout << s;
    
    SetBGColor(MAU_DEN);
    SetColor(MAU_TRANG);
    AnConTro();
}

// Nhập chuỗi có validate (yêu cầu không rỗng, chỉ chữ cái)
// Trả về true nếu nhập thành công, false nếu người dùng nhấn ESC
bool NhapChuoiCoValidate(int x, int y, char* s, int maxLen, const char* label, bool chiChuCai) {
    while (true) {
        NhapChuoiTrongBang(x, y, s, maxLen, label);
        
        // Kiểm tra rỗng
        if (strlen(s) == 0) {
            HienThiLoi("De nghi nhap noi dung!");
            // Xóa ô nhập và cho nhập lại
            gotoxy(x + strlen(label) + 1, y);
            SetBGColor(MAU_XAM);
            for (int i = 0; i < maxLen; i++) cout << " ";
            SetBGColor(MAU_DEN);
            continue;
        }
        
        // Kiểm tra chỉ chứa chữ cái (nếu yêu cầu)
        if (chiChuCai && !ChiChuaChuCai(s)) {
            HienThiLoi("Ban nhap sai quy tac! Chi duoc nhap chu.");
            // Xóa ô nhập và cho nhập lại
            gotoxy(x + strlen(label) + 1, y);
            SetBGColor(MAU_XAM);
            for (int i = 0; i < maxLen; i++) cout << " ";
            SetBGColor(MAU_DEN);
            s[0] = '\0';
            continue;
        }
        
        return true;
    }
}

// Nhập số nguyên tại vị trí trong bảng nhập liệu
int NhapSoNguyenTrongBang(int x, int y, const char* label) {
    char buffer[20];
    NhapChuoiTrongBang(x, y, buffer, 15, label);
    return atoi(buffer);
}

// Nhập số thực tại vị trí trong bảng nhập liệu
float NhapSoThucTrongBang(int x, int y, const char* label) {
    char buffer[20];
    NhapChuoiTrongBang(x, y, buffer, 15, label);
    return (float)atof(buffer);
}

// ===================== HÀM MENU CON =====================

// Hiển thị menu con với 2 lựa chọn
int HienMenuCon(const char* tieuDe, const char* luaChon1, const char* luaChon2) {
    // Vẽ popup menu con ở giữa màn hình
    int x = 40, y = 12;
    int w = 40, h = 8;
    
    VeKhungCoTieuDe(x, y, x + w, y + h, tieuDe);
    
    const char* items[] = {luaChon1, luaChon2, "Quay lai"};
    
    return XuLyMenu(x + 5, y + 2, items, 3);
}

// Hiển thị menu con dạng popup
int HienMenuConPopup(int x, int y, const char* tieuDe, const char* items[], int soMuc) {
    // Tính chiều rộng popup dựa trên item dài nhất
    int maxLen = strlen(tieuDe);
    for (int i = 0; i < soMuc; i++) {
        int len = strlen(items[i]);
        if (len > maxLen) maxLen = len;
    }
    
    int w = maxLen + 10;
    int h = soMuc + 4;
    
    // Vẽ popup
    VeKhungCoTieuDe(x, y, x + w, y + h, tieuDe);
    
    return XuLyMenu(x + 3, y + 2, items, soMuc);
}

// Nhập ngày/tháng/năm với validation đầy đủ
bool NhapNgayThangNam(int xNgay, int yNgay, int xThang, int yThang, int xNam, int yNam,
                      int& ngay, int& thang, int& nam, int xNotify, int yNotify) {
    char ngayStr[3] = "", thangStr[3] = "", namStr[5] = "";
    
    // Lấy ngày hiện tại để so sánh
    time_t t = time(NULL);
    struct tm* now = localtime(&t);
    int ngayHienTai = now->tm_mday;
    int thangHienTai = now->tm_mon + 1;
    int namHienTai = now->tm_year + 1900;
    
    // ===== NHẬP NGÀY với validate ngay =====
    bool nhapLaiNgay = true;
    while (nhapLaiNgay) {
        // Xóa thông báo cũ
        gotoxy(xNotify, yNotify);
        for (int i = 0; i < 70; i++) cout << " ";
        
        // Xóa ô nhập cũ
        gotoxy(xNgay, yNgay);
        SetBGColor(MAU_XAM);
        cout << "  ";
        SetBGColor(MAU_DEN);
        gotoxy(xNgay, yNgay);
        
        HienConTro();
        SetBGColor(MAU_XAM);
        SetColor(MAU_VANG_SANG);
        
        int len = 0;
        ngayStr[0] = '\0';
        
        while (true) {
            int ch = _getch();
            
            if (ch == 13) { // Enter
                break;
            }
            else if (ch == 27) { // ESC - hủy bỏ
                AnConTro();
                SetBGColor(MAU_DEN);
                SetColor(MAU_TRANG);
                return false;
            }
            else if (ch == 8) { // Backspace
                if (len > 0) {
                    len--;
                    ngayStr[len] = '\0';
                    gotoxy(xNgay + len, yNgay);
                    cout << " ";
                    gotoxy(xNgay + len, yNgay);
                }
            }
            else if (ch >= '0' && ch <= '9' && len < 2) { // Chỉ cho phép số
                ngayStr[len++] = (char)ch;
                ngayStr[len] = '\0';
                cout << (char)ch;
            }
        }
        
        // Validate ngày ngay sau khi nhập
        if (strlen(ngayStr) == 0) {
            gotoxy(xNotify, yNotify);
            SetColor(MAU_DO_SANG);
            cout << "NGAY KHONG DUOC DE TRONG!";
            SetColor(MAU_TRANG);
            SetBGColor(MAU_DEN);
            _getch();
            continue; // Nhập lại ngày
        }
        
        // Tự động thêm số 0 phía trước nếu chỉ nhập 1 chữ số
        if (strlen(ngayStr) == 1) {
            ngayStr[1] = ngayStr[0];
            ngayStr[0] = '0';
            ngayStr[2] = '\0';
            gotoxy(xNgay, yNgay);
            cout << ngayStr;
        }
        
        ngay = atoi(ngayStr);
        
        // Validate giá trị ngày (1-31)
        if (ngay < 1 || ngay > 31) {
            gotoxy(xNotify, yNotify);
            SetColor(MAU_DO_SANG);
            cout << "NGAY PHAI TU 01 DEN 31!";
            SetColor(MAU_TRANG);
            SetBGColor(MAU_DEN);
            _getch();
            continue; // Nhập lại ngày
        }
        
        nhapLaiNgay = false; // Ngày hợp lệ, chuyển sang tháng
    }
    
    SetBGColor(MAU_DEN);
    
    // ===== NHẬP THÁNG với validate ngay =====
    bool nhapLaiThang = true;
    while (nhapLaiThang) {
        // Xóa thông báo cũ
        gotoxy(xNotify, yNotify);
        for (int i = 0; i < 70; i++) cout << " ";
        
        // Xóa ô nhập cũ
        gotoxy(xThang, yThang);
        SetBGColor(MAU_XAM);
        cout << "  ";
        SetBGColor(MAU_DEN);
        gotoxy(xThang, yThang);
        
        HienConTro();
        SetBGColor(MAU_XAM);
        SetColor(MAU_VANG_SANG);
        
        int len = 0;
        thangStr[0] = '\0';
        
        while (true) {
            int ch = _getch();
            
            if (ch == 13) { // Enter
                break;
            }
            else if (ch == 27) { // ESC
                AnConTro();
                SetBGColor(MAU_DEN);
                SetColor(MAU_TRANG);
                return false;
            }
            else if (ch == 8) { // Backspace
                if (len > 0) {
                    len--;
                    thangStr[len] = '\0';
                    gotoxy(xThang + len, yThang);
                    cout << " ";
                    gotoxy(xThang + len, yThang);
                }
            }
            else if (ch >= '0' && ch <= '9' && len < 2) {
                thangStr[len++] = (char)ch;
                thangStr[len] = '\0';
                cout << (char)ch;
            }
        }
        
        // Validate tháng ngay sau khi nhập
        if (strlen(thangStr) == 0) {
            gotoxy(xNotify, yNotify);
            SetColor(MAU_DO_SANG);
            cout << "THANG KHONG DUOC DE TRONG!";
            SetColor(MAU_TRANG);
            SetBGColor(MAU_DEN);
            _getch();
            continue; // Nhập lại tháng
        }
        
        // Tự động thêm số 0 phía trước
        if (strlen(thangStr) == 1) {
            thangStr[1] = thangStr[0];
            thangStr[0] = '0';
            thangStr[2] = '\0';
            gotoxy(xThang, yThang);
            cout << thangStr;
        }
        
        thang = atoi(thangStr);
        
        // Validate giá trị tháng (1-12)
        if (thang < 1 || thang > 12) {
            gotoxy(xNotify, yNotify);
            SetColor(MAU_DO_SANG);
            cout << "THANG PHAI TU 01 DEN 12!";
            SetColor(MAU_TRANG);
            SetBGColor(MAU_DEN);
            _getch();
            continue; // Nhập lại tháng
        }
        
        nhapLaiThang = false; // Tháng hợp lệ, chuyển sang năm
    }
    
    SetBGColor(MAU_DEN);
    
    // ===== NHẬP NĂM với validate ngay =====
    bool nhapLaiNam = true;
    while (nhapLaiNam) {
        // Xóa thông báo cũ
        gotoxy(xNotify, yNotify);
        for (int i = 0; i < 70; i++) cout << " ";
        
        // Xóa ô nhập cũ
        gotoxy(xNam, yNam);
        SetBGColor(MAU_XAM);
        cout << "    ";
        SetBGColor(MAU_DEN);
        gotoxy(xNam, yNam);
        
        HienConTro();
        SetBGColor(MAU_XAM);
        SetColor(MAU_VANG_SANG);
        
        int len = 0;
        namStr[0] = '\0';
        
        while (true) {
            int ch = _getch();
            
            if (ch == 13) { // Enter
                break;
            }
            else if (ch == 27) { // ESC
                AnConTro();
                SetBGColor(MAU_DEN);
                SetColor(MAU_TRANG);
                return false;
            }
            else if (ch == 8) { // Backspace
                if (len > 0) {
                    len--;
                    namStr[len] = '\0';
                    gotoxy(xNam + len, yNam);
                    cout << " ";
                    gotoxy(xNam + len, yNam);
                }
            }
            else if (ch >= '0' && ch <= '9' && len < 4) {
                namStr[len++] = (char)ch;
                namStr[len] = '\0';
                cout << (char)ch;
            }
        }
        
        // Validate năm ngay sau khi nhập
        if (strlen(namStr) == 0) {
            gotoxy(xNotify, yNotify);
            SetColor(MAU_DO_SANG);
            cout << "NAM KHONG DUOC DE TRONG!";
            SetColor(MAU_TRANG);
            SetBGColor(MAU_DEN);
            _getch();
            continue; // Nhập lại năm
        }
        
        if (strlen(namStr) < 4) {
            gotoxy(xNotify, yNotify);
            SetColor(MAU_DO_SANG);
            cout << "NAM PHAI NHAP DAY DU 4 CHU SO! (VD: 2025)";
            SetColor(MAU_TRANG);
            SetBGColor(MAU_DEN);
            _getch();
            continue; // Nhập lại năm
        }
        
        nam = atoi(namStr);
        
        // Validate giá trị năm
        if (nam < 1900 || nam > 2100) {
            gotoxy(xNotify, yNotify);
            SetColor(MAU_DO_SANG);
            cout << "NAM KHONG HOP LE! (1900-2100)";
            SetColor(MAU_TRANG);
            SetBGColor(MAU_DEN);
            _getch();
            continue; // Nhập lại năm
        }
        
        nhapLaiNam = false; // Năm hợp lệ
    }
    
    AnConTro();
    SetBGColor(MAU_DEN);
    SetColor(MAU_TRANG);
    
    // ===== VALIDATE TỔNG HỢP: Ngày có hợp lệ với tháng đó không =====
    int ngayTrongThang[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool laNamNhuan = (nam % 4 == 0 && nam % 100 != 0) || (nam % 400 == 0);
    if (thang == 2 && laNamNhuan) {
        ngayTrongThang[2] = 29;
    }
    
    if (ngay > ngayTrongThang[thang]) {
        gotoxy(xNotify, yNotify);
        SetColor(MAU_DO_SANG);
        cout << "NGAY KHONG HOP LE! THANG " << thang << " NAM " << nam << " CHI CO " << ngayTrongThang[thang] << " NGAY";
        SetColor(MAU_TRANG);
        _getch();
        
        // Xóa ngày cũ và nhập lại
        return NhapNgayThangNam(xNgay, yNgay, xThang, yThang, xNam, yNam, ngay, thang, nam, xNotify, yNotify);
    }
    
    // ===== VALIDATE: Không được nhập ngày tương lai =====
    if (nam > namHienTai || 
        (nam == namHienTai && thang > thangHienTai) ||
        (nam == namHienTai && thang == thangHienTai && ngay > ngayHienTai)) {
        gotoxy(xNotify, yNotify);
        SetColor(MAU_DO_SANG);
        cout << "KHONG DUOC NHAP NGAY TUONG LAI!";
        SetColor(MAU_TRANG);
        _getch();
        
        // Nhập lại từ đầu
        return NhapNgayThangNam(xNgay, yNgay, xThang, yThang, xNam, yNam, ngay, thang, nam, xNotify, yNotify);
    }
    
    // Xóa thông báo
    gotoxy(xNotify, yNotify);
    for (int i = 0; i < 70; i++) cout << " ";
    
    return true;
}

