# 💻 GIẢI THÍCH CODE CHI TIẾT - DÀNH CHO BẢO VỆ

> **Tài liệu này giải thích chi tiết từng dòng code quan trọng trong hệ thống. Dành cho việc chuẩn bị bảo vệ khi thầy xem code.**

**Ngày tạo:** 10/01/2026  
**Mục đích:** Giải thích code chi tiết để trả lời câu hỏi thầy

---

## 📋 MỤC LỤC

1. [Code Vật Tư (Cây AVL)](#1-code-vật-tư---cây-avl)
2. [Code Nhân Viên (Mảng Con Trỏ)](#2-code-nhân-viên---mảng-con-trỏ)
3. [Code Hóa Đơn (Danh Sách Liên Kết)](#3-code-hóa-đơn---danh-sách-liên-kết)
4. [Code UNDO](#4-code-undo)
5. [Câu hỏi có thể gặp](#5-câu-hỏi-có-thể-gặp)

---

## 1. CODE VẬT TƯ - CÂY AVL

### 1.1. Hàm LayChieuCao() và LayHeSoCanBang()

**Vị trí:** VatTu.cpp, dòng 36-46

```cpp
// Lấy chiều cao của node, trả về 0 nếu node NULL
int LayChieuCao(treeVT node) {
    if (node == NULL) return 0;
    return node->vt.height;
}

// Lấy hệ số cân bằng = chiều cao trái - chiều cao phải
int LayHeSoCanBang(treeVT node) {
    if (node == NULL) return 0;
    return LayChieuCao(node->left) - LayChieuCao(node->right);
}
```

**Giải thích:**
- **Dòng 3:** Nếu node NULL → chiều cao = 0 (cây rỗng)
- **Dòng 4:** Trả về chiều cao đã lưu (không tính lại)
- **Dòng 10:** Balance = Left height - Right height
  - > 1: Lệch trái (cần xoay phải)
  - < -1: Lệch phải (cần xoay trái)
  - [-1, 1]: Cân bằng

**Ví dụ:**
```
      [A, h=3]           Balance = 3-1 = 2 ❌ Lệch trái!
     /        \
 [B, h=2]  [C, h=1]
  /
[D, h=1]
```

---

### 1.2. Hàm XoayPhai() - Chi tiết từng bước

**Vị trí:** VatTu.cpp, dòng 60-76

```cpp
treeVT XoayPhai(treeVT y) {
    treeVT x = y->left;              // (1) x là con trái của y
    treeVT T2 = x->right;            // (2) T2 là con phải của x

    // Thực hiện xoay
    x->right = y;                    // (3) y trở thành con phải của x
    y->left = T2;                    // (4) T2 trở thành con trái của y

    // Cập nhật chiều cao (cập nhật y trước vì y bây giờ là con của x)
    y->vt.height = Max(LayChieuCao(y->left), LayChieuCao(y->right)) + 1;  // (5)
    x->vt.height = Max(LayChieuCao(x->left), LayChieuCao(x->right)) + 1;  // (6)

    return x; // (7) x trở thành gốc mới
}
```

**Giải thích từng dòng:**

| Dòng | Code | Giải thích |
|------|------|------------|
| 2 | `treeVT x = y->left;` | Lưu con trái của y (sắp thay đổi) |
| 3 | `treeVT T2 = x->right;` | Lưu con phải của x (sắp di chuyển) |
| 6 | `x->right = y;` | y xuống làm con phải của x |
| 7 | `y->left = T2;` | T2 chuyển sang làm con trái của y |
| 10 | `y->vt.height = ...` | Cập nhật chiều cao y trước (vì y giờ là con) |
| 11 | `x->vt.height = ...` | Cập nhật chiều cao x sau (x là gốc mới) |
| 13 | `return x;` | Trả về gốc mới |

**Minh họa:**
```
TRƯỚC:              SAU:
    y                 x
   / \               / \
  x   C            A   y
 / \                  / \
A   B                B   C
```

---

### 1.3. Hàm ThemNodeAVL() - 4 bước quan trọng

**Vị trí:** VatTu.cpp, dòng 125-193

```cpp
treeVT ThemNodeAVL(treeVT node, treeVT newNode) {
    // ========== BƯỚC 1: Thêm node theo BST ==========
    if (node == NULL) {
        return newNode;              // Vị trí trống, chèn vào đây
    }

    int cmp = strcmp(newNode->vt.MAVT, node->vt.MAVT);
    
    if (cmp < 0) {
        node->left = ThemNodeAVL(node->left, newNode);   // Đi sang trái
    }
    else if (cmp > 0) {
        node->right = ThemNodeAVL(node->right, newNode);  // Đi sang phải
    }
    else {
        return node;                 // Mã trùng, không thêm
    }

    // ========== BƯỚC 2: Cập nhật chiều cao ==========
    node->vt.height = 1 + Max(LayChieuCao(node->left), 
                              LayChieuCao(node->right));

    // ========== BƯỚC 3: Kiểm tra cân bằng ==========
    int balance = LayHeSoCanBang(node);

    // ========== BƯỚC 4: Xử lý 4 trường hợp ==========
    
    // Trường hợp 1: Left-Left (LL)
    if (balance > 1 && strcmp(newNode->vt.MAVT, node->left->vt.MAVT) < 0) {
        return XoayPhai(node);
    }

    // Trường hợp 2: Right-Right (RR)
    if (balance < -1 && strcmp(newNode->vt.MAVT, node->right->vt.MAVT) > 0) {
        return XoayTrai(node);
    }

    // Trường hợp 3: Left-Right (LR)
    if (balance > 1 && strcmp(newNode->vt.MAVT, node->left->vt.MAVT) > 0) {
        node->left = XoayTrai(node->left);   // Xoay trái con trái trước
        return XoayPhai(node);                // Rồi xoay phải node
    }

    // Trường hợp 4: Right-Left (RL)
    if (balance < -1 && strcmp(newNode->vt.MAVT, node->right->vt.MAVT) < 0) {
        node->right = XoayPhai(node->right);  // Xoay phải con phải trước
        return XoayTrai(node);                // Rồi xoay trái node
    }

    return node;  // Trả về node (đã cân bằng)
}
```

**Phân tích 4 trường hợp:**

| Trường hợp | Điều kiện | Xử lý | Ví dụ |
|------------|-----------|-------|-------|
| **LL** | balance > 1, newNode < left | Xoay phải node | Thêm 1, 2, 3 |
| **RR** | balance < -1, newNode > right | Xoay trái node | Thêm 3, 2, 1 |
| **LR** | balance > 1, newNode > left | Xoay trái left → Xoay phải node | Thêm 3, 1, 2 |
| **RL** | balance < -1, newNode < right | Xoay phải right → Xoay trái node | Thêm 1, 3, 2 |

---

### 1.4. Hàm SinhMaVTTiepTheo() - Sinh mã tự động

**Vị trí:** VatTu.cpp, dòng 364-384

```cpp
void SinhMaVTTiepTheo(treeVT root, char* maVT) {
    if (root == NULL) {
        strcpy(maVT, "VT0001");  // Cây rỗng → Mã đầu tiên
        return;
    }
    
    // Tìm node phải nhất (mã lớn nhất)
    treeVT maxNode = root;
    while (maxNode->right != NULL) {
        maxNode = maxNode->right;
    }
    
    // Lấy phần số từ mã
    int soHienTai = atoi(maxNode->vt.MAVT + 2);  // "VT0025" → 25
    
    // Tăng lên 1
    int soMoi = soHienTai + 1;
    
    // Format thành chuỗi VT + 4 chữ số
    sprintf(maVT, "VT%04d", soMoi);  // 26 → "VT0026"
}
```

**Giải thích chi tiết:**

| Bước | Code | Giải thích |
|------|------|------------|
| 1 | `if (root == NULL)` | Cây rỗng → Mã đầu tiên "VT0001" |
| 2 | `while (maxNode->right != NULL)` | Tìm node phải nhất (mã lớn nhất) |
| 3 | `atoi(maxNode->vt.MAVT + 2)` | Lấy số từ mã: "VT0025" → 25 |
| 4 | `soMoi = soHienTai + 1` | Tăng lên 1: 25 + 1 = 26 |
| 5 | `sprintf(maVT, "VT%04d", soMoi)` | Format: 26 → "VT0026" |

**Định dạng sprintf:**
```cpp
sprintf(maVT, "VT%04d", 26);
            //  ││││└─ d: decimal (số nguyên)
            //  │││└── 4: Tổng 4 chữ số
            //  ││└─── 0: Thêm số 0 phía trước
            //  │└──── %: Bắt đầu format
            //  └───── VT: Tiền tố cố định

Kết quả: maVT = "VT0026"
```

---

## 2. CODE NHÂN VIÊN - MẢNG CON TRỎ

### 2.1. Hàm SoSanhNhanVien() - So sánh Tên + Họ

**Vị trí:** NhanVien.cpp, dòng 73-85

```cpp
int SoSanhNhanVien(NHANVIEN* nv1, NHANVIEN* nv2) {
    // So sánh TÊN trước (không phân biệt hoa thường)
    int cmpTen = _stricmp(nv1->TEN, nv2->TEN);
    
    if (cmpTen != 0) {
        return cmpTen;               // Nếu tên khác nhau, trả về kết quả
    }
    
    // Nếu tên bằng nhau, so sánh HỌ
    return _stricmp(nv1->HO, nv2->HO);
}
```

**Giải thích:**
- `_stricmp()`: So sánh chuỗi không phân biệt hoa/thường
- **Logic:**
  1. So sánh TÊN trước
  2. Nếu TÊN khác nhau → Trả về ngay
  3. Nếu TÊN giống nhau → So sánh HỌ

**Ví dụ:**
```cpp
NV1: TEN="AN",   HO="NGUYỄN VĂN"
NV2: TEN="BÍCH", HO="TRẦN THỊ"
NV3: TEN="AN",   HO="LÊ VĂN"

SoSanhNhanVien(NV1, NV2):
  cmpTen = _stricmp("AN", "BÍCH") = -1
  → return -1 (NV1 < NV2)

SoSanhNhanVien(NV1, NV3):
  cmpTen = _stricmp("AN", "AN") = 0
  → So sánh HỌ: _stricmp("NGUYỄN VĂN", "LÊ VĂN") = 1
  → return 1 (NV1 > NV3)

Thứ tự: NV3 (AN, LÊ) < NV1 (AN, NGUYỄN) < NV2 (BÍCH, TRẦN)
```

---

### 2.2. Hàm ChenNhanVienCoThuTu() - Chèn có thứ tự

**Vị trí:** NhanVien.cpp, dòng 124-142

```cpp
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
```

**Minh họa bằng ví dụ:**
```
BƯỚC 1: Tìm vị trí
Mảng: [NV0005] [NV0010] [NV0025] [NULL]
         0        1        2       3
Thêm: NV0015

i=0: NV0015 > NV0005 → Tiếp tục
i=1: NV0015 > NV0010 → Tiếp tục
i=2: NV0015 < NV0025 → viTriChen = 2 ✓

BƯỚC 2: Dịch chuyển (từ cuối lên đầu)
i=3: nodes[3] = nodes[2]
     [NV0005] [NV0010] [NV0025] [NV0025]
i=2: Dừng (i == viTriChen)

BƯỚC 3: Chèn
nodes[2] = NV0015
     [NV0005] [NV0010] [NV0015] [NV0025]
```

**Tại sao dịch từ cuối lên đầu?**
```
SAI (từ đầu xuống):
i=2: nodes[3] = nodes[2] → Sao chép NV0025
i=3: nodes[4] = nodes[3] → Sao chép NV0025 lại ❌ (Lặp!)

ĐÚNG (từ cuối lên):
i=3: nodes[3] = nodes[2] → Sao chép NV0025 ✓
     (Dừng, không lặp)
```

---

### 2.3. Hàm SapXepNhanVien() - Bubble Sort

**Vị trí:** NhanVien.cpp, dòng 189-201

```cpp
void SapXepNhanVien(DS_NHANVIEN &ds) {
    // Sắp xếp nổi bọt (Bubble Sort) theo Tên + Họ
    for (int i = 0; i < ds.n - 1; i++) {
        for (int j = i + 1; j < ds.n; j++) {
            if (SoSanhNhanVien(ds.nodes[i], ds.nodes[j]) > 0) {
                // Hoán đổi con trỏ (chỉ đổi địa chỉ, không đổi dữ liệu)
                NHANVIEN* temp = ds.nodes[i];
                ds.nodes[i] = ds.nodes[j];
                ds.nodes[j] = temp;
            }
        }
    }
}
```

**Minh họa Bubble Sort:**
```
Ban đầu: [BÍCH-TRẦN] [AN-NGUYỄN] [AN-LÊ] [CƯỜNG-PHẠM]
             0            1          2          3

Vòng i=0:
  j=1: [0] > [1] → ĐỔI → [AN-NGUYỄN] [BÍCH-TRẦN] [AN-LÊ] [CƯỜNG-PHẠM]
  j=2: [0] > [2] → ĐỔI → [AN-LÊ] [BÍCH-TRẦN] [AN-NGUYỄN] [CƯỜNG-PHẠM]
  j=3: [0] < [3] → KHÔNG ĐỔI

Vòng i=1:
  j=2: [1] > [2] → ĐỔI → [AN-LÊ] [AN-NGUYỄN] [BÍCH-TRẦN] [CƯỜNG-PHẠM]
  j=3: [1] < [3] → KHÔNG ĐỔI

Vòng i=2:
  j=3: [2] < [3] → KHÔNG ĐỔI

KẾT QUẢ: [AN-LÊ] [AN-NGUYỄN] [BÍCH-TRẦN] [CƯỜNG-PHẠM] ✅
```

**Độ phức tạp:** O(n²) - Chấp nhận được với n ≤ 500

---

## 3. CODE HÓA ĐƠN - DANH SÁCH LIÊN KẾT

### 3.1. Hàm ThemChiTietHD() - Thêm vào cuối

**Vị trí:** HoaDon.cpp, dòng 45-58

```cpp
void ThemChiTietHD(PTRCTHD &head, const char* maVT, float soLuong, 
                   float donGia, float vat) {
    PTRCTHD newNode = TaoChiTietHD(maVT, soLuong, donGia, vat);
    
    if (head == NULL) {
        head = newNode;              // Danh sách rỗng, thêm vào đầu
    }
    else {
        // Tìm node cuối
        PTRCTHD current = head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newNode;     // Thêm vào cuối
    }
}
```

**Minh họa:**
```
TH1: Danh sách rỗng
  Trước:  head = NULL
  Sau:    head ──→ [VT0001] ──→ NULL

TH2: Danh sách có sẵn
  Trước:  head ──→ [VT0001] ──→ [VT0005] ──→ NULL
                      ↑              ↑
                  current        current (cuối)
  
  while (current->next != NULL):
    current = VT0001 → next không NULL → tiếp tục
    current = VT0005 → next = NULL → DỪNG
  
  current->next = newNode:
  Sau:    head ──→ [VT0001] ──→ [VT0005] ──→ [VT0010] ──→ NULL
```

---

### 3.2. Hàm TinhTongTriGiaHD() - Tính tổng hóa đơn

**Vị trí:** HoaDon.cpp, dòng 109-121

```cpp
float TinhTongTriGiaHD(PTRCTHD head) {
    float tongTriGia = 0;
    PTRCTHD current = head;
    
    while (current != NULL) {
        // Trị giá = Số lượng * Đơn giá * (1 + VAT/100)
        float triGia = current->cthd.SoLuong * current->cthd.DonGia 
                     * (1 + current->cthd.VAT / 100);
        tongTriGia += triGia;
        current = current->next;
    }
    
    return tongTriGia;
}
```

**Công thức tính:**
```
Trị giá 1 chi tiết = SL × Đơn giá × (1 + VAT/100)

Ví dụ:
CT1: SL=10, Giá=5,000, VAT=10%
  → 10 × 5,000 × (1 + 10/100)
  = 10 × 5,000 × 1.1
  = 55,000 đồng

CT2: SL=5, Giá=10,000, VAT=5%
  → 5 × 10,000 × 1.05
  = 52,500 đồng

Tổng = 55,000 + 52,500 = 107,500 đồng
```

**Duyệt danh sách liên kết:**
```
head ──→ [CT1] ──→ [CT2] ──→ [CT3] ──→ NULL

Vòng 1: current = CT1
  triGia = 55,000
  tongTriGia = 0 + 55,000 = 55,000
  current = CT2

Vòng 2: current = CT2
  triGia = 52,500
  tongTriGia = 55,000 + 52,500 = 107,500
  current = CT3

Vòng 3: current = CT3
  triGia = 40,000
  tongTriGia = 107,500 + 40,000 = 147,500
  current = NULL → DỪNG

Kết quả: 147,500 đồng
```

---

### 3.3. Hàm SinhSoHDTiepTheo() - Duyệt 2 cấp

**Vị trí:** HoaDon.cpp, dòng 230-254

```cpp
void SinhSoHDTiepTheo(DS_NHANVIEN &dsNV, char* soHD) {
    int maxSo = 0;
    
    // Duyệt tất cả nhân viên
    for (int i = 0; i < dsNV.n; i++) {
        PTRHD hd = dsNV.nodes[i]->dshd;
        
        // Duyệt danh sách hóa đơn của nhân viên
        while (hd != NULL) {
            int soHienTai = atoi(hd->hd.SoHD + 2);  // "HD0025" → 25
            if (soHienTai > maxSo) {
                maxSo = soHienTai;
            }
            hd = hd->next;
        }
    }
    
    // Sinh số hóa đơn tiếp theo
    sprintf(soHD, "HD%04d", maxSo + 1);
}
```

**Cấu trúc dữ liệu:**
```
DS_NHANVIEN
│
├─ nodes[0] (NV0001) ──→ dshd ──→ [HD0001] ──→ [HD0005] ──→ NULL
│
├─ nodes[1] (NV0002) ──→ dshd ──→ [HD0010] ──→ [HD0025] ──→ NULL
│
└─ nodes[2] (NV0005) ──→ dshd ──→ [HD0003] ──→ NULL
```

**Quá trình duyệt:**
```
i=0 (NV0001):
  hd=HD0001 → so=1, maxSo=max(0,1)=1
  hd=HD0005 → so=5, maxSo=max(1,5)=5
  hd=NULL → Dừng

i=1 (NV0002):
  hd=HD0010 → so=10, maxSo=max(5,10)=10
  hd=HD0025 → so=25, maxSo=max(10,25)=25
  hd=NULL → Dừng

i=2 (NV0005):
  hd=HD0003 → so=3, maxSo=max(25,3)=25
  hd=NULL → Dừng

maxSo = 25 → sprintf("HD%04d", 26) → "HD0026"
```

**Tại sao phải duyệt TẤT CẢ nhân viên?**
```
Hóa đơn phân tán ở từng nhân viên:
NV0001: HD0001, HD0005, HD0008
NV0002: HD0003, HD0010, HD0025 ← Có HD0025 (max)
NV0005: HD0002

Nếu chỉ duyệt NV0001 → maxSo=8 → HD0009 (TRÙNG!)
Phải duyệt HẾT → maxSo=25 → HD0026 ✅
```

---

## 4. CODE UNDO

### 4.1. Cấu trúc UndoStack - Template

**Vị trí:** Undo.h, dòng 15-65

```cpp
template <typename T>
struct UndoAction {
    LoaiHanhDong loaiHanhDong;  // THEM, XOA, SUA
    T duLieuCu;                  // Dữ liệu trước khi thay đổi
    T duLieuMoi;                 // Dữ liệu sau khi thay đổi
    UndoAction* tiepTheo;        // Con trỏ đến hành động tiếp theo
};

template <typename T>
class UndoStack {
private:
    UndoAction<T>* dinh;    // Đỉnh stack
    int soLuong;            // Số lượng hành động
    int gioiHan;            // Giới hạn (50)
    
public:
    void LuuThemMoi(T duLieuMoi);
    void LuuXoa(T duLieuBiXoa);
    void LuuSua(T duLieuCu, T duLieuMoi);
    bool LayHanhDong(UndoAction<T>& ketQua);
    void XoaTatCa();
};
```

**Giải thích:**
- **Template:** Có thể dùng cho VATTU, NHANVIEN, v.v.
- **Stack LIFO:** Last In First Out
- **Giới hạn 50:** Tránh tốn quá nhiều bộ nhớ

---

### 4.2. Hàm ThucHienUndoVatTu()

**Vị trí:** VatTu.cpp, dòng 768-808

```cpp
void ThucHienUndoVatTu(treeVT &root, UndoStack<VATTU>& undoStack) {
    UndoAction<VATTU> hanhDong;
    
    if (!undoStack.LayHanhDong(hanhDong)) {
        HienThiThongBao("Khong co hanh dong de UNDO!", MAU_DO);
        return;
    }
    
    if (hanhDong.loaiHanhDong == HANH_DONG_THEM) {
        // UNDO THÊM = XÓA đi
        bool xoaOK = false;
        root = XoaNodeAVL(root, hanhDong.duLieuMoi.MAVT, xoaOK);
    }
    else if (hanhDong.loaiHanhDong == HANH_DONG_XOA) {
        // UNDO XÓA = THÊM lại
        treeVT nodePhucHoi = TaoNodeVatTu(
            hanhDong.duLieuCu.MAVT,
            hanhDong.duLieuCu.TENVT,
            hanhDong.duLieuCu.DVT,
            hanhDong.duLieuCu.SoLuongTon
        );
        root = ThemNodeAVL(root, nodePhucHoi);
    }
    else if (hanhDong.loaiHanhDong == HANH_DONG_SUA) {
        // UNDO SỬA = Khôi phục dữ liệu cũ
        treeVT vt = TimKiemVatTu(root, hanhDong.duLieuCu.MAVT);
        if (vt != NULL) {
            strcpy(vt->vt.TENVT, hanhDong.duLieuCu.TENVT);
            strcpy(vt->vt.DVT, hanhDong.duLieuCu.DVT);
            vt->vt.SoLuongTon = hanhDong.duLieuCu.SoLuongTon;
        }
    }
}
```

**3 trường hợp UNDO:**

| Hành động gốc | Lưu trong Stack | UNDO thực hiện |
|---------------|-----------------|----------------|
| THÊM VT0030 | HANH_DONG_THEM, duLieuMoi=VT0030 | XÓA VT0030 |
| XÓA VT0025 | HANH_DONG_XOA, duLieuCu=VT0025 (toàn bộ) | THÊM lại VT0025 |
| SỬA VT0010 | HANH_DONG_SUA, duLieuCu + duLieuMoi | Khôi phục dữ liệu cũ |

---

## 5. CÂU HỎI CÓ THỂ GẶP

### Câu 1: Em code hàm XoayPhai() và giải thích?

**Trả lời:**
```cpp
treeVT XoayPhai(treeVT y) {
    // Lưu con trỏ
    treeVT x = y->left;          // x là con trái của y
    treeVT T2 = x->right;        // T2 là cây con phải của x
    
    // Thực hiện xoay
    x->right = y;                // y trở thành con phải của x
    y->left = T2;                // T2 trở thành con trái của y
    
    // Cập nhật chiều cao (y trước, x sau)
    y->vt.height = 1 + Max(LayChieuCao(y->left), LayChieuCao(y->right));
    x->vt.height = 1 + Max(LayChieuCao(x->left), LayChieuCao(x->right));
    
    return x;  // x trở thành gốc mới
}
```

### Câu 2: Em giải thích hàm SinhMaVTTiepTheo()?

**Trả lời:**
```cpp
void SinhMaVTTiepTheo(treeVT root, char* maVT) {
    if (root == NULL) {
        strcpy(maVT, "VT0001");  // Cây rỗng → Mã đầu tiên
        return;
    }
    
    // Tìm node phải nhất (mã lớn nhất)
    treeVT maxNode = root;
    while (maxNode->right != NULL) {
        maxNode = maxNode->right;
    }
    
    // Lấy số từ mã: "VT0025" → 25
    int soHienTai = atoi(maxNode->vt.MAVT + 2);
    
    // Tăng lên 1 và format
    sprintf(maVT, "VT%04d", soHienTai + 1);  // 26 → "VT0026"
}
```

### Câu 3: Tại sao dùng mảng con trỏ cho nhân viên?

**Trả lời:**
```
1. Sắp xếp nhanh hơn: Chỉ đổi con trỏ (8 bytes) thay vì struct (80 bytes)
2. Tiết kiệm bộ nhớ: Chỉ cấp phát khi cần
3. Linh hoạt: Dễ thêm/xóa

Code hoán đổi:
NHANVIEN* temp = nodes[i];  // Chỉ 8 bytes
nodes[i] = nodes[j];
nodes[j] = temp;
```

### Câu 4: Em code hàm TinhTongTriGiaHD()?

**Trả lời:**
```cpp
float TinhTongTriGiaHD(PTRCTHD head) {
    float tongTriGia = 0;
    PTRCTHD current = head;
    
    while (current != NULL) {
        // Công thức: SL × Giá × (1 + VAT/100)
        float triGia = current->cthd.SoLuong 
                     * current->cthd.DonGia 
                     * (1 + current->cthd.VAT / 100);
        tongTriGia += triGia;
        current = current->next;
    }
    
    return tongTriGia;
}
```
**Ví dụ:** SL=10, Giá=5000, VAT=10% → 10×5000×1.1 = 55,000

---

**KẾT THÚC TÀI LIỆU**

*Chúc em bảo vệ thành công! 🎓*
