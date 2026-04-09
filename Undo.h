#ifndef UNDO_H
#define UNDO_H

#include <iostream>
#include <string>
#include "CauTruc.h"
using namespace std;

// ===================== ĐỊNH NGHĨA ENUM LOẠI HÀNH ĐỘNG =====================
enum LoaiHanhDong {
    HANH_DONG_THEM = 1,   // Thêm mới
    HANH_DONG_XOA = 2,    // Xóa
    HANH_DONG_SUA = 3     // Sửa
};

// ===================== TEMPLATE STRUCT HÀNH ĐỘNG UNDO =====================
template <typename T>
struct UndoAction {
    LoaiHanhDong loaiHanhDong;  // Loại hành động: THEM, XOA, SUA
    T duLieuCu;                  // Dữ liệu trước khi thay đổi (dùng cho XOA, SUA)
    T duLieuMoi;                 // Dữ liệu sau khi thay đổi (dùng cho THEM, SUA)
    UndoAction* tiepTheo;        // Con trỏ đến hành động tiếp theo (stack)
    
    // Constructor mặc định
    UndoAction() : loaiHanhDong(HANH_DONG_THEM), tiepTheo(NULL) {}
    
    // Constructor với tham số
    UndoAction(LoaiHanhDong loai, T cu, T moi) 
        : loaiHanhDong(loai), duLieuCu(cu), duLieuMoi(moi), tiepTheo(NULL) {}
};

// ===================== TEMPLATE CLASS UNDO STACK =====================
template <typename T>
class UndoStack {
private:
    UndoAction<T>* dinh;    // Đỉnh của stack
    int soLuong;            // Số lượng hành động trong stack
    int gioiHan;            // Giới hạn số lượng undo (tránh tràn bộ nhớ)
    
public:
    // Constructor
    UndoStack(int limit = 50) : dinh(NULL), soLuong(0), gioiHan(limit) {}
    
    // Destructor - Xóa toàn bộ stack
    ~UndoStack() {
        XoaTatCa();
    }
    
    // Kiểm tra stack rỗng
    bool Rong() const {
        return dinh == NULL;
    }
    
    // Lấy số lượng hành động trong stack
    int LaySoLuong() const {
        return soLuong;
    }
    
    // Thêm hành động vào stack (Push)
    void ThemHanhDong(LoaiHanhDong loai, T duLieuCu, T duLieuMoi) {
        // Nếu đã đạt giới hạn, xóa hành động cũ nhất
        if (soLuong >= gioiHan) {
            XoaHanhDongCuNhat();
        }
        
        UndoAction<T>* hanhDongMoi = new UndoAction<T>(loai, duLieuCu, duLieuMoi);
        hanhDongMoi->tiepTheo = dinh;
        dinh = hanhDongMoi;
        soLuong++;
    }
    
    // Lưu hành động THÊM (sau khi thêm mới, undo sẽ xóa đi)
    void LuuThemMoi(T duLieuMoi) {
        T rong = T();  // Dữ liệu rỗng cho duLieuCu
        ThemHanhDong(HANH_DONG_THEM, rong, duLieuMoi);
    }
    
    // Lưu hành động XÓA (sau khi xóa, undo sẽ thêm lại)
    void LuuXoa(T duLieuBiXoa) {
        T rong = T();  // Dữ liệu rỗng cho duLieuMoi
        ThemHanhDong(HANH_DONG_XOA, duLieuBiXoa, rong);
    }
    
    // Lưu hành động SỬA (sau khi sửa, undo sẽ khôi phục dữ liệu cũ)
    void LuuSua(T duLieuCu, T duLieuMoi) {
        ThemHanhDong(HANH_DONG_SUA, duLieuCu, duLieuMoi);
    }
    
    // Lấy hành động trên cùng (không xóa)
    UndoAction<T>* XemDinh() const {
        return dinh;
    }
    
    // Lấy và xóa hành động trên cùng (Pop)
    bool LayHanhDong(UndoAction<T>& ketQua) {
        if (Rong()) {
            return false;
        }
        
        ketQua.loaiHanhDong = dinh->loaiHanhDong;
        ketQua.duLieuCu = dinh->duLieuCu;
        ketQua.duLieuMoi = dinh->duLieuMoi;
        
        UndoAction<T>* tam = dinh;
        dinh = dinh->tiepTheo;
        delete tam;
        soLuong--;
        
        return true;
    }
    
    // Xóa hành động cũ nhất (ở đáy stack)
    void XoaHanhDongCuNhat() {
        if (Rong()) return;
        
        if (dinh->tiepTheo == NULL) {
            // Chỉ có 1 phần tử
            delete dinh;
            dinh = NULL;
            soLuong = 0;
            return;
        }
        
        // Tìm phần tử áp chót
        UndoAction<T>* hienTai = dinh;
        while (hienTai->tiepTheo->tiepTheo != NULL) {
            hienTai = hienTai->tiepTheo;
        }
        
        // Xóa phần tử cuối
        delete hienTai->tiepTheo;
        hienTai->tiepTheo = NULL;
        soLuong--;
    }
    
    // Xóa toàn bộ stack (khi thoát khỏi chức năng)
    void XoaTatCa() {
        while (!Rong()) {
            UndoAction<T>* tam = dinh;
            dinh = dinh->tiepTheo;
            delete tam;
        }
        soLuong = 0;
    }
    
    // Lấy tên loại hành động (để hiển thị)
    static string LayTenHanhDong(LoaiHanhDong loai) {
        switch (loai) {
            case HANH_DONG_THEM: return "THEM MOI";
            case HANH_DONG_XOA:  return "XOA";
            case HANH_DONG_SUA:  return "SUA";
            default: return "KHONG XAC DINH";
        }
    }
};

// ===================== PHÍM TẮT CHO UNDO =====================
#define PHIM_CTRL_Z 26  // Ctrl+Z = ASCII 26

// ===================== HÀM HELPER CHO VATTU =====================
// Sao chép VATTU (dùng cho undo)
inline VATTU SaoChepVatTu(const VATTU& vt) {
    VATTU ketQua;
    strcpy(ketQua.MAVT, vt.MAVT);
    strcpy(ketQua.TENVT, vt.TENVT);
    strcpy(ketQua.DVT, vt.DVT);
    ketQua.SoLuongTon = vt.SoLuongTon;
    ketQua.height = vt.height;
    return ketQua;
}

// Tạo VATTU rỗng
inline VATTU TaoVatTuRong() {
    VATTU vt;
    memset(&vt, 0, sizeof(VATTU));
    return vt;
}

// ===================== HÀM HELPER CHO NHANVIEN =====================
// Sao chép NHANVIEN (dùng cho undo) - CHỈ SAO CHÉP THÔNG TIN CƠ BẢN
inline NHANVIEN SaoChepNhanVien(const NHANVIEN& nv) {
    NHANVIEN ketQua;
    strcpy(ketQua.MANV, nv.MANV);
    strcpy(ketQua.HO, nv.HO);
    strcpy(ketQua.TEN, nv.TEN);
    strcpy(ketQua.PHAI, nv.PHAI);
    ketQua.dshd = NULL;  // Không sao chép danh sách hóa đơn
    return ketQua;
}

// Tạo NHANVIEN rỗng
inline NHANVIEN TaoNhanVienRong() {
    NHANVIEN nv;
    memset(&nv, 0, sizeof(NHANVIEN));
    nv.dshd = NULL;
    return nv;
}

#endif // UNDO_H
