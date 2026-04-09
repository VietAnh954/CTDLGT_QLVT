/*
    File: VatTu.h
    Mô tả: Khai báo các hàm xử lý cây AVL vật tư
    Theo cấu trúc: nodeVT chứa VATTU, treeVT = nodeVT*
*/

#ifndef VATTU_H
#define VATTU_H

#include "CauTruc.h"

// ===================== HÀM CƠ BẢN AVL =====================
int LayChieuCao(treeVT node);
int Max(int a, int b);
int LayHeSoCanBang(treeVT node);
treeVT XoayPhai(treeVT y);
treeVT XoayTrai(treeVT x);

// ===================== HÀM TẠO NODE =====================
treeVT TaoNodeVatTu(const char* maVT, const char* tenVT, const char* dvt, int soLuongTon);

// ===================== HÀM THÊM/XÓA =====================
treeVT ThemNodeAVL(treeVT node, treeVT newNode);
bool ThemVatTu(treeVT &root, const char* maVT, const char* tenVT, const char* dvt, int soLuongTon);
treeVT XoaNodeAVL(treeVT root, const char* maVT);

// ===================== HÀM TÌM KIẾM =====================
treeVT TimKiemVatTu(treeVT root, const char* maVT);
void TimVatTuTheoTen(treeVT root, const char* tenTimKiem, treeVT* ketQua, int &soKetQua);
bool KiemTraTrungMaVT(treeVT root, const char* maVT);
treeVT TimNodeNhoNhat(treeVT node);

treeVT TimNodeNhoNhat(treeVT node);

// ===================== HÀM DUYỆT CÂY =====================
void DuyetGiuaTang(treeVT root, treeVT* arr, int &index);
void DuyetGiuaGiam(treeVT root, treeVT* arr, int &index);
int DemSoNodeAVL(treeVT root);
void ChuyenAVLThanhMang(treeVT root, treeVT* arr, int& index);

// ===================== HÀM TẠO MÃ TỰ ĐỘNG =====================
void TaoMaVatTuTuDong(treeVT root, char* maVT);

// ===================== HÀM GIẢI PHÓNG BỘ NHỚ =====================
void GiaiPhongCayAVL(treeVT &root);

// ===================== HÀM CẬP NHẬT SỐ LƯỢNG TỒN =====================
bool CapNhatSoLuongTon(treeVT root, const char* maVT, int soLuong, char loai);

// ===================== HÀM HỖ TRỢ =====================
int DemSoLuongVatTu(treeVT root);
void DuyetInOrder(treeVT root, treeVT* arr, int &index);

// ===================== HÀM GIAO DIỆN =====================
void MenuQuanLyVatTu(treeVT &root);
bool FormNhapVatTuMoi(treeVT &root);
bool FormHieuChinhVatTu(treeVT root, treeVT vt);
bool FormXoaVatTu(treeVT &root, treeVT vt);

#endif // VATTU_H

