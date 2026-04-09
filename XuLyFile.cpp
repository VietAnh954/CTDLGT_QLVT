/*
    File: XuLyFile.cpp
    Mô tả: Định nghĩa các hàm đọc/ghi file cho tất cả dữ liệu
    Định dạng file: Mỗi dòng là một record, các trường cách nhau bằng ký tự '|'
*/

#include "XuLyFile.h"
#include "VatTu.h"
#include "NhanVien.h"
#include "HoaDon.h"
#include <fstream>
#include <iostream>
#include <sstream>
using namespace std;

// Constants
const int MAX_MAVT = 11;
const int MAX_TENVT = 51;
const int MAX_DVT = 11;
const int MAX_MANV = 11;
const int MAX_HO_NV = 31;
const int MAX_TEN_NV = 21;
const int MAX_PHAI = 10;
const int MAX_SOHD = 21;

// ===================== HÀM HỖ TRỢ =====================

// Kiểm tra file có tồn tại không
bool KiemTraFileTonTai(const char* tenFile) {
    ifstream file(tenFile);
    bool tonTai = file.good();
    file.close();
    return tonTai;
}

// Hàm loại bỏ khoảng trắng đầu cuối chuỗi
void TrimString(char* s) {
    // Loại bỏ khoảng trắng đầu
    int start = 0;
    while (s[start] == ' ' || s[start] == '\t') start++;
    
    if (start > 0) {
        int i = 0;
        while (s[start + i] != '\0') {
            s[i] = s[start + i];
            i++;
        }
        s[i] = '\0';
    }
    
    // Loại bỏ khoảng trắng cuối
    int len = strlen(s);
    while (len > 0 && (s[len - 1] == ' ' || s[len - 1] == '\t' || s[len - 1] == '\n' || s[len - 1] == '\r')) {
        s[--len] = '\0';
    }
}

// ===================== LƯU FILE VẬT TƯ =====================

// Hàm phụ trợ: Duyệt PreOrder và ghi vào file
void GhiNodeVatTu(ofstream &file, treeVT node) {
    if (node == NULL) return;
    
    // Ghi node hiện tại: MAVT|TenVT|DVT|SoLuongTon
    file << node->vt.MAVT << "|"
         << node->vt.TENVT << "|"
         << node->vt.DVT << "|"
         << node->vt.SoLuongTon << endl;
    
    // Duyệt cây con trái và phải
    GhiNodeVatTu(file, node->left);
    GhiNodeVatTu(file, node->right);
}

// Lưu cây vật tư vào file
void LuuFileVatTu(treeVT root, const char* tenFile) {
    ofstream file(tenFile);
    
    if (!file.is_open()) {
        cout << "  [Loi] Khong the mo file " << tenFile << " de ghi!" << endl;
        return;
    }
    
    // Ghi số lượng vật tư
    int soLuong = DemSoLuongVatTu(root);
    file << soLuong << endl;
    
    // Duyệt cây và ghi
    GhiNodeVatTu(file, root);
    
    file.close();
    cout << "  [OK] Da luu " << soLuong << " vat tu vao file " << tenFile << endl;
}

// ===================== ĐỌC FILE VẬT TƯ =====================

// Đọc cây vật tư từ file
void DocFileVatTu(treeVT &root, const char* tenFile) {
    if (!KiemTraFileTonTai(tenFile)) {
        cout << "  [Thong bao] File " << tenFile << " chua ton tai. Bat dau voi danh sach rong." << endl;
        return;
    }
    
    ifstream file(tenFile);
    
    if (!file.is_open()) {
        cout << "  [Loi] Khong the mo file " << tenFile << " de doc!" << endl;
        return;
    }
    
    // Đọc số lượng vật tư
    int soLuong;
    file >> soLuong;
    file.ignore();                   // Bỏ qua ký tự newline
    
    // Đọc từng vật tư
    char line[256];
    int count = 0;
    
    while (count < soLuong && file.getline(line, 256)) {
        char maVT[MAX_MAVT], tenVT[MAX_TENVT], dvt[MAX_DVT];
        float soLuongTon;
        
        // Parse dòng: MAVT|TenVT|DVT|SoLuongTon
        char* token = strtok(line, "|");
        if (token == NULL) continue;
        strcpy(maVT, token);
        TrimString(maVT);
        
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        strcpy(tenVT, token);
        TrimString(tenVT);
        
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        strcpy(dvt, token);
        TrimString(dvt);
        
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        soLuongTon = atof(token);
        
        // Thêm vào cây AVL
        ThemVatTu(root, maVT, tenVT, dvt, soLuongTon);
        count++;
    }
    
    file.close();
    cout << "  [OK] Da doc " << count << " vat tu tu file " << tenFile << endl;
}

// ===================== LƯU FILE NHÂN VIÊN =====================

// Lưu danh sách nhân viên vào file
void LuuFileNhanVien(DS_NHANVIEN &ds, const char* tenFile) {
    ofstream file(tenFile);
    
    if (!file.is_open()) {
        cout << "  [Loi] Khong the mo file " << tenFile << " de ghi!" << endl;
        return;
    }
    
    // Ghi số lượng nhân viên
    file << ds.n << endl;
    
    // Ghi từng nhân viên: MANV|HO|TEN|PHAI
    for (int i = 0; i < ds.n; i++) {
        file << ds.nodes[i]->MANV << "|"
             << ds.nodes[i]->HO << "|"
             << ds.nodes[i]->TEN << "|"
             << ds.nodes[i]->PHAI << endl;
    }
    
    file.close();
    cout << "  [OK] Da luu " << ds.n << " nhan vien vao file " << tenFile << endl;
}

// ===================== ĐỌC FILE NHÂN VIÊN =====================

// Đọc danh sách nhân viên từ file
void DocFileNhanVien(DS_NHANVIEN &ds, const char* tenFile) {
    if (!KiemTraFileTonTai(tenFile)) {
        cout << "  [Thong bao] File " << tenFile << " chua ton tai. Bat dau voi danh sach rong." << endl;
        return;
    }
    
    ifstream file(tenFile);
    
    if (!file.is_open()) {
        cout << "  [Loi] Khong the mo file " << tenFile << " de doc!" << endl;
        return;
    }
    
    // Đọc số lượng nhân viên
    int soLuong;
    file >> soLuong;
    file.ignore();
    
    // Đọc từng nhân viên
    char line[256];
    int count = 0;
    
    while (count < soLuong && file.getline(line, 256)) {
        char maNV[MAX_MANV];
        char ho[MAX_HO_NV], ten[MAX_TEN_NV], phai[MAX_PHAI];
        
        // Parse dòng: MANV|Ho|Ten|Phai
        char* token = strtok(line, "|");
        if (token == NULL) continue;
        strcpy(maNV, token);
        TrimString(maNV);
        
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        strcpy(ho, token);
        TrimString(ho);
        
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        strcpy(ten, token);
        TrimString(ten);
        
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        strcpy(phai, token);
        TrimString(phai);
        
        // Thêm vào danh sách (đã tự động sắp xếp theo mã)
        ThemNhanVien(ds, maNV, ho, ten, phai);
        count++;
    }
    
    file.close();
    cout << "  [OK] Da doc " << count << " nhan vien tu file " << tenFile << endl;
}

// ===================== LƯU FILE HÓA ĐƠN =====================

// Lưu tất cả hóa đơn vào file
// Định dạng: MANV|SoHD|Date|Thang|Nam|Loai|SoCTHD
// Tiếp theo là các dòng chi tiết: MAVT|SoLuong|DonGia|VAT
void LuuFileHoaDon(DS_NHANVIEN &ds, const char* tenFile) {
    ofstream file(tenFile);
    
    if (!file.is_open()) {
        cout << "  [Loi] Khong the mo file " << tenFile << " de ghi!" << endl;
        return;
    }
    
    // Đếm tổng số hóa đơn
    int tongHD = 0;
    for (int i = 0; i < ds.n; i++) {
        tongHD += DemHoaDon(ds.nodes[i]->dshd);
    }
    
    // Ghi số lượng hóa đơn
    file << tongHD << endl;
    
    // Duyệt từng nhân viên và ghi hóa đơn của họ
    for (int i = 0; i < ds.n; i++) {
        PTRHD hd = ds.nodes[i]->dshd;
        
        while (hd != NULL) {
            int soCTHD = DemChiTietHD(hd->hd.dscthd);
            
            // Ghi thông tin hóa đơn
            file << ds.nodes[i]->MANV << "|"
                 << hd->hd.SoHD << "|"
                 << hd->hd.NgayLap.ngay << "|"
                 << hd->hd.NgayLap.thang << "|"
                 << hd->hd.NgayLap.nam << "|"
                 << hd->hd.Loai << "|"
                 << soCTHD << endl;
            
            // Ghi các chi tiết hóa đơn
            PTRCTHD ct = hd->hd.dscthd;
            while (ct != NULL) {
                file << ct->cthd.MAVT << "|"
                     << ct->cthd.SoLuong << "|"
                     << ct->cthd.DonGia << "|"
                     << ct->cthd.VAT << endl;
                ct = ct->next;
            }
            
            hd = hd->next;
        }
    }
    
    file.close();
    cout << "  [OK] Da luu " << tongHD << " hoa don vao file " << tenFile << endl;
}

// ===================== ĐỌC FILE HÓA ĐƠN =====================

// Đọc tất cả hóa đơn từ file và liên kết với nhân viên
void DocFileHoaDon(DS_NHANVIEN &ds, const char* tenFile) {
    if (!KiemTraFileTonTai(tenFile)) {
        cout << "  [Thong bao] File " << tenFile << " chua ton tai." << endl;
        return;
    }
    
    ifstream file(tenFile);
    
    if (!file.is_open()) {
        cout << "  [Loi] Khong the mo file " << tenFile << " de doc!" << endl;
        return;
    }
    
    // Đọc số lượng hóa đơn
    int tongHD;
    file >> tongHD;
    file.ignore();
    
    int count = 0;
    char line[256];
    
    while (count < tongHD && file.getline(line, 256)) {
        // Parse thông tin hóa đơn: MANV|SoHD|ngay|Thang|Nam|Loai|SoCTHD
        int ngay, thang, nam, soCTHD;
        char maNV[MAX_MANV];
        char soHD[MAX_SOHD];
        char loai;
        
        char* token = strtok(line, "|");
        if (token == NULL) continue;
        strcpy(maNV, token);
        TrimString(maNV);
        
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        strcpy(soHD, token);
        TrimString(soHD);
        
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        ngay = atoi(token);
        
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        thang = atoi(token);
        
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        nam = atoi(token);
        
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        loai = token[0];
        
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        soCTHD = atoi(token);
        
        // Tạo hóa đơn mới
        Date ngayLap;
        ngayLap.ngay = ngay;
        ngayLap.thang = thang;
        ngayLap.nam = nam;
        
        PTRHD hdMoi = TaoHoaDon(soHD, ngayLap, loai);
        
        // Đọc các chi tiết hóa đơn
        for (int i = 0; i < soCTHD; i++) {
            if (!file.getline(line, 256)) break;
            
            char maVT[MAX_MAVT];
            float soLuong, donGia, vat;
            
            // Parse: MAVT|SoLuong|DonGia|VAT
            token = strtok(line, "|");
            if (token == NULL) continue;
            strcpy(maVT, token);
            TrimString(maVT);
            
            token = strtok(NULL, "|");
            if (token == NULL) continue;
            soLuong = atof(token);
            
            token = strtok(NULL, "|");
            if (token == NULL) continue;
            donGia = atof(token);
            
            token = strtok(NULL, "|");
            if (token == NULL) continue;
            vat = atof(token);
            
            // Thêm chi tiết vào hóa đơn
            ThemChiTietHD(hdMoi->hd.dscthd, maVT, soLuong, donGia, vat);
        }
        
        // Tìm nhân viên và thêm hóa đơn
        NHANVIEN* nv = LayNhanVien(ds, maNV);
        if (nv != NULL) {
            ThemHoaDon(nv->dshd, hdMoi);
        }
        else {
            // Nhân viên không tồn tại, giải phóng hóa đơn
            HuyDanhSachCTHD(hdMoi->hd.dscthd);
            delete hdMoi;
        }
        
        count++;
    }
    
    file.close();
    cout << "  [OK] Da doc " << count << " hoa don tu file " << tenFile << endl;
}

// ===================== LƯU/ĐỌC TẤT CẢ =====================

// Lưu tất cả dữ liệu vào file
void LuuTatCaFile(treeVT root, DS_NHANVIEN &dsNV) {
    cout << "\n  === LUU DU LIEU ===" << endl;
    LuuFileVatTu(root);
    LuuFileNhanVien(dsNV);
    LuuFileHoaDon(dsNV);
    cout << "  === HOAN TAT ===" << endl;
}

// Đọc tất cả dữ liệu từ file
void DocTatCaFile(treeVT &root, DS_NHANVIEN &dsNV) {
    cout << "\n  === DOC DU LIEU ===" << endl;
    DocFileVatTu(root);
    DocFileNhanVien(dsNV);
    DocFileHoaDon(dsNV);
    cout << "  === HOAN TAT ===" << endl;
}







