/*
    File: VatTu.cpp
    Mô tả: Định nghĩa các hàm xử lý cây AVL vật tư
    Theo cấu trúc: nodeVT chứa VATTU, treeVT = nodeVT*
*/

#include "VatTu.h"
#include "GiaoDien.h"
#include "mylib.h"
#include "Undo.h"
#include <iostream>
#include <iomanip>
#include <conio.h>
#include <stdio.h>
using namespace std;

// Các hằng số kích thước
const int MAX_MAVT = 11;
const int MAX_TEN = 51;
const int MAX_DVT = 11;

// Hướng dẫn nhập liệu vật tư
const char* HUONGDAN_NHAP_VT[] = {
    "Ma VT: Tu dong (VT0001)",
    "Ten VT: Toi da 50 ky tu",
    "DVT: Toi da 10 ky tu",
    "SL Ton: So nguyen (0-99999)",
    "---",
    "ESC: Huy nhap lieu"
};
const int SO_DONG_HD_VT = 6;

// ===================== HÀM CƠ BẢN CỦA CÂY AVL =====================

// Lấy chiều cao của node, trả về 0 nếu node NULL
int LayChieuCao(treeVT node) {
    if (node == NULL) return 0;
    return node->vt.height;
}

// Lấy hệ số cân bằng = chiều cao trái - chiều cao phải
// Nếu > 1: cây lệch trái, < -1: cây lệch phải
int LayHeSoCanBang(treeVT node) {
    if (node == NULL) return 0;
    return LayChieuCao(node->left) - LayChieuCao(node->right);
}

// Trả về giá trị lớn hơn
int Max(int a, int b) {
    return (a > b) ? a : b;
}

// ===================== HÀM XOAY CÂY AVL =====================

/*
    Xoay phải quanh node y:
         y                x
        / \              / \
       x   T3    -->    T1  y`
      / \                  / \
     T1  T2               T2  T3
*/
treeVT XoayPhai(treeVT y) {
    treeVT x = y->left;              // x là con trái của y
    treeVT T2 = x->right;            // T2 là con phải của x

    // Thực hiện xoay
    x->right = y;                    // y trở thành con phải của x
    y->left = T2;                    // T2 trở thành con trái của y

    // Cập nhật chiều cao (cập nhật y trước vì y bây giờ là con của x)
    y->vt.height = Max(LayChieuCao(y->left), LayChieuCao(y->right)) + 1;
    x->vt.height = Max(LayChieuCao(x->left), LayChieuCao(x->right)) + 1;

    return x; // x trở thành gốc mới
}

/*
    Xoay trái quanh node x:
       x                  y
      / \                / \
     T1  y      -->     x   T3
        / \            / \
       T2  T3         T1  T2
*/
treeVT XoayTrai(treeVT x) {
    treeVT y = x->right;             // y là con phải của x
    treeVT T2 = y->left;             // T2 là con trái của y

    // Thực hiện xoay
    y->left = x;                     // x trở thành con trái của y
    x->right = T2;                   // T2 trở thành con phải của x

    // Cập nhật chiều cao
    x->vt.height = Max(LayChieuCao(x->left), LayChieuCao(x->right)) + 1;
    y->vt.height = Max(LayChieuCao(y->left), LayChieuCao(y->right)) + 1;

    return y; // y trở thành gốc mới
}

// ===================== HÀM THÊM NODE =====================

// Tạo node vật tư mới với thông tin được cung cấp
treeVT TaoNodeVatTu(const char* maVT, const char* tenVT, const char* dvt, int soLuongTon) {
    treeVT newNode = new nodeVT;     // Cấp phát bộ nhớ cho node mới
    
    // Sao chép thông tin vào node->vt
    strcpy(newNode->vt.MAVT, maVT);
    strcpy(newNode->vt.TENVT, tenVT);
    strcpy(newNode->vt.DVT, dvt);
    newNode->vt.SoLuongTon = soLuongTon;
    
    // Khởi tạo các thuộc tính AVL
    newNode->left = NULL;
    newNode->right = NULL;
    newNode->vt.height = 1;          // Node mới có chiều cao 1 (là lá)
    
    return newNode;
}

// Thêm node vào cây AVL (đệ quy)
treeVT ThemNodeAVL(treeVT node, treeVT newNode) {
    // Bước 1: Thêm node theo quy tắc BST thông thường
    if (node == NULL) {
        return newNode;              // Vị trí trống, chèn node mới vào đây
    }

    int cmp = strcmp(newNode->vt.MAVT, node->vt.MAVT);
    
    if (cmp < 0) {
        // Mã vật tư mới nhỏ hơn -> đi sang trái
        node->left = ThemNodeAVL(node->left, newNode);
    }
    else if (cmp > 0) {
        // Mã vật tư mới lớn hơn -> đi sang phải
        node->right = ThemNodeAVL(node->right, newNode);
    }
    else {
        // Mã vật tư trùng -> không thêm (trả về node hiện tại)
        return node;
    }

    // Bước 2: Cập nhật chiều cao của node tổ tiên
    node->vt.height = 1 + Max(LayChieuCao(node->left), LayChieuCao(node->right));

    // Bước 3: Lấy hệ số cân bằng để kiểm tra node có mất cân bằng không
    int balance = LayHeSoCanBang(node);

    // Bước 4: Xử lý 4 trường hợp mất cân bằng

    // Trường hợp Left-Left (LL): Node mới thêm ở cây con trái của con trái
    if (balance > 1 && strcmp(newNode->vt.MAVT, node->left->vt.MAVT) < 0) {
        return XoayPhai(node);
    }

    // Trường hợp Right-Right (RR): Node mới thêm ở cây con phải của con phải
    if (balance < -1 && strcmp(newNode->vt.MAVT, node->right->vt.MAVT) > 0) {
        return XoayTrai(node);
    }

    // Trường hợp Left-Right (LR): Node mới thêm ở cây con phải của con trái
    if (balance > 1 && strcmp(newNode->vt.MAVT, node->left->vt.MAVT) > 0) {
        node->left = XoayTrai(node->left);  // Xoay trái con trái
        return XoayPhai(node);               // Xoay phải node hiện tại
    }

    // Trường hợp Right-Left (RL): Node mới thêm ở cây con trái của con phải
    if (balance < -1 && strcmp(newNode->vt.MAVT, node->right->vt.MAVT) < 0) {
        node->right = XoayPhai(node->right); // Xoay phải con phải
        return XoayTrai(node);                // Xoay trái node hiện tại
    }

    // Node vẫn cân bằng -> trả về node không đổi
    return node;
}

// Thêm vật tư mới (giao diện cho người dùng)
bool ThemVatTu(treeVT &root, const char* maVT, const char* tenVT, const char* dvt, int soLuongTon) {
    // Kiểm tra mã vật tư đã tồn tại chưa
    if (KiemTraTrungMaVT(root, maVT)) {
        return false;                // Mã đã tồn tại, không thêm
    }
    
    // Tạo node mới và thêm vào cây
    treeVT newNode = TaoNodeVatTu(maVT, tenVT, dvt, soLuongTon);
    root = ThemNodeAVL(root, newNode);
    return true;
}

// ===================== HÀM TÌM KIẾM =====================

// Tìm kiếm vật tư theo mã (sử dụng tính chất BST)
treeVT TimKiemVatTu(treeVT root, const char* maVT) {
    if (root == NULL) return NULL;   // Không tìm thấy
    
    int cmp = strcmp(maVT, root->vt.MAVT);
    
    if (cmp == 0) {
        return root;                 // Tìm thấy
    }
    else if (cmp < 0) {
        return TimKiemVatTu(root->left, maVT);   // Tìm bên trái
    }
    else {
        return TimKiemVatTu(root->right, maVT);  // Tìm bên phải
    }
}

// Đếm số lượng node trong cây AVL
int DemSoNodeAVL(treeVT root) {
    if (root == NULL) return 0;
    return 1 + DemSoNodeAVL(root->left) + DemSoNodeAVL(root->right);
}

// Chuyển cây AVL thành mảng (duyệt trung tự - InOrder)
void ChuyenAVLThanhMang(treeVT root, treeVT* arr, int& index) {
    if (root == NULL) return;
    
    ChuyenAVLThanhMang(root->left, arr, index);
    arr[index++] = root;
    ChuyenAVLThanhMang(root->right, arr, index);
}

// Kiểm tra mã vật tư có trùng không
bool KiemTraTrungMaVT(treeVT root, const char* maVT) {
    return (TimKiemVatTu(root, maVT) != NULL);
}

// Hàm hỗ trợ tìm kiếm vật tư theo tên (duyệt toàn bộ cây)
void TimVatTuTheoTenHelper(treeVT root, const char* tenTimKiem, treeVT* ketQua, int &soKetQua) {
    if (root == NULL) return;
    
    // Kiểm tra tên có chứa chuỗi tìm kiếm không (không phân biệt hoa thường)
    char tenVTLower[100], tenTimKiemLower[100];
    strcpy(tenVTLower, root->vt.TENVT);
    strcpy(tenTimKiemLower, tenTimKiem);
    
    // Chuyển thành chữ thường để so sánh
    for (int i = 0; tenVTLower[i]; i++) {
        if (tenVTLower[i] >= 'A' && tenVTLower[i] <= 'Z')
            tenVTLower[i] = tenVTLower[i] - 'A' + 'a';
    }
    for (int i = 0; tenTimKiemLower[i]; i++) {
        if (tenTimKiemLower[i] >= 'A' && tenTimKiemLower[i] <= 'Z')
            tenTimKiemLower[i] = tenTimKiemLower[i] - 'A' + 'a';
    }
    
    if (strstr(tenVTLower, tenTimKiemLower) != NULL) {
        ketQua[soKetQua++] = root;
    }
    
    TimVatTuTheoTenHelper(root->left, tenTimKiem, ketQua, soKetQua);
    TimVatTuTheoTenHelper(root->right, tenTimKiem, ketQua, soKetQua);
}

// Tìm kiếm vật tư theo tên (hoặc một phần tên)
void TimVatTuTheoTen(treeVT root, const char* tenTimKiem, treeVT* ketQua, int &soKetQua) {
    soKetQua = 0;
    TimVatTuTheoTenHelper(root, tenTimKiem, ketQua, soKetQua);
}

// Tìm node có giá trị nhỏ nhất (đi về bên trái nhất)
treeVT TimNodeNhoNhat(treeVT node) {
    treeVT current = node;
    while (current->left != NULL) {
        current = current->left;
    }
    return current;
}

// ===================== HÀM XÓA NODE =====================

// Xóa node khỏi cây AVL theo mã vật tư
treeVT XoaNodeAVL(treeVT root, const char* maVT) {
    // Bước 1: Thực hiện xóa BST thông thường
    if (root == NULL) return root;   // Không tìm thấy node cần xóa

    int cmp = strcmp(maVT, root->vt.MAVT);
    
    if (cmp < 0) {
        // Mã cần xóa nhỏ hơn -> đi sang trái
        root->left = XoaNodeAVL(root->left, maVT);
    }
    else if (cmp > 0) {
        // Mã cần xóa lớn hơn -> đi sang phải
        root->right = XoaNodeAVL(root->right, maVT);
    }
    else {
        // Đây là node cần xóa
        
        // Trường hợp 1: Node có 1 con hoặc không có con
        if (root->left == NULL || root->right == NULL) {
            treeVT temp = root->left ? root->left : root->right;

            if (temp == NULL) {
                // Không có con -> xóa luôn
                temp = root;
                root = NULL;
            }
            else {
                // Có 1 con -> copy dữ liệu con lên
                *root = *temp;
            }
            delete temp;
        }
        else {
            // Trường hợp 2: Node có 2 con
            // Tìm node nhỏ nhất ở cây con phải (successor)
            treeVT temp = TimNodeNhoNhat(root->right);

            // Copy dữ liệu của successor vào node hiện tại
            strcpy(root->vt.MAVT, temp->vt.MAVT);
            strcpy(root->vt.TENVT, temp->vt.TENVT);
            strcpy(root->vt.DVT, temp->vt.DVT);
            root->vt.SoLuongTon = temp->vt.SoLuongTon;

            // Xóa successor ở cây con phải
            root->right = XoaNodeAVL(root->right, temp->vt.MAVT);
        }
    }

    // Nếu cây chỉ có 1 node thì trả về
    if (root == NULL) return root;

    // Bước 2: Cập nhật chiều cao
    root->vt.height = 1 + Max(LayChieuCao(root->left), LayChieuCao(root->right));

    // Bước 3: Lấy hệ số cân bằng
    int balance = LayHeSoCanBang(root);

    // Bước 4: Xử lý 4 trường hợp mất cân bằng

    // Left-Left
    if (balance > 1 && LayHeSoCanBang(root->left) >= 0) {
        return XoayPhai(root);
    }

    // Left-Right
    if (balance > 1 && LayHeSoCanBang(root->left) < 0) {
        root->left = XoayTrai(root->left);
        return XoayPhai(root);
    }

    // Right-Right
    if (balance < -1 && LayHeSoCanBang(root->right) <= 0) {
        return XoayTrai(root);
    }

    // Right-Left
    if (balance < -1 && LayHeSoCanBang(root->right) > 0) {
        root->right = XoayPhai(root->right);
        return XoayTrai(root);
    }

    return root;
}

// Xóa vật tư (giao diện cho người dùng)
bool XoaVatTu(treeVT &root, const char* maVT) {
    if (!KiemTraTrungMaVT(root, maVT)) {
        return false;                // Không tìm thấy để xóa
    }
    root = XoaNodeAVL(root, maVT);
    return true;
}

// ===================== HÀM HIỆU CHỈNH =====================

// Hiệu chỉnh thông tin vật tư (không được sửa số lượng tồn)
bool HieuChinhVatTu(treeVT root, const char* maVT, const char* tenMoi, const char* dvtMoi) {
    treeVT vt = TimKiemVatTu(root, maVT);
    if (vt == NULL) return false;    // Không tìm thấy vật tư
    
    // Cập nhật thông tin mới (nếu không rỗng)
    if (strlen(tenMoi) > 0) {
        strcpy(vt->vt.TENVT, tenMoi);
    }
    if (strlen(dvtMoi) > 0) {
        strcpy(vt->vt.DVT, dvtMoi);
    }
    return true;
}

// Cập nhật số lượng tồn khi lập hóa đơn
bool CapNhatSoLuongTon(treeVT root, const char* maVT, int soLuong, char loai) {
    treeVT vt = TimKiemVatTu(root, maVT);
    if (vt == NULL) return false;    // Không tìm thấy vật tư
    
    // Xử lý theo loại hóa đơn
    if (loai == 'N' || loai == 'n') {
        // Nhập: tăng số lượng tồn
        vt->vt.SoLuongTon += soLuong;
    } 
    else if (loai == 'X' || loai == 'x') {
        // Xuất: kiểm tra đủ hàng không
        if (vt->vt.SoLuongTon < soLuong) {
            return false;            // Không đủ hàng để xuất
        }
        vt->vt.SoLuongTon -= soLuong;
    }
    
    return true;
}

// ===================== HÀM SINH MÃ TỰ ĐỘNG =====================

// Lấy số từ mã vật tư (VD: "VT0023" -> 23)
int LaySoTuMaVT(const char* maVT) {
    if (strlen(maVT) <= 2) return 0;
    return atoi(maVT + 2);  // Bỏ qua "VT"
}

// Tìm mã vật tư lớn nhất trong cây (đệ quy)
void TimMaVTLonNhat(treeVT root, int &maxSo) {
    if (root == NULL) return;
    
    int so = LaySoTuMaVT(root->vt.MAVT);
    if (so > maxSo) {
        maxSo = so;
    }
    
    TimMaVTLonNhat(root->left, maxSo);
    TimMaVTLonNhat(root->right, maxSo);
}

// Sinh mã vật tư tiếp theo (VT0001, VT0002, ...)
void SinhMaVTTiepTheo(treeVT root, char* maVT) {
    int maxSo = 0;
    
    // Tìm số lớn nhất trong cây
    TimMaVTLonNhat(root, maxSo);
    
    // Sinh mã tiếp theo với định dạng VT + 4 số
    sprintf(maVT, "VT%04d", maxSo + 1);
}

// ===================== HÀM XUẤT DANH SÁCH =====================

// Đếm số lượng node trong cây
int DemSoLuongVatTu(treeVT root) {
    if (root == NULL) return 0;
    return 1 + DemSoLuongVatTu(root->left) + DemSoLuongVatTu(root->right);
}

// Duyệt cây InOrder và lưu vào mảng
void DuyetInOrder(treeVT root, treeVT* arr, int &index) {
    if (root == NULL) return;
    
    DuyetInOrder(root->left, arr, index);    // Duyệt trái
    arr[index++] = root;                      // Lưu node hiện tại
    DuyetInOrder(root->right, arr, index);   // Duyệt phải
}

// So sánh 2 chuỗi không phân biệt hoa thường (dùng cho sắp xếp theo tên)
int SoSanhChuoi(const char* s1, const char* s2) {
    return _stricmp(s1, s2);         // Hàm so sánh không phân biệt hoa thường
}

// Sắp xếp mảng vật tư theo tên tăng dần (Bubble Sort)
void SapXepTheoTen(treeVT* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (SoSanhChuoi(arr[j]->vt.TENVT, arr[j+1]->vt.TENVT) > 0) {
                // Hoán đổi con trỏ
                treeVT temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

// Xuất thông tin 1 vật tư theo dạng bảng
void XuatMotVatTu(treeVT vt) {
    if (vt == NULL) return;
    
    cout << "| " << left << setw(10) << vt->vt.MAVT;
    cout << " | " << setw(30) << vt->vt.TENVT;
    cout << " | " << setw(10) << vt->vt.DVT;
    cout << " | " << right << setw(12) << fixed << setprecision(2) << vt->vt.SoLuongTon;
    cout << " |" << endl;
}

// Xuất danh sách vật tư theo thứ tự tên tăng dần
void XuatDanhSachVatTu(treeVT root) {
    int n = DemSoLuongVatTu(root);
    
    if (n == 0) {
        cout << "\n  Danh sach vat tu trong!" << endl;
        return;
    }
    
    // Tạo mảng con trỏ để lưu các node
    treeVT* arr = new treeVT[n];
    int index = 0;
    
    // Duyệt cây và lưu vào mảng
    DuyetInOrder(root, arr, index);
    
    // Sắp xếp theo tên tăng dần
    SapXepTheoTen(arr, n);
    
    // In header bảng
    cout << "\n  +" << string(12, '-') << "+" << string(32, '-') << "+" 
         << string(12, '-') << "+" << string(14, '-') << "+" << endl;
    cout << " | " << left << setw(16) << "Ma VT" 
         << " | " << setw(33) << "Ten vat tu"
         << " | " << setw(13) << "DVT"
         << " | " << setw(10) << "SL Ton" << " |" << endl;
    cout << "  +" << string(12, '-') << "+" << string(32, '-') << "+" 
         << string(12, '-') << "+" << string(14, '-') << "+" << endl;
    
    // In từng vật tư
    for (int i = 0; i < n; i++) {
        cout << "  ";
        XuatMotVatTu(arr[i]);
    }
    
    cout << "  +" << string(12, '-') << "+" << string(32, '-') << "+" 
         << string(12, '-') << "+" << string(14, '-') << "+" << endl;
    cout << "  Tong cong: " << n << " vat tu" << endl;
    
    delete[] arr;                    // Giải phóng mảng tạm
}

// ===================== HÀM HỦY CÂY =====================

// Giải phóng bộ nhớ toàn bộ cây (duyệt PostOrder)
void GiaiPhongCayAVL(treeVT &root) {
    if (root == NULL) return;
    
    GiaiPhongCayAVL(root->left);           // Hủy cây con trái
    GiaiPhongCayAVL(root->right);          // Hủy cây con phải
    delete root;                      // Xóa node hiện tại
    root = NULL;
}

// ===================== HÀM NHẬP TỪ BÀN PHÍM =====================

// Hàm đọc chuỗi có khoảng trắng
void DocChuoi(char* s, int maxLen) {
    cin.ignore();
    cin.getline(s, maxLen);
}

// ===================== HÀM HIỂN THỊ TRONG BẢNG =====================

// Vẽ các đường kẻ dọc CỐ ĐỊNH từ header xuống cuối bảng
void VeDuongDocVatTu() {
    // Vị trí các đường dọc: STT(6) | Ma VT(10) | Ten VT(35) | DVT(8) | SL Ton(14) = tổng 73
    int viTriCot[] = {7, 18, 54, 63};
    for (int c = 0; c < 4; c++) {
        for (int y = BANG_DS_Y + 1; y < BANG_DS_Y + BANG_DS_H ; y++) {
            gotoxy(BANG_DS_X + viTriCot[c], y);
            cout << "|";
        }
    }
}

// Hiển thị header bảng vật tư trong vùng danh sách
void HienHeaderBangVatTu() {
    // Vẽ đường kẻ dọc CỐ ĐỊNH trước
    VeDuongDocVatTu();
    
    // Hiển thị tiêu đề các cột (sau đường kẻ)
    gotoxy(BANG_DS_X + 2, BANG_DS_Y + 2);
    SetColor(MAU_XANH_NHAT_SANG);
    cout << left << setw(5) << "STT";
    gotoxy(BANG_DS_X + 8, BANG_DS_Y + 2);
    cout << left << setw(9) << "Ma VT";
    gotoxy(BANG_DS_X + 19, BANG_DS_Y + 2);
    cout << left << setw(34) << "Ten vat tu";
    gotoxy(BANG_DS_X + 55, BANG_DS_Y + 2);
    cout << left << setw(7) << "DVT";
    gotoxy(BANG_DS_X + 64, BANG_DS_Y + 2);
    cout << right << setw(10) << "SL Ton";
    SetColor(MAU_TRANG);
    
    // Vẽ đường kẻ ngang dưới header
    gotoxy(BANG_DS_X + 1, BANG_DS_Y + 3);
    for (int i = 0; i < BANG_DS_W - 2; i++) cout << "-";
}

// Hiển thị 1 dòng vật tư trong bảng
void HienDongVatTu(treeVT vt, int stt, int y, bool highlight) {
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
    cout << left << setw(9) << vt->vt.MAVT;
    gotoxy(BANG_DS_X + 19, y);
    cout << left << setw(34) << vt->vt.TENVT;
    gotoxy(BANG_DS_X + 55, y);
    cout << left << setw(7) << vt->vt.DVT;
    gotoxy(BANG_DS_X + 64, y);
    cout << right << setw(10) << vt->vt.SoLuongTon;
    
    if (highlight) {
        SetBGColor(MAU_DEN);
        SetColor(MAU_TRANG);
    }
}

// Hiển thị danh sách vật tư theo trang
void HienDanhSachVatTuTheoTrang(treeVT* arr, int n, PhanTrang &pt, int viTriChon) {
    // Xóa vùng danh sách (trừ header)
    for (int i = 4; i < BANG_DS_H - 1; i++) {
        gotoxy(BANG_DS_X + 1, BANG_DS_Y + i);
        for (int j = 0; j < BANG_DS_W - 2; j++) cout << " ";
    }
    
    if (n == 0) {
        gotoxy(BANG_DS_X + 5, BANG_DS_Y + 8);
        SetColor(MAU_XAM);
        cout << "Danh sach vat tu trong!";
        SetColor(MAU_TRANG);
        return;
    }
    
    int batDau = LayViTriBatDau(pt);
    int ketThuc = LayViTriKetThuc(pt);
    
    int y = BANG_DS_Y + 4;
    for (int i = batDau; i <= ketThuc && i < n; i++) {
        bool highlight = (i == viTriChon);
        HienDongVatTu(arr[i], i + 1, y, highlight);
        y++;
    }
    
    // Vẽ lại đường kẻ dọc CỐ ĐỊNH sau khi cập nhật dữ liệu
    VeDuongDocVatTu();
    
    // Hiển thị thông tin trang (nằm ngoài bảng, phía trên phím nóng)
    HienThiThongTinTrang(pt, BANG_DS_X + BANG_DS_W - 20, 30);
}

// Form nhập vật tư mới trong bảng nhập liệu
bool FormNhapVatTuMoi(treeVT &root) {
    XoaVungNhapLieu();
    VeBangNhapLieu("THEM VAT TU MOI");
    
    // Hiển thị hướng dẫn nhập liệu
    VeBangHuongDan(HUONGDAN_NHAP_VT, SO_DONG_HD_VT);
    
    char maVT[MAX_MAVT], tenVT[MAX_TEN], dvt[MAX_DVT];
    float soLuongTon;
    
    int x = BANG_NHAP_X + 2;
    int y = BANG_NHAP_Y + 2;
    
    // Tự động sinh mã vật tư
    SinhMaVTTiepTheo(root, maVT);
    
    // Hiển thị mã vật tư (tự động)
    gotoxy(x, y);
    SetColor(MAU_XANH_LA_SANG);
    cout << "Ma VT: " << maVT << " (tu dong)";
    SetColor(MAU_TRANG);
    
    // Nhập tên vật tư - bắt buộc phải nhập, HỖ TRỢ TIẾNG VIỆT CÓ DẤU
    while (true) {
        NhapChuoiUTF8(x, y + 2, tenVT, MAX_TEN - 1, "Ten VT:");
        
        if (strlen(tenVT) == 0) {
            HienThiLoi("Ten vat tu khong duoc de trong!");
            gotoxy(x + strlen("Ten VT:") + 1, y + 2);
            SetBGColor(MAU_XAM);
            for (int i = 0; i < MAX_TEN - 1; i++) cout << " ";
            SetBGColor(MAU_DEN);
            continue;
        }
        if (strlen(tenVT) < 2) {
            HienThiLoi("Ten vat tu phai co it nhat 2 ky tu!");
            gotoxy(x + strlen("Ten VT:") + 1, y + 2);
            SetBGColor(MAU_XAM);
            for (int i = 0; i < MAX_TEN - 1; i++) cout << " ";
            SetBGColor(MAU_DEN);
            continue;
        }
        break;
    }
    
    // Nhập đơn vị tính - bắt buộc phải nhập, HỖ TRỢ TIẾNG VIỆT
    while (true) {
        NhapChuoiUTF8(x, y + 4, dvt, MAX_DVT - 1, "DVT:");
        
        if (strlen(dvt) == 0) {
            HienThiLoi("Don vi tinh khong duoc de trong!");
            gotoxy(x + strlen("DVT:") + 1, y + 4);
            SetBGColor(MAU_XAM);
            for (int i = 0; i < MAX_DVT - 1; i++) cout << " ";
            SetBGColor(MAU_DEN);
            continue;
        }
        break;
    }
    
    // Nhập số lượng tồn - bắt buộc phải nhập số hợp lệ
    char slBuffer[10];
    while (true) {
        NhapChuoiTrongBang(x, y + 6, slBuffer, 6, "SL Ton:");
        
        if (strlen(slBuffer) == 0) {
            HienThiLoi("So luong ton khong duoc de trong!");
            gotoxy(x + strlen("SL Ton:") + 1, y + 6);
            SetBGColor(MAU_XAM);
            for (int i = 0; i < 6; i++) cout << " ";
            SetBGColor(MAU_DEN);
            continue;
        }
        
        // Kiểm tra chỉ chứa số
        if (!ChiChuaSo(slBuffer)) {
            HienThiLoi("GUIDES: So luong ton chi duoc nhap so!");
            gotoxy(x + strlen("SL Ton:") + 1, y + 6);
            SetBGColor(MAU_XAM);
            for (int i = 0; i < 6; i++) cout << " ";
            SetBGColor(MAU_DEN);
            continue;
        }
        
        soLuongTon = (float)atof(slBuffer);
        
        if (soLuongTon < 0) {
            HienThiLoi("GUIDES: So luong ton khong duoc am!");
            gotoxy(x + strlen("SL Ton:") + 1, y + 6);
            SetBGColor(MAU_XAM);
            for (int i = 0; i < 6; i++) cout << " ";
            SetBGColor(MAU_DEN);
            continue;
        }
        if (soLuongTon > 99999) {
            HienThiLoi("GUIDES: So luong ton toi da 99999!");
            gotoxy(x + strlen("SL Ton:") + 1, y + 6);
            SetBGColor(MAU_XAM);
            for (int i = 0; i < 6; i++) cout << " ";
            SetBGColor(MAU_DEN);
            continue;
        }
        
        break; // Nhập đúng, thoát vòng lặp
    }
    
    // Thêm vào cây
    if (ThemVatTu(root, maVT, tenVT, dvt, soLuongTon)) {
        // Lưu vào undo stack nếu có (thông qua con trỏ toàn cục)
        HienThiThanhCong("Them vat tu thanh cong!");
        return true;
    }
    else {
        HienThiLoi("Khong the them vat tu!");
        return false;
    }
}

// Hàm thực hiện UNDO cho vật tư
bool ThucHienUndoVatTu(treeVT &root, UndoStack<VATTU>& undoStack) {
    if (undoStack.Rong()) {
        HienThiLoi("Khong co thao tac nao de Undo!");
        return false;
    }
    
    UndoAction<VATTU> hanhDong;
    if (!undoStack.LayHanhDong(hanhDong)) {
        return false;
    }
    
    switch (hanhDong.loaiHanhDong) {
        case HANH_DONG_THEM: {
            // Undo THÊM = XÓA vật tư vừa thêm
            if (XoaVatTu(root, hanhDong.duLieuMoi.MAVT)) {
                HienThiThanhCong("Undo: Da xoa vat tu vua them!");
                return true;
            }
            break;
        }
        case HANH_DONG_XOA: {
            // Undo XÓA = THÊM lại vật tư đã xóa
            if (ThemVatTu(root, hanhDong.duLieuCu.MAVT, 
                         hanhDong.duLieuCu.TENVT, 
                         hanhDong.duLieuCu.DVT, 
                         hanhDong.duLieuCu.SoLuongTon)) {
                HienThiThanhCong("Undo: Da them lai vat tu da xoa!");
                return true;
            }
            break;
        }
        case HANH_DONG_SUA: {
            // Undo SỬA = Khôi phục thông tin cũ
            treeVT vt = TimKiemVatTu(root, hanhDong.duLieuCu.MAVT);
            if (vt != NULL) {
                strcpy(vt->vt.TENVT, hanhDong.duLieuCu.TENVT);
                strcpy(vt->vt.DVT, hanhDong.duLieuCu.DVT);
                vt->vt.SoLuongTon = hanhDong.duLieuCu.SoLuongTon;
                HienThiThanhCong("Undo: Da phuc hoi thong tin cu!");
                return true;
            }
            break;
        }
    }
    
    HienThiLoi("Khong the thuc hien Undo!");
    return false;
}

// Form hiệu chỉnh vật tư
bool FormHieuChinhVatTu(treeVT root, treeVT vt) {
    if (vt == NULL) {
        HienThiLoi("Chua chon vat tu!");
        return false;
    }
    
    XoaVungNhapLieu();
    VeBangNhapLieu("HIEU CHINH VAT TU");
    
    char tenMoi[MAX_TEN], dvtMoi[MAX_DVT];
    
    int x = BANG_NHAP_X + 2;
    int y = BANG_NHAP_Y + 2;
    
    // Hiển thị mã vật tư (không sửa được)
    gotoxy(x, y);
    SetColor(MAU_XAM);
    cout << "Ma VT: " << vt->vt.MAVT << " (khong doi)";
    SetColor(MAU_TRANG);
    
    // Hiển thị tên hiện tại
    gotoxy(x, y + 1);
    SetColor(MAU_XAM);
    cout << "Ten hien tai: " << vt->vt.TENVT;
    SetColor(MAU_TRANG);
    
    // Nhập tên mới - validate không rỗng, tối thiểu 2 ký tự
    while (true) {
        NhapChuoiUTF8(x, y + 3, tenMoi, MAX_TEN - 1, "Ten moi:");
        
        if (strlen(tenMoi) == 0) {
            HienThiLoi("Ten vat tu khong duoc rong!");
            gotoxy(x + strlen("Ten moi:") + 1, y + 3);
            SetBGColor(MAU_XAM);
            for (int i = 0; i < MAX_TEN - 1; i++) cout << " ";
            SetBGColor(MAU_DEN);
            continue;
        }
        
        if (strlen(tenMoi) < 2) {
            HienThiLoi("Ten vat tu phai co it nhat 2 ky tu!");
            gotoxy(x + strlen("Ten moi:") + 1, y + 3);
            SetBGColor(MAU_XAM);
            for (int i = 0; i < MAX_TEN - 1; i++) cout << " ";
            SetBGColor(MAU_DEN);
            continue;
        }
        
        break;
    }
    
    // Nhập DVT mới - validate không rỗng
    while (true) {
        NhapChuoiUTF8(x, y + 5, dvtMoi, MAX_DVT - 1, "DVT moi:");
        
        if (strlen(dvtMoi) == 0) {
            HienThiLoi("Don vi tinh khong duoc rong!");
            gotoxy(x + strlen("DVT moi:") + 1, y + 5);
            SetBGColor(MAU_XAM);
            for (int i = 0; i < MAX_DVT - 1; i++) cout << " ";
            SetBGColor(MAU_DEN);
            continue;
        }
        
        break;
    }
    
    // Cập nhật thông tin
    if (HieuChinhVatTu(root, vt->vt.MAVT, tenMoi, dvtMoi)) {
        HienThiThanhCong("Hieu chinh thanh cong!");
        return true;
    }
    else {
        HienThiLoi("Khong the hieu chinh!");
        return false;
    }
}

// Form xóa vật tư
bool FormXoaVatTu(treeVT &root, treeVT vt) {
    if (vt == NULL) {
        HienThiLoi("Chua chon vat tu!");
        return false;
    }
    
    XoaVungNhapLieu();
    VeBangNhapLieu("XOA VAT TU");
    
    int x = BANG_NHAP_X + 2;
    int y = BANG_NHAP_Y + 2;
    
    // Hiển thị thông tin vật tư sẽ xóa
    gotoxy(x, y);
    cout << "Ma VT: " << vt->vt.MAVT;
    gotoxy(x, y + 1);
    cout << "Ten: " << vt->vt.TENVT;
    gotoxy(x, y + 2);
    cout << "SL Ton: " << vt->vt.SoLuongTon;
    
    gotoxy(x, y + 4);
    SetColor(MAU_DO_SANG);
    cout << "Xac nhan xoa? (Y/N): ";
    SetColor(MAU_TRANG);
    
    HienConTro();
    char c = _getch();
    AnConTro();
    
    if (c == 'y' || c == 'Y') {
        char maVT[MAX_MAVT];
        strcpy(maVT, vt->vt.MAVT);
        
        if (XoaVatTu(root, maVT)) {
            HienThiThanhCong("Xoa vat tu thanh cong!");
            return true;
        }
        else {
            HienThiLoi("Khong the xoa vat tu!");
            return false;
        }
    }
    else {
        HienThiThongBao("Da huy xoa.", MAU_VANG);
        return false;
    }
}

// Nhập thông tin vật tư mới từ bàn phím (phiên bản cũ - giữ lại để tương thích)
void NhapVatTuMoi(treeVT &root) {
    char maVT[MAX_MAVT], tenVT[MAX_TEN], dvt[MAX_DVT];
    float soLuongTon;
    
    cout << "\n  === NHAP VAT TU MOI ===" << endl;
    
    // Nhập mã vật tư
    do {
        cout << "  Nhap ma vat tu (toi da 10 ky tu): ";
        cin.ignore();
        cin.getline(maVT, MAX_MAVT);
        
        // Xóa khoảng trắng thừa và chuyển hoa
        ChuanHoaChuoi(maVT);
        
        if (strlen(maVT) == 0) {
            cout << "  [Loi] Ma vat tu khong duoc rong!" << endl;
        }
        else if (KiemTraTrungMaVT(root, maVT)) {
            cout << "  [Loi] Ma vat tu da ton tai!" << endl;
        }
        else {
            break;
        }
    } while (true);
    
    // Nhập tên vật tư
    cout << "  Nhap ten vat tu: ";
    DocChuoi(tenVT, MAX_TEN);
    
    // Nhập đơn vị tính
    cout << "  Nhap don vi tinh: ";
    cin.getline(dvt, MAX_DVT);
    
    // Xóa khoảng trắng thừa và chuyển hoa
    ChuanHoaChuoi(dvt);
    
    // Nhập số lượng tồn (chỉ cho phép khi thêm mới)
    cout << "  Nhap so luong ton ban dau: ";
    cin >> soLuongTon;
    
    // Thêm vào cây
    if (ThemVatTu(root, maVT, tenVT, dvt, soLuongTon)) {
        cout << "  [OK] Them vat tu thanh cong!" << endl;
    }
    else {
        cout << "  [Loi] Khong the them vat tu!" << endl;
    }
}

// ===================== HÀM HỖ TRỢ IN CHUỖI UTF-8 VỚI ĐỘ RỘNG CỐ ĐỊNH =====================

// Đếm số ký tự hiển thị của chuỗi UTF-8 (không phải số byte)
int DemKyTuHienThi(const char* str) {
    int count = 0;
    int i = 0;
    while (str[i] != '\0') {
        unsigned char c = (unsigned char)str[i];
        if (c < 0x80) {
            // ASCII 1 byte
            count++;
            i++;
        } else if ((c & 0xE0) == 0xC0) {
            // UTF-8 2 bytes
            count++;
            i += 2;
        } else if ((c & 0xF0) == 0xE0) {
            // UTF-8 3 bytes
            count++;
            i += 3;
        } else if ((c & 0xF8) == 0xF0) {
            // UTF-8 4 bytes
            count++;
            i += 4;
        } else {
            i++;
        }
    }
    return count;
}

// In chuỗi UTF-8 với độ rộng cố định (căn trái)
void InChuoiDoRongCoDinh(const char* str, int doRong) {
    cout << str;
    int soKyTu = DemKyTuHienThi(str);
    // Thêm khoảng trắng để đạt độ rộng cố định
    for (int i = soKyTu; i < doRong; i++) {
        cout << " ";
    }
}

// In số với độ rộng cố định (căn phải)
void InSoDoRongCoDinh(int so, int doRong) {
    char buffer[20];
    sprintf(buffer, "%d", so);
    int len = strlen(buffer);
    // Thêm khoảng trắng phía trước
    for (int i = len; i < doRong; i++) {
        cout << " ";
    }
    cout << so;
}

// ===================== MENU QUẢN LÝ VẬT TƯ VỚI LAYOUT 3 BẢNG =====================

// Hiển thị danh sách vật tư (in danh sách)
void HienDanhSachVTFullScreen(treeVT root) {
    int soVT = DemSoLuongVatTu(root);
    
    treeVT* arrVT = NULL;
    if (soVT > 0) {
        arrVT = new treeVT[soVT];
        int idx = 0;
        DuyetInOrder(root, arrVT, idx);
        // Giữ nguyên thứ tự theo mã (đã sắp xếp khi InOrder)
    }
    
    clrscr();
    
    // Định nghĩa độ rộng các cột cố định
    const int COL_STT = 5;
    const int COL_MAVT = 10;
    const int COL_TENVT = 22;
    const int COL_DVT = 10;
    const int COL_SLTON = 10;
    const int TONG_RONG = COL_STT + COL_MAVT + COL_TENVT + COL_DVT + COL_SLTON + 6;
    
    int startX = 20;
    int startY = 2;
    
    // Vẽ đường viền trên
    gotoxy(startX, startY);
    SetColor(MAU_XANH_NHAT_SANG);
    cout << "+";
    for (int i = 0; i < COL_STT; i++) cout << "-";
    cout << "+";
    for (int i = 0; i < COL_MAVT; i++) cout << "-";
    cout << "+";
    for (int i = 0; i < COL_TENVT; i++) cout << "-";
    cout << "+";
    for (int i = 0; i < COL_DVT; i++) cout << "-";
    cout << "+";
    for (int i = 0; i < COL_SLTON; i++) cout << "-";
    cout << "+";
    
    // Tiêu đề bảng
    gotoxy(startX, startY + 1);
    cout << "|";
    SetColor(MAU_VANG_SANG);
    cout << " " << left << setw(COL_STT - 1) << "STT";
    SetColor(MAU_XANH_NHAT_SANG);
    cout << "|";
    SetColor(MAU_VANG_SANG);
    cout << " " << left << setw(COL_MAVT - 1) << "Ma VT";
    SetColor(MAU_XANH_NHAT_SANG);
    cout << "|";
    SetColor(MAU_VANG_SANG);
    cout << " " << left << setw(COL_TENVT - 1) << "Ten VT";
    SetColor(MAU_XANH_NHAT_SANG);
    cout << "|";
    SetColor(MAU_VANG_SANG);
    cout << " " << left << setw(COL_DVT - 1) << "DVT";
    SetColor(MAU_XANH_NHAT_SANG);
    cout << "|";
    SetColor(MAU_VANG_SANG);
    cout << right << setw(COL_SLTON - 1) << "SL Ton" << " ";
    SetColor(MAU_XANH_NHAT_SANG);
    cout << "|";
    
    // Đường kẻ dưới tiêu đề
    gotoxy(startX, startY + 2);
    cout << "+";
    for (int i = 0; i < COL_STT; i++) cout << "-";
    cout << "+";
    for (int i = 0; i < COL_MAVT; i++) cout << "-";
    cout << "+";
    for (int i = 0; i < COL_TENVT; i++) cout << "-";
    cout << "+";
    for (int i = 0; i < COL_DVT; i++) cout << "-";
    cout << "+";
    for (int i = 0; i < COL_SLTON; i++) cout << "-";
    cout << "+";
    SetColor(MAU_TRANG);
    
    PhanTrang pt;
    KhoiTaoPhanTrang(pt, soVT, 20);
    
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
        for (int i = batDau; i <= ketThuc && i < soVT; i++) {
            gotoxy(startX, y);
            SetColor(MAU_XANH_NHAT_SANG);
            cout << "|";
            SetColor(MAU_TRANG);
            
            // STT (số không có UTF-8, dùng setw bình thường)
            InSoDoRongCoDinh(i + 1, COL_STT - 1);
            cout << " ";
            SetColor(MAU_XANH_NHAT_SANG);
            cout << "|";
            SetColor(MAU_XANH_LA_SANG);
            
            // Mã VT (chỉ có ASCII)
            cout << " ";
            InChuoiDoRongCoDinh(arrVT[i]->vt.MAVT, COL_MAVT - 1);
            SetColor(MAU_XANH_NHAT_SANG);
            cout << "|";
            SetColor(MAU_TRANG);
            
            // Tên VT (có thể có tiếng Việt UTF-8)
            cout << " ";
            InChuoiDoRongCoDinh(arrVT[i]->vt.TENVT, COL_TENVT - 1);
            SetColor(MAU_XANH_NHAT_SANG);
            cout << "|";
            SetColor(MAU_TRANG);
            
            // DVT (có thể có tiếng Việt UTF-8)
            cout << " ";
            InChuoiDoRongCoDinh(arrVT[i]->vt.DVT, COL_DVT - 1);
            SetColor(MAU_XANH_NHAT_SANG);
            cout << "|";
            SetColor(MAU_VANG_SANG);
            
            // SL Tồn (số)
            InSoDoRongCoDinh(arrVT[i]->vt.SoLuongTon, COL_SLTON - 1);
            cout << " ";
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
        for (int i = 0; i < COL_MAVT; i++) cout << "-";
        cout << "+";
        for (int i = 0; i < COL_TENVT; i++) cout << "-";
        cout << "+";
        for (int i = 0; i < COL_DVT; i++) cout << "-";
        cout << "+";
        for (int i = 0; i < COL_SLTON; i++) cout << "-";
        cout << "+";
        SetColor(MAU_TRANG);
        
        // Thông tin trang
        gotoxy(startX, y + 2);
        SetColor(MAU_XANH_NHAT_SANG);
        cout << "Trang " << pt.trangHienTai << "/" << pt.tongTrang 
             << " | Tong: " << soVT << " vat tu";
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
    
    if (arrVT != NULL) delete[] arrVT;
}

// Menu quản lý vật tư - phiên bản mới với layout 3 bảng
void MenuQuanLyVatTu(treeVT &root) {
    // Hiển thị menu con trước
    clrscr();
    VeKhungCoTieuDe(35, 10, 85, 20, "QUAN LY VAT TU");
    
    const char* menuCon[] = {
        "1. Them / Hieu chinh vat tu",
        "2. In danh sach vat tu     ",
        "3. Quay lai                "
    };
    
    int luaChon = XuLyMenu(40, 13, menuCon, 3);
    
    if (luaChon == 1) {
        // In danh sách vật tư
        HienDanhSachVTFullScreen(root);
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
        "F1: Them vat tu",
        "F2: Sua vat tu",
        "F3: Xoa vat tu",
        "Ctrl+Z: Undo",
        "F5/F6: Chuyen trang",
        "ESC: Thoat"
    };
    int soDongHD = 7;
    
    // Khởi tạo Undo Stack cho session này
    UndoStack<VATTU> undoVatTu;
    
    // Khởi tạo phân trang
    PhanTrang pt;
    int soVT = DemSoLuongVatTu(root);
    KhoiTaoPhanTrang(pt, soVT, SO_DONG_MOT_TRANG);
    
    // Tạo mảng con trỏ để lưu danh sách vật tư đã sắp xếp
    treeVT* arrVT = NULL;
    int viTriChon = 0;
    
    // Khởi tạo mảng ban đầu
    if (soVT > 0) {
        arrVT = new treeVT[soVT];
        int idx = 0;
        DuyetInOrder(root, arrVT, idx);
        SapXepTheoTen(arrVT, soVT);
    }
    
    bool canVeLai = true;
    bool thoat = false;
    
    while (!thoat) {
        if (canVeLai) {
            // Vẽ layout chính
            VeLayoutChinh("QUAN LY VAT TU");
            
            // Vẽ bảng danh sách
            VeBangDanhSach("DANH SACH VAT TU");
            HienHeaderBangVatTu();
            HienDanhSachVatTuTheoTrang(arrVT, soVT, pt, viTriChon);
            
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
                        // Kiểm tra có cần chuyển trang không
                        int batDau = LayViTriBatDau(pt);
                        if (viTriChon < batDau) {
                            TrangTruoc(pt);
                            canVeLai = true;
                        } else {
                            HienDanhSachVatTuTheoTrang(arrVT, soVT, pt, viTriChon);
                        }
                    }
                    break;
                    
                case PHIM_XUONG: // Mũi tên xuống
                    if (viTriChon < soVT - 1) {
                        viTriChon++;
                        // Kiểm tra có cần chuyển trang không
                        int ketThuc = LayViTriKetThuc(pt);
                        if (viTriChon > ketThuc) {
                            TrangSau(pt);
                            canVeLai = true;
                        } else {
                            HienDanhSachVatTuTheoTrang(arrVT, soVT, pt, viTriChon);
                        }
                    }
                    break;
                    
                case PHIM_F1: { // Thêm vật tư
                    // Lưu số lượng vật tư trước để biết mã vật tư mới
                    int soVTTruoc = DemSoNodeAVL(root);
                    
                    if (FormNhapVatTuMoi(root)) {
                        // Tìm vật tư vừa thêm (là vật tư cuối cùng theo mã)
                        int soVTSau = DemSoNodeAVL(root);
                        if (soVTSau > soVTTruoc) {
                            // Tìm vật tư có mã lớn nhất (vừa thêm)
                            treeVT* arrTam = new treeVT[soVTSau];
                            int idx = 0;
                            ChuyenAVLThanhMang(root, arrTam, idx);
                            
                            // Vật tư cuối trong mảng là vật tư mới
                            treeVT vtMoi = arrTam[soVTSau - 1];
                            
                            // Lưu vào undo stack
                            undoVatTu.LuuThemMoi(SaoChepVatTu(vtMoi->vt));
                            
                            delete[] arrTam;
                        }
                        
                        // Cập nhật mảng vật tư
                        if (arrVT != NULL) {
                            delete[] arrVT;
                            arrVT = NULL;
                        }
                        soVT = DemSoNodeAVL(root);
                        if (soVT > 0) {
                            arrVT = new treeVT[soVT];
                            int idx = 0;
                            ChuyenAVLThanhMang(root, arrVT, idx);
                            KhoiTaoPhanTrang(pt, soVT);
                            viTriChon = LayViTriBatDau(pt);
                        }
                    }
                    canVeLai = true;
                    break;
                }
                    
                case PHIM_F2: { // Sửa vật tư
                    if (soVT > 0 && arrVT != NULL) {
                        // Lưu thông tin cũ trước khi sửa
                        VATTU vtCu = SaoChepVatTu(arrVT[viTriChon]->vt);
                        
                        if (FormHieuChinhVatTu(root, arrVT[viTriChon])) {
                            // Lưu thông tin mới sau khi sửa
                            VATTU vtMoi = SaoChepVatTu(arrVT[viTriChon]->vt);
                            
                            // Lưu vào undo stack
                            undoVatTu.LuuSua(vtCu, vtMoi);
                            
                            // Cập nhật mảng vật tư
                            if (arrVT != NULL) {
                                delete[] arrVT;
                                arrVT = NULL;
                            }
                            soVT = DemSoNodeAVL(root);
                            if (soVT > 0) {
                                arrVT = new treeVT[soVT];
                                int idx = 0;
                                ChuyenAVLThanhMang(root, arrVT, idx);
                                KhoiTaoPhanTrang(pt, soVT);
                                viTriChon = LayViTriBatDau(pt);
                            }
                        }
                    } else {
                        HienThiLoi("Chua co vat tu de sua!");
                    }
                    canVeLai = true;
                    break;
                }
                    
                case PHIM_F3: { // Xóa vật tư
                    if (soVT > 0 && arrVT != NULL) {
                        // Lưu thông tin vật tư trước khi xóa
                        VATTU vtBiXoa = SaoChepVatTu(arrVT[viTriChon]->vt);
                        
                        if (FormXoaVatTu(root, arrVT[viTriChon])) {
                            // Lưu vào undo stack
                            undoVatTu.LuuXoa(vtBiXoa);
                            
                            // Cập nhật mảng vật tư
                            if (arrVT != NULL) {
                                delete[] arrVT;
                                arrVT = NULL;
                            }
                            soVT = DemSoNodeAVL(root);
                            if (soVT > 0) {
                                arrVT = new treeVT[soVT];
                                int idx = 0;
                                ChuyenAVLThanhMang(root, arrVT, idx);
                                KhoiTaoPhanTrang(pt, soVT);
                                viTriChon = LayViTriBatDau(pt);
                            }
                        }
                    } else {
                        HienThiLoi("Chua co vat tu de xoa!");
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
            if (ThucHienUndoVatTu(root, undoVatTu)) {
                // Cập nhật mảng vật tư sau khi undo
                if (arrVT != NULL) {
                    delete[] arrVT;
                    arrVT = NULL;
                }
                soVT = DemSoNodeAVL(root);
                if (soVT > 0) {
                    arrVT = new treeVT[soVT];
                    int idx = 0;
                    ChuyenAVLThanhMang(root, arrVT, idx);
                    KhoiTaoPhanTrang(pt, soVT);
                    viTriChon = LayViTriBatDau(pt);
                }
            }
            canVeLai = true;
        }
        else if (key == PHIM_ENTER) { // Enter để xem chi tiết
            if (soVT > 0 && arrVT != NULL) {
                // Hiển thị chi tiết vật tư trong bảng nhập liệu
                XoaVungNhapLieu();
                VeBangNhapLieu("CHI TIET VAT TU");
                
                treeVT vt = arrVT[viTriChon];
                int x = BANG_NHAP_X + 2;
                int y = BANG_NHAP_Y + 2;
                
                gotoxy(x, y);
                cout << "Ma VT: " << vt->vt.MAVT;
                gotoxy(x, y + 1);
                cout << "Ten: " << vt->vt.TENVT;
                gotoxy(x, y + 2);
                cout << "DVT: " << vt->vt.DVT;
                gotoxy(x, y + 3);
                cout << "SL Ton: " << fixed << setprecision(2) << vt->vt.SoLuongTon;
                
                gotoxy(x, y + 5);
                SetColor(MAU_XAM);
                cout << "Nhan phim bat ky...";
                SetColor(MAU_TRANG);
                _getch();
                
                canVeLai = true;
            }
        }
    }
    
    // Giải phóng bộ nhớ
    if (arrVT != NULL) delete[] arrVT;
}

