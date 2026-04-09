# 📚 GIẢI THÍCH KỸ THUẬT - HỆ THỐNG QUẢN LÝ VẬT TƯ

> **Tài liệu này giải thích chi tiết các kỹ thuật và cấu trúc dữ liệu được sử dụng trong hệ thống quản lý vật tư. Được viết dành cho người mới bắt đầu.**

---

## 📋 MỤC LỤC

1. [Tổng quan hệ thống](#1-tổng-quan-hệ-thống)
2. [Quản lý Vật Tư - Cây AVL](#2-quản-lý-vật-tư---cây-avl)
3. [Quản lý Nhân Viên - Mảng Con Trỏ](#3-quản-lý-nhân-viên---mảng-con-trỏ)
4. [Quản lý Hóa Đơn - Danh Sách Liên Kết](#4-quản-lý-hóa-đơn---danh-sách-liên-kết)
5. [Kỹ thuật Sinh Mã Tự Động](#5-kỹ-thuật-sinh-mã-tự-động)
6. [Kỹ thuật UNDO](#6-kỹ-thuật-undo)
7. [Câu hỏi Thầy có thể hỏi](#7-câu-hỏi-thầy-có-thể-hỏi)

---

## 1. TỔNG QUAN HỆ THỐNG

### 1.1. Hệ thống quản lý gì?

Hệ thống quản lý **Vật tư**, **Nhân viên** và **Hóa đơn** của một cửa hàng:

- **Vật tư**: Các sản phẩm/hàng hóa (bánh cam, kẹo dẻo, nước suối...)
- **Nhân viên**: Những người làm việc tại cửa hàng
- **Hóa đơn**: Phiếu nhập/xuất vật tư do nhân viên lập

### 1.2. Mục tiêu của việc chọn cấu trúc dữ liệu khác nhau

| Dữ liệu | Cấu trúc | Lý do |
|---------|----------|-------|
| **Vật tư** | Cây AVL | Tìm kiếm nhanh theo mã vật tư |
| **Nhân viên** | Mảng con trỏ | Sắp xếp linh hoạt, số lượng giới hạn |
| **Hóa đơn** | Danh sách liên kết | Số lượng không xác định, thêm dễ dàng |

---

## 2. QUẢN LÝ VẬT TƯ - CÂY AVL

### 2.0. Cấu trúc dữ liệu thực tế trong code

#### Khai báo trong mylib.h:
```cpp
struct VATTU {
    char MAVT[11];        // Mã vật tư: VT0001, VT0002...
    char TENVT[51];       // Tên: BÁNH CAM, KẸO DẺO...
    char DVT[11];         // Đơn vị tính: CÁI, LON, KG...
    int SoLuongTon;       // Số lượng tồn kho
    int height;           // Chiều cao node (cho AVL)
};

struct nodeVT {
    VATTU vt;            // Thông tin vật tư
    nodeVT *left;        // Con trỏ trái
    nodeVT *right;       // Con trỏ phải
};

typedef nodeVT* treeVT;  // Con trỏ đến gốc cây
```

**Giải thích từng thành phần:**
- `MAVT[11]`: Mảng 11 ký tự để lưu mã (10 ký tự + 1 ký tự '\0')
- `height`: Chiều cao của node, dùng để tính hệ số cân bằng
- `left, right`: Con trỏ trỏ đến node con trái và phải
- `typedef`: Định nghĩa treeVT = nodeVT* để code gọn hơn

### 2.1. Cây AVL là gì? (Dễ hiểu)

**Cây AVL** là một cấu trúc dữ liệu dạng cây, giống như cây gia đình:

```
           VT0015 (BÁNH KẸO)
          /                  \
    VT0008 (KẸO)         VT0020 (ĐẾN PIN)
    /        \              /         \
VT0005    VT0010      VT0018      VT0025
```

**Đặc điểm:**
- Mỗi node (nút) là 1 vật tư
- Node bên trái < Node giữa < Node bên phải (theo mã vật tư)
- **Tự cân bằng**: Chiều cao 2 nhánh chênh nhau không quá 1

### 2.2. Tại sao dùng Cây AVL cho Vật tư?

#### Ưu điểm:
✅ **Tìm kiếm nhanh**: O(log n) - Với 1000 vật tư chỉ cần ~10 bước
✅ **Luôn cân bằng**: Không bao giờ bị lệch một bên
✅ **Sắp xếp tự động**: Duyệt InOrder ra thứ tự mã vật tư

#### So sánh với Mảng:

| Thao tác | Mảng | Cây AVL |
|----------|------|---------|
| Tìm kiếm | O(n) hoặc O(log n) nếu sắp xếp | O(log n) |
| Thêm | O(n) - phải dịch chuyển | O(log n) |
| Xóa | O(n) - phải dịch chuyển | O(log n) |

### 2.3. Cấu trúc dữ liệu Vật tư

```cpp
struct VATTU {
    char MAVT[11];        // Mã vật tư: VT0001, VT0002...
    char TENVT[51];       // Tên: BÁNH CAM, KẸO DẺO...
    char DVT[11];         // Đơn vị tính: CÁI, LON, KG...
    int SoLuongTon;       // Số lượng tồn kho
    int height;           // Chiều cao node (cho AVL)
};

struct nodeVT {
    VATTU vt;            // Thông tin vật tư
    nodeVT *left;        // Con trỏ trái
    nodeVT *right;       // Con trỏ phải
};
```

### 2.4. Các phép xoay trong Cây AVL

**Khi nào cần xoay?** Khi thêm/xóa node làm cây mất cân bằng (chênh chiều cao > 1)

#### Xoay phải (Right Rotation):
```
      y                    x
     / \                  / \
    x   C    Xoay phải   A   y
   / \       --------->     / \
  A   B                    B   C
```

#### Xoay trái (Left Rotation):
```
    x                      y
   / \                    / \
  A   y    Xoay trái     x   C
     / \   --------->   / \
    B   C              A   B
```

### 2.5. Code quan trọng - GIẢI THÍCH CHI TIẾT

#### A. Hàm LayChieuCao() và LayHeSoCanBang()

**Code thực tế:**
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

**Giải thích từng dòng:**
1. `if (node == NULL) return 0;` 
   - Nếu node rỗng → chiều cao = 0 (đây là điều kiện dừng đệ quy)

2. `return node->vt.height;`
   - Trả về chiều cao đã lưu trong node (không cần tính lại)

3. `LayChieuCao(node->left) - LayChieuCao(node->right)`
   - Hệ số cân bằng = Chiều cao nhánh trái - Chiều cao nhánh phải
   - Nếu > 1: Cây lệch trái → Cần xoay phải
   - Nếu < -1: Cây lệch phải → Cần xoay trái

**Ví dụ minh họa:**
```
       [A, h=3]           Balance = 3-1 = 2 (Lệch trái!)
      /        \
  [B, h=2]   [C, h=1]
   /
[D, h=1]
```

---

#### B. Hàm XoayPhai() - Giải thích từng bước

**Code thực tế:**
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

**(1-2) Lưu các con trỏ trước khi xoay:**
```
     y                     x và T2 sẽ thay đổi vị trí
    / \                    nên phải lưu trước
   x   T3
  / \
 T1  T2
```

**(3) `x->right = y;`**
- y trở thành con phải của x
```
Trước:     y              Sau:      x
          / \                      / \
         x   T3                  T1   y
        / \
       T1  T2
```

**(4) `y->left = T2;`**
- T2 (từng là con phải của x) giờ thành con trái của y
```
         x
        / \
      T1   y
          / \
         T2  T3
```

**(5-6) Cập nhật chiều cao:**
- **Phải cập nhật y trước** vì y giờ là con của x
- Công thức: `height = Max(height_left, height_right) + 1`
- +1 vì phải tính cả node hiện tại

**(7) `return x;`**
- x trở thành gốc mới thay cho y

**Ví dụ cụ thể:**
```
TRƯỚC XOAY:            SAU XOAY:
      [30]                 [20]
     /    \               /    \
   [20]   [40]         [10]   [30]
   /  \                       /    \
[10] [25]                   [25]  [40]

Balance 30 = 2-1 = 1 ✅    Balance 20 = 1-2 = -1 ✅
```

---

#### C. Hàm ThemNodeAVL() - Thuật toán đầy đủ

**Code thực tế (VatTu.cpp, dòng 125-193):**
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

**Phân tích 4 trường hợp xoay:**

**Trường hợp 1: Left-Left (LL)**
```
     node (balance > 1)        Xoay phải node
      /                           
  left (newNode ở trái left)
  /
newNode

Ví dụ: Thêm 10, 20, 30 vào cây rỗng
```

**Trường hợp 2: Right-Right (RR)**
```
node (balance < -1)            Xoay trái node
    \
    right (newNode ở phải right)
        \
        newNode
```

**Trường hợp 3: Left-Right (LR)**
```
    node (balance > 1)
    /
  left (newNode ở phải left)     1. Xoay trái left
      \                           2. Xoay phải node
      newNode
```

**Trường hợp 4: Right-Left (RL)**
```
node (balance < -1)
    \
    right (newNode ở trái right)  1. Xoay phải right
    /                              2. Xoay trái node
  newNode
```

**Ví dụ chi tiết - Thêm VT0030 vào cây:**
```
BƯỚC 1: Thêm theo BST
         VT0025
        /      \
    VT0010   VT0030 (thêm vào đây)

BƯỚC 2: Cập nhật height
    VT0025.height = 1 + max(1, 1) = 2

BƯỚC 3: Kiểm tra balance
    balance = height(left) - height(right) = 1 - 1 = 0 ✅ CÂN BẰNG!

BƯỚC 4: Không cần xoay, return node
```

---

#### D. Hàm XoaNodeAVL() - Xóa với 3 trường hợp

**Code thực tế (VatTu.cpp, dòng 195-285):**
```cpp
treeVT XoaNodeAVL(treeVT root, const char* maVT, bool &xoaThanhCong) {
    // BƯỚC 1: Xóa node theo BST
    if (root == NULL) {
        xoaThanhCong = false;
        return root;
    }

    int cmp = strcmp(maVT, root->vt.MAVT);
    
    if (cmp < 0) {
        root->left = XoaNodeAVL(root->left, maVT, xoaThanhCong);
    }
    else if (cmp > 0) {
        root->right = XoaNodeAVL(root->right, maVT, xoaThanhCong);
    }
    else {
        // Tìm thấy node cần xóa
        xoaThanhCong = true;
        
        // === TRƯỜNG HỢP 1: Node lá hoặc có 1 con ===
        if (root->left == NULL || root->right == NULL) {
            treeVT temp = root->left ? root->left : root->right;
            
            if (temp == NULL) {
                // Node lá - không có con
                temp = root;
                root = NULL;
            }
            else {
                // Node có 1 con - thay thế bằng con
                *root = *temp;
            }
            delete temp;
        }
        else {
            // === TRƯỜNG HỢP 2: Node có 2 con ===
            // Tìm node trái nhất của cây con phải (successor)
            treeVT temp = root->right;
            while (temp->left != NULL) {
                temp = temp->left;
            }
            
            // Sao chép dữ liệu của successor vào root
            strcpy(root->vt.MAVT, temp->vt.MAVT);
            strcpy(root->vt.TENVT, temp->vt.TENVT);
            strcpy(root->vt.DVT, temp->vt.DVT);
            root->vt.SoLuongTon = temp->vt.SoLuongTon;
            
            // Xóa successor
            root->right = XoaNodeAVL(root->right, temp->vt.MAVT, xoaThanhCong);
        }
    }
    
    if (root == NULL) return root;
    
    // BƯỚC 2-4: Giống như hàm ThemNodeAVL
    // Cập nhật height, kiểm tra balance, xoay nếu cần
    // ... (code tương tự)
    
    return root;
}
```

**Giải thích 3 trường hợp xóa:**

**Trường hợp 1a: Node lá (không có con)**
```
     [20]                [20]
    /    \     Xóa 10    /   \
  [10]   [30]   --->   NULL [30]
```
- Đơn giản: `root = NULL`, `delete node`

**Trường hợp 1b: Node có 1 con**
```
     [20]                [20]
    /    \     Xóa 10    /   \
  [10]   [30]   --->   [5]  [30]
  /
[5]
```
- Thay thế node bằng con duy nhất

**Trường hợp 2: Node có 2 con**
```
       [20]              [25]
      /    \   Xóa 20   /    \
    [10]   [30]  --->  [10]  [30]
          /                  /
        [25]               [28]
        \
        [28]
```
- Tìm **successor** (node trái nhất của cây con phải) = 25
- Sao chép dữ liệu 25 vào node 20
- Xóa node 25 (giờ trở thành trường hợp 1)

**Tại sao chọn successor?**
- Successor là giá trị nhỏ nhất lớn hơn node cần xóa
- Đảm bảo tính chất BST: trái < gốc < phải

---

#### E. Hàm TimKiemVatTu() - Tìm kiếm O(log n)

**Code thực tế:**
```cpp
treeVT TimKiemVatTu(treeVT root, const char* maVT) {
    if (root == NULL) {
        return NULL;  // Không tìm thấy
    }
    
    int cmp = strcmp(maVT, root->vt.MAVT);
    
    if (cmp == 0) {
        return root;  // Tìm thấy!
    }
    else if (cmp < 0) {
        return TimKiemVatTu(root->left, maVT);   // Tìm bên trái
    }
    else {
        return TimKiemVatTu(root->right, maVT);  // Tìm bên phải
    }
}
```

**Phân tích độ phức tạp:**
```
Độ cao cây AVL = O(log n)
Mỗi bước đệ quy giảm một nửa không gian tìm kiếm
→ Thời gian tìm kiếm = O(log n)

Ví dụ: 1000 vật tư → Tối đa ~10 bước
       10000 vật tư → Tối đa ~13 bước
```

---

#### F. Hàm DuyetInOrder() - Sắp xếp tự động

**Code thực tế:**
```cpp
void DuyetInOrder(treeVT root, treeVT* arr, int &index) {
    if (root == NULL) return;
    
    DuyetInOrder(root->left, arr, index);    // (1) Duyệt trái
    arr[index++] = root;                     // (2) Xử lý node hiện tại
    DuyetInOrder(root->right, arr, index);   // (3) Duyệt phải
}
```

**Tại sao InOrder cho kết quả đã sắp xếp?**
```
Cây:       [20]
          /    \
        [10]   [30]
        /  \
      [5]  [15]

InOrder: Trái → Gốc → Phải
Bước 1: Duyệt trái [10]
  Bước 1.1: Duyệt trái [5] → In 5
  Bước 1.2: In 10
  Bước 1.3: Duyệt phải [15] → In 15
Bước 2: In 20
Bước 3: Duyệt phải [30] → In 30

Kết quả: 5, 10, 15, 20, 30 ✅ Tăng dần!
```

**Ứng dụng trong code:**
```cpp
// Lấy tất cả vật tư đã sắp xếp để hiển thị
treeVT arr[10000];
int index = 0;
DuyetInOrder(root, arr, index);

// Giờ arr[0..index-1] chứa các node theo thứ tự tăng dần
for (int i = 0; i < index; i++) {
    cout << arr[i]->vt.MAVT << " " << arr[i]->vt.TENVT << endl;
}
```

---

### 2.6. Hàm Sinh Mã Tự Động - Chi tiết triển khai

**Code thực tế (VatTu.cpp, dòng 364-384):**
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

**(1) `if (root == NULL)`**
- Cây rỗng → Chưa có vật tư nào → Mã đầu tiên = "VT0001"

**(2) Tìm node phải nhất:**
```cpp
treeVT maxNode = root;
while (maxNode->right != NULL) {
    maxNode = maxNode->right;
}
```
- Trong cây BST/AVL, node phải nhất = giá trị lớn nhất
- Ví dụ:
```
        VT0025
       /      \
   VT0010    VT0030  ← Đây là maxNode (phải nhất)
            /      \
        VT0028    VT0035  ← Nếu có → tiếp tục đi phải
```

**(3) `int soHienTai = atoi(maxNode->vt.MAVT + 2);`**
```cpp
maxNode->vt.MAVT = "VT0025"
maxNode->vt.MAVT + 2 = "0025"  (bỏ qua "VT")
atoi("0025") = 25
```
- `atoi()`: **A**SCII **to** **I**nteger - chuyển chuỗi thành số
- `+2`: Bỏ qua 2 ký tự đầu ("VT")

**(4) `sprintf(maVT, "VT%04d", soMoi);`**
```cpp
soMoi = 26
sprintf(maVT, "VT%04d", 26)
→ maVT = "VT0026"

Ví dụ khác:
soMoi = 5   → "VT0005"
soMoi = 123 → "VT0123"
soMoi = 9999 → "VT9999"
```

**Định dạng %04d:**
- `%` = Bắt đầu format
- `0` = Thêm số 0 phía trước
- `4` = Tổng cộng 4 chữ số
- `d` = Decimal (số nguyên)

---

### 2.7. Hàm Cập nhật Số lượng Tồn

**Code thực tế (VatTu.cpp, dòng 386-411):**
```cpp
bool CapNhatSoLuongTon(treeVT root, const char* maVT, int soLuong, char loai) {
    // Tìm vật tư
    treeVT vt = TimKiemVatTu(root, maVT);
    if (vt == NULL) {
        return false;  // Không tìm thấy
    }
    
    if (loai == 'N') {
        // Nhập kho: TĂNG số lượng tồn
        vt->vt.SoLuongTon += soLuong;
    }
    else if (loai == 'X') {
        // Xuất kho: GIẢM số lượng tồn
        if (vt->vt.SoLuongTon < soLuong) {
            return false;  // Không đủ hàng
        }
        vt->vt.SoLuongTon -= soLuong;
    }
    
    return true;
}
```

**Giải thích logic nghiệp vụ:**

**Nhập kho (loai = 'N'):**
```
Trước: VT0001 có 100 cái
Nhập thêm 50 cái
Sau: VT0001 có 150 cái

Code: vt->vt.SoLuongTon += soLuong;
      100 += 50 = 150
```

**Xuất kho (loai = 'X'):**
```
Trường hợp 1: Đủ hàng
Trước: VT0001 có 100 cái
Xuất 30 cái
Sau: VT0001 có 70 cái

Trường hợp 2: KHÔNG đủ hàng
Trước: VT0001 có 100 cái
Xuất 150 cái
→ return false; (không cho xuất!)
```

**Tại sao kiểm tra `vt->vt.SoLuongTon < soLuong`?**
- Tránh số lượng tồn âm (không hợp lệ trong thực tế)
- Người dùng phải sửa lại số lượng xuất

---

### 2.8. Hàm UNDO cho Vật tư

**Code thực tế (VatTu.cpp, dòng 768-808):**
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
        if (xoaOK) {
            HienThiThongBao("Da UNDO them vat tu!", MAU_XANH);
        }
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
        HienThiThongBao("Da UNDO xoa vat tu!", MAU_XANH);
    }
    else if (hanhDong.loaiHanhDong == HANH_DONG_SUA) {
        // UNDO SỬA = Khôi phục dữ liệu cũ
        treeVT vt = TimKiemVatTu(root, hanhDong.duLieuCu.MAVT);
        if (vt != NULL) {
            strcpy(vt->vt.TENVT, hanhDong.duLieuCu.TENVT);
            strcpy(vt->vt.DVT, hanhDong.duLieuCu.DVT);
            vt->vt.SoLuongTon = hanhDong.duLieuCu.SoLuongTon;
            HienThiThongBao("Da UNDO sua vat tu!", MAU_XANH);
        }
    }
}
```

**Phân tích từng trường hợp:**

**UNDO THÊM:**
```
Người dùng: Thêm VT0030 (BÁNH FLAN)
Stack lưu: HANH_DONG_THEM, duLieuMoi = VT0030

Nhấn Ctrl+Z:
→ XÓA VT0030 khỏi cây
→ Cây trở về trạng thái trước khi thêm
```

**UNDO XÓA:**
```
Người dùng: Xóa VT0025 (KẸO CAO SU)
Stack lưu: HANH_DONG_XOA, duLieuCu = VT0025 (toàn bộ dữ liệu)

Nhấn Ctrl+Z:
→ Tạo lại node VT0025 với dữ liệu cũ
→ Thêm vào cây
→ VT0025 xuất hiện trở lại!
```

**UNDO SỬA:**
```
Người dùng: Sửa VT0010
  Trước: Tên = "BÁNH QUY", DVT = "HỘP", SL = 50
  Sau:   Tên = "BÁNH CAM", DVT = "GÓI", SL = 100
  
Stack lưu: HANH_DONG_SUA
  duLieuCu = {Tên: "BÁNH QUY", DVT: "HỘP", SL: 50}
  duLieuMoi = {Tên: "BÁNH CAM", DVT: "GÓI", SL: 100}

Nhấn Ctrl+Z:
→ Tìm VT0010
→ Khôi phục dữ liệu cũ
→ VT0010 trở lại: Tên = "BÁNH QUY", DVT = "HỘP", SL = 50
```

---

### 2.5. Code quan trọng

**Thêm vật tư:**
```cpp
treeVT ThemNodeAVL(treeVT node, treeVT newNode) {
    // 1. Thêm như BST thông thường
    if (node == NULL) return newNode;
    
    if (strcmp(newNode->vt.MAVT, node->vt.MAVT) < 0)
        node->left = ThemNodeAVL(node->left, newNode);
    else
        node->right = ThemNodeAVL(node->right, newNode);
    
    // 2. Cập nhật chiều cao
    node->vt.height = 1 + Max(LayChieuCao(node->left), 
                              LayChieuCao(node->right));
    
    // 3. Kiểm tra cân bằng
    int balance = LayHeSoCanBang(node);
    
    // 4. Xoay nếu mất cân bằng
    // Left-Left Case
    if (balance > 1 && strcmp(newNode->vt.MAVT, node->left->vt.MAVT) < 0)
        return XoayPhai(node);
    
    // Right-Right Case
    if (balance < -1 && strcmp(newNode->vt.MAVT, node->right->vt.MAVT) > 0)
        return XoayTrai(node);
    
    // ... (các trường hợp khác)
    
    return node;
}
```

---

## 3. QUẢN LÝ NHÂN VIÊN - MẢNG CON TRỎ

### 3.1. Mảng con trỏ là gì? (Dễ hiểu)

**Mảng con trỏ** giống như một danh sách chứa địa chỉ (pointer) đến các nhân viên:

```
DS_NHANVIEN
┌─────────────────────────────┐
│ n = 3 (số lượng NV)         │
├─────────────────────────────┤
│ nodes[0] ──→ NV0001 (Nguyễn Văn A) │
│ nodes[1] ──→ NV0005 (Trần Thị B)   │
│ nodes[2] ──→ NV0010 (Lê Văn C)     │
│ nodes[3] = NULL             │
│ ...                         │
│ nodes[499] = NULL           │
└─────────────────────────────┘
```

### 3.2. Tại sao dùng Mảng con trỏ cho Nhân viên?

#### Ưu điểm:
✅ **Số lượng giới hạn**: Cửa hàng không có quá 500 nhân viên
✅ **Truy cập nhanh**: Truy cập trực tiếp qua chỉ số O(1)
✅ **Sắp xếp linh hoạt**: Có thể sắp theo Tên, Họ, Mã...
✅ **Đơn giản**: Dễ hiểu, dễ code hơn cây

#### So sánh với Cây AVL:

| Tiêu chí | Mảng con trỏ | Cây AVL |
|----------|--------------|---------|
| Truy cập chỉ số | O(1) - Rất nhanh | Không có chỉ số |
| Sắp xếp | Linh hoạt (swap pointer) | Cố định |
| Bộ nhớ | Cố định (có thể lãng phí) | Động (tiết kiệm) |
| Phù hợp | Số lượng giới hạn | Số lượng không xác định |

### 3.3. Cấu trúc dữ liệu Nhân viên

```cpp
struct NHANVIEN {
    char MANV[11];        // Mã nhân viên: NV0001, NV0002...
    char HO[31];          // Họ: NGUYỄN, TRẦN, LÊ...
    char TEN[21];         // Tên: VĂN A, THỊ B...
    char PHAI[10];        // Phái: NAM, NU
    PTRHD dshd;           // Con trỏ danh sách hóa đơn
};

struct DS_NHANVIEN {
    int n;                       // Số lượng nhân viên hiện có
    NHANVIEN* nodes[MAX_NV];    // Mảng 500 con trỏ
};
// MAX_NV = 500
```

### 3.4. Code quan trọng - GIẢI THÍCH CHI TIẾT

#### A. Cấu trúc dữ liệu thực tế

**Khai báo trong mylib.h:**
```cpp
struct NHANVIEN {
    char MANV[11];        // Mã nhân viên: NV0001
    char HO[31];          // Họ: NGUYỄN VĂN (có thể dài)
    char TEN[21];         // Tên: AN
    char PHAI[10];        // Phái: NAM, NU
    PTRHD dshd;           // Con trỏ danh sách hóa đơn
};

struct DS_NHANVIEN {
    int n;                       // Số lượng nhân viên hiện có
    NHANVIEN* nodes[MAX_NV];    // Mảng 500 con trỏ
};
// MAX_NV = 500
```

**Giải thích:**
- `HO[31]`: Dài hơn TEN vì họ có thể nhiều chữ (NGUYỄN VĂN, TRẦN THÀNH,...)
- `nodes[MAX_NV]`: Mảng con trỏ, mỗi phần tử trỏ đến 1 nhân viên
- `n`: Số lượng thực tế (n ≤ 500)

---

#### B. Hàm SoSanhNhanVien() - So sánh theo Tên + Họ

**Code thực tế (NhanVien.cpp, dòng 73-85):**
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

**Giải thích từng dòng:**

**(1) `int cmpTen = _stricmp(nv1->TEN, nv2->TEN);`**
- `_stricmp()`: **Str**ing **i**gnorecase **cmp** - So sánh chuỗi không phân biệt hoa/thường
- Trả về:
  - < 0 nếu TEN1 < TEN2
  - = 0 nếu TEN1 = TEN2
  - \> 0 nếu TEN1 > TEN2

**(2) `if (cmpTen != 0) return cmpTen;`**
- Nếu tên khác nhau → Trả về ngay, không cần so sánh họ

**(3) `return _stricmp(nv1->HO, nv2->HO);`**
- Nếu tên giống nhau → So sánh họ

**Ví dụ minh họa:**
```cpp
NV1: TEN = "AN",   HO = "NGUYỄN VĂN"
NV2: TEN = "BÍCH", HO = "TRẦN THỊ"
NV3: TEN = "AN",   HO = "LÊ VĂN"

So sánh NV1 và NV2:
  cmpTen = strcmp("AN", "BÍCH") = -1 (AN < BÍCH)
  → return -1 → NV1 đứng trước NV2

So sánh NV1 và NV3:
  cmpTen = strcmp("AN", "AN") = 0 (Tên giống nhau)
  → So sánh Họ: strcmp("NGUYỄN VĂN", "LÊ VĂN") = 1 (N > L)
  → return 1 → NV1 đứng sau NV3

Thứ tự sắp xếp: NV3 (AN, LÊ) < NV1 (AN, NGUYỄN) < NV2 (BÍCH, TRẦN)
```

---

#### C. Hàm ChenNhanVienCoThuTu() - Chèn có thứ tự

**Code thực tế (NhanVien.cpp, dòng 124-142):**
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

**Giải thích chi tiết:**

**Bước 1: Tìm vị trí chèn**
```
Mảng hiện tại: [NV0005] [NV0010] [NV0025] [NULL] [NULL]
                   0        1        2       3      4
Thêm: NV0015

for i = 0: SoSanhMaNV("NV0015", "NV0005") = 1 (lớn hơn) → Tiếp tục
for i = 1: SoSanhMaNV("NV0015", "NV0010") = 1 (lớn hơn) → Tiếp tục
for i = 2: SoSanhMaNV("NV0015", "NV0025") = -1 (nhỏ hơn) → viTriChen = 2
```

**Bước 2: Dịch chuyển**
```
Trước:  [NV0005] [NV0010] [NV0025] [NULL] [NULL]
           0        1        2       3      4

i = 3: ds.nodes[3] = ds.nodes[2]
       [NV0005] [NV0010] [NV0025] [NV0025] [NULL]

(Vòng lặp dừng vì i > viTriChen)
```

**Bước 3: Chèn**
```
ds.nodes[2] = NV0015
Sau:   [NV0005] [NV0010] [NV0015] [NV0025] [NULL]
          0        1        2        3       4

ds.n = 4 (tăng lên)
```

**Tại sao dịch chuyển từ cuối lên đầu?**
```
Sai (từ đầu xuống):
i = 2: nodes[3] = nodes[2] → [NV0005] [NV0010] [NV0025] [NV0025]
i = 3: nodes[4] = nodes[3] → [NV0005] [NV0010] [NV0025] [NV0025] [NV0025] ❌
     (Sao chép nhầm!)

Đúng (từ cuối lên):
i = 3: nodes[3] = nodes[2] → [NV0005] [NV0010] [NV0025] [NV0025]
     (Dừng) ✅
```

---

#### D. Hàm SapXepNhanVien() - Sắp xếp nổi bọt

**Code thực tế (NhanVien.cpp, dòng 189-201):**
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

**Phân tích thuật toán:**

**Bubble Sort - Sắp xếp nổi bọt:**
```
Mảng ban đầu (chưa sắp xếp):
[BÍCH-TRẦN] [AN-NGUYỄN] [AN-LÊ] [CƯỜNG-PHẠM]
     0            1          2          3

Vòng i = 0:
  j = 1: So sánh [0] và [1] → BÍCH > AN → HOÁN ĐỔI
         [AN-NGUYỄN] [BÍCH-TRẦN] [AN-LÊ] [CƯỜNG-PHẠM]
  
  j = 2: So sánh [0] và [2] → AN-NGUYỄN > AN-LÊ → HOÁN ĐỔI
         [AN-LÊ] [BÍCH-TRẦN] [AN-NGUYỄN] [CƯỜNG-PHẠM]
  
  j = 3: So sánh [0] và [3] → AN < CƯỜNG → KHÔNG ĐỔI

Vòng i = 1:
  j = 2: So sánh [1] và [2] → BÍCH > AN → HOÁN ĐỔI
         [AN-LÊ] [AN-NGUYỄN] [BÍCH-TRẦN] [CƯỜNG-PHẠM]
  
  j = 3: So sánh [1] và [3] → AN < CƯỜNG → KHÔNG ĐỔI

Vòng i = 2:
  j = 3: So sánh [2] và [3] → BÍCH < CƯỜNG → KHÔNG ĐỔI

KẾT QUẢ: [AN-LÊ] [AN-NGUYỄN] [BÍCH-TRẦN] [CƯỜNG-PHẠM] ✅
```

**Tại sao chỉ đổi con trỏ?**
```cpp
// Cách 1: Đổi toàn bộ dữ liệu (CHẬM - 80 bytes)
NHANVIEN temp = *ds.nodes[i];
*ds.nodes[i] = *ds.nodes[j];
*ds.nodes[j] = temp;

// Cách 2: Đổi con trỏ (NHANH - 8 bytes)
NHANVIEN* temp = ds.nodes[i];  // Chỉ lưu địa chỉ
ds.nodes[i] = ds.nodes[j];
ds.nodes[j] = temp;
```

**Độ phức tạp:**
- Thời gian: O(n²) - 2 vòng lặp lồng nhau
- Không gian: O(1) - Chỉ cần 1 biến temp
- Phù hợp: n ≤ 500 nhân viên (đủ nhanh)

---

#### E. Hàm XoaNhanVien() - Xóa và dịch chuyển

**Code thực tế (NhanVien.cpp, dòng 203-236):**
```cpp
bool XoaNhanVien(DS_NHANVIEN &ds, const char* maNV) {
    int viTri = TimNhanVienTheoMa(ds, maNV);
    
    if (viTri < 0) {
        return false;  // Không tìm thấy
    }
    
    // Kiểm tra nhân viên có hóa đơn không
    if (ds.nodes[viTri]->dshd != NULL) {
        return false;  // Có hóa đơn → Không cho xóa
    }
    
    // Giải phóng bộ nhớ nhân viên
    delete ds.nodes[viTri];
    
    // Dịch chuyển các phần tử sau về trước
    for (int i = viTri; i < ds.n - 1; i++) {
        ds.nodes[i] = ds.nodes[i + 1];
    }
    
    // Gán NULL cho vị trí cuối
    ds.nodes[ds.n - 1] = NULL;
    
    // Giảm số lượng
    ds.n--;
    
    return true;
}
```

**Giải thích chi tiết:**

**(1) Kiểm tra có hóa đơn:**
```cpp
if (ds.nodes[viTri]->dshd != NULL) {
    return false;  // Có hóa đơn → KHÔNG CHO XÓA!
}
```
- Ràng buộc toàn vẹn dữ liệu: Không xóa nhân viên đã lập hóa đơn
- Tránh mất dữ liệu quan trọng

**(2) Dịch chuyển mảng:**
```
Trước xóa NV0010 (vị trí 1):
[NV0005] [NV0010] [NV0015] [NV0025] [NULL]
    0       1         2        3       4

Xóa: delete ds.nodes[1];

Dịch chuyển:
i = 1: nodes[1] = nodes[2] → [NV0005] [NV0015] [NV0015] [NV0025] [NULL]
i = 2: nodes[2] = nodes[3] → [NV0005] [NV0015] [NV0025] [NV0025] [NULL]
i = 3: Dừng (i >= n-1)

Gán NULL: nodes[3] = NULL
Sau: [NV0005] [NV0015] [NV0025] [NULL] [NULL]
        0        1        2       3      4

ds.n = 3 (giảm)
```

---

#### F. Hàm UNDO cho Nhân viên

**Code thực tế (NhanVien.cpp, dòng 712-762):**
```cpp
void ThucHienUndoNhanVien(DS_NHANVIEN &ds, UndoStack<NHANVIEN>& undoStack) {
    UndoAction<NHANVIEN> hanhDong;
    
    if (!undoStack.LayHanhDong(hanhDong)) {
        HienThiThongBao("Khong co hanh dong de UNDO!", MAU_DO);
        return;
    }
    
    if (hanhDong.loaiHanhDong == HANH_DONG_THEM) {
        // UNDO THÊM = XÓA đi
        int viTri = TimNhanVienTheoMa(ds, hanhDong.duLieuMoi.MANV);
        if (viTri >= 0) {
            delete ds.nodes[viTri];
            
            // Dịch chuyển các phần tử sau về trước
            for (int i = viTri; i < ds.n - 1; i++) {
                ds.nodes[i] = ds.nodes[i + 1];
            }
            ds.nodes[ds.n - 1] = NULL;
            ds.n--;
            
            HienThiThongBao("Da UNDO them nhan vien!", MAU_XANH);
        }
    }
    else if (hanhDong.loaiHanhDong == HANH_DONG_XOA) {
        // UNDO XÓA = THÊM lại
        NHANVIEN* nvPhucHoi = TaoNhanVien(
            hanhDong.duLieuCu.MANV,
            hanhDong.duLieuCu.HO,
            hanhDong.duLieuCu.TEN,
            hanhDong.duLieuCu.PHAI
        );
        nvPhucHoi->dshd = hanhDong.duLieuCu.dshd;  // Giữ nguyên danh sách hóa đơn
        
        ChenNhanVienCoThuTu(ds, nvPhucHoi);
        HienThiThongBao("Da UNDO xoa nhan vien!", MAU_XANH);
    }
    else if (hanhDong.loaiHanhDong == HANH_DONG_SUA) {
        // UNDO SỬA = Khôi phục dữ liệu cũ
        int viTri = TimNhanVienTheoMa(ds, hanhDong.duLieuCu.MANV);
        if (viTri >= 0) {
            strcpy(ds.nodes[viTri]->HO, hanhDong.duLieuCu.HO);
            strcpy(ds.nodes[viTri]->TEN, hanhDong.duLieuCu.TEN);
            strcpy(ds.nodes[viTri]->PHAI, hanhDong.duLieuCu.PHAI);
            
            HienThiThongBao("Da UNDO sua nhan vien!", MAU_XANH);
        }
    }
}
```

**Điểm đặc biệt khi UNDO XÓA:**
```cpp
nvPhucHoi->dshd = hanhDong.duLieuCu.dshd;
```
- Giữ nguyên con trỏ danh sách hóa đơn
- Không tạo mới danh sách hóa đơn (vì đã tồn tại)
- Nhân viên khi phục hồi vẫn có đầy đủ hóa đơn cũ

---

### 3.4. Kỹ thuật Sắp xếp theo Tên + Họ

**Tại sao sắp xếp theo Tên trước, rồi mới Họ?**
- Theo quy ước Việt Nam: Gọi tên trước (Anh A, Chị B...)
- Dễ tìm kiếm trong danh sách

**Ví dụ:**
```
NGUYỄN VĂN AN     → TEN: AN,  HO: NGUYỄN VĂN
TRẦN THỊ BÍCH     → TEN: BÍCH, HO: TRẦN THỊ
NGUYỄN THỊ AN     → TEN: AN,  HO: NGUYỄN THỊ

Sắp xếp: AN (NGUYỄN THỊ) < AN (NGUYỄN VĂN) < BÍCH (TRẦN THỊ)
```

**Code sắp xếp:**
```cpp
int SoSanhNhanVien(NHANVIEN* nv1, NHANVIEN* nv2) {
    // So sánh TÊN trước
    int cmpTen = strcmp(nv1->TEN, nv2->TEN);
    if (cmpTen != 0) return cmpTen;
    
    // Nếu TÊN bằng nhau, so sánh HỌ
    return strcmp(nv1->HO, nv2->HO);
}

void SapXepNhanVien(DS_NHANVIEN &ds) {
    // Sắp xếp nổi bọt (Bubble Sort)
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

---

## 4. QUẢN LÝ HÓA ĐƠN - DANH SÁCH LIÊN KẾT

### 4.1. Danh sách liên kết là gì? (Dễ hiểu)

**Danh sách liên kết** giống như một chuỗi hạt cườm, mỗi hạt chứa dữ liệu và địa chỉ hạt tiếp theo:

```
NHANVIEN
   │
   └──→ dshd (Danh sách hóa đơn)
        │
        ├──→ [HD0001] ──→ [HD0005] ──→ [HD0010] ──→ NULL
             │             │             │
             └──Chi tiết  └──Chi tiết  └──Chi tiết
                 │             │             │
                 ├──VT0001    ├──VT0002    ├──VT0001
                 ├──VT0003    └──VT0005    ├──VT0010
                 └──NULL                    └──NULL
```

### 4.2. Tại sao dùng Danh sách liên kết cho Hóa đơn?

#### Ưu điểm:
✅ **Số lượng không xác định**: Không biết trước có bao nhiêu hóa đơn
✅ **Thêm/xóa dễ dàng**: Chỉ cần thay đổi con trỏ
✅ **Tiết kiệm bộ nhớ**: Chỉ cấp phát khi cần
✅ **Phù hợp với yêu cầu**: Mỗi nhân viên có danh sách hóa đơn riêng

#### Nhược điểm:
❌ **Truy cập chậm**: Phải duyệt từ đầu O(n)
❌ **Tốn bộ nhớ con trỏ**: Mỗi node phải lưu địa chỉ next

### 4.3. Cấu trúc dữ liệu Hóa đơn

```cpp
struct CT_HOADON {
    char MAVT[11];        // Mã vật tư
    int SoLuong;          // Số lượng
    float DonGia;         // Đơn giá
    float VAT;            // % VAT
};

struct nodeCTHD {
    CT_HOADON cthd;       // Chi tiết hóa đơn
    nodeCTHD *next;       // Con trỏ chi tiết tiếp theo
};

struct HOADON {
    char SoHD[21];        // Số hóa đơn: HD0001
    Date NgayLap;         // Ngày lập: 10/01/2026
    char Loai;            // 'N' = Nhập, 'X' = Xuất
    PTRCTHD dscthd;       // Danh sách chi tiết
};

struct nodeHD {
    HOADON hd;            // Thông tin hóa đơn
    nodeHD *next;         // Con trỏ hóa đơn tiếp theo
};
```

### 4.4. Kỹ thuật thêm vào đầu danh sách

**Tại sao thêm vào đầu?** Hóa đơn mới nhất nên hiển thị đầu tiên.

```cpp
void ThemHoaDon(PTRHD &head, HOADON hd) {
    // 1. Tạo node mới
    PTRHD nodeMoi = new nodeHD;
    nodeMoi->hd = hd;
    
    // 2. Trỏ next của node mới về đầu cũ
    nodeMoi->next = head;
    
    // 3. Cập nhật đầu danh sách
    head = nodeMoi;
}
```

**Minh họa:**
```
Ban đầu: head ──→ [HD0001] ──→ [HD0002] ──→ NULL

Thêm HD0003:
   nodeMoi ──→ [HD0003]
                 │
                 ↓
   head ────────[HD0001] ──→ [HD0002] ──→ NULL

Kết quả: head ──→ [HD0003] ──→ [HD0001] ──→ [HD0002] ──→ NULL
```

### 4.5. Code quan trọng - GIẢI THÍCH CHI TIẾT

#### A. Cấu trúc dữ liệu thực tế

**Khai báo trong mylib.h:**
```cpp
struct CT_HOADON {
    char MAVT[11];        // Mã vật tư
    int SoLuong;          // Số lượng
    float DonGia;         // Đơn giá
    float VAT;            // % VAT
};

struct nodeCTHD {
    CT_HOADON cthd;       // Chi tiết hóa đơn
    nodeCTHD *next;       // Con trỏ chi tiết tiếp theo
};
typedef nodeCTHD* PTRCTHD;

struct Date {
    int ngay;
    int thang;
    int nam;
};

struct HOADON {
    char SoHD[21];        // Số hóa đơn: HD0001
    Date NgayLap;         // Ngày lập: 10/01/2026
    char Loai;            // 'N' = Nhập, 'X' = Xuất
    PTRCTHD dscthd;       // Danh sách chi tiết (linked list)
};

struct nodeHD {
    HOADON hd;            // Thông tin hóa đơn
    nodeHD *next;         // Con trỏ hóa đơn tiếp theo
};
typedef nodeHD* PTRHD;
```

**Giải thích:**
- **2 danh sách liên kết lồng nhau:**
  1. Danh sách hóa đơn (PTRHD)
  2. Danh sách chi tiết của mỗi hóa đơn (PTRCTHD)
- `Loai`: 'N' (Nhập) hoặc 'X' (Xuất) để phân biệt loại hóa đơn

---

#### B. Hàm ThemChiTietHD() - Thêm vào cuối

**Code thực tế (HoaDon.cpp, dòng 45-58):**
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

**Giải thích từng bước:**

**Trường hợp 1: Danh sách rỗng**
```
Trước:  head = NULL

Sau:    head ──→ [VT0001, SL=10, DG=5000, VAT=10%] ──→ NULL
```

**Trường hợp 2: Danh sách có sẵn**
```
Trước:  head ──→ [VT0001] ──→ [VT0005] ──→ NULL
                    ↑                ↑
                 current         current (cuối)

Thêm VT0010:
while (current->next != NULL):
  Bước 1: current = head → current->next = VT0005 (không NULL) → tiếp tục
  Bước 2: current = VT0005 → current->next = NULL → DỪNG

current->next = newNode:
        head ──→ [VT0001] ──→ [VT0005] ──→ [VT0010] ──→ NULL
```

**Tại sao thêm vào cuối?**
- Hiển thị chi tiết theo thứ tự nhập
- Dễ đọc, dễ kiểm tra
- Thao tác cuối cùng hiển thị cuối cùng

---

#### C. Hàm TinhTongTriGiaHD() - Tính tổng tiền

**Code thực tế (HoaDon.cpp, dòng 109-121):**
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

**Giải thích công thức tính:**

**Công thức nghiệp vụ:**
```
Trị giá 1 chi tiết = Số lượng × Đơn giá × (1 + VAT/100)

Ví dụ:
  Số lượng = 10 cái
  Đơn giá = 5,000 đồng/cái
  VAT = 10%
  
  → Trị giá = 10 × 5,000 × (1 + 10/100)
            = 10 × 5,000 × 1.1
            = 55,000 đồng
```

**Duyệt danh sách liên kết:**
```
head ──→ [CT1] ──→ [CT2] ──→ [CT3] ──→ NULL

Vòng 1: current = CT1
  triGia1 = 10 × 5,000 × 1.1 = 55,000
  tongTriGia = 0 + 55,000 = 55,000
  current = CT2

Vòng 2: current = CT2
  triGia2 = 5 × 10,000 × 1.05 = 52,500
  tongTriGia = 55,000 + 52,500 = 107,500
  current = CT3

Vòng 3: current = CT3
  triGia3 = 20 × 2,000 × 1.0 = 40,000
  tongTriGia = 107,500 + 40,000 = 147,500
  current = NULL

KẾT QUẢ: 147,500 đồng
```

**Tại sao (1 + VAT/100)?**
```
VAT = 10% nghĩa là cộng thêm 10%
→ Giá cuối = Giá gốc × (100% + 10%)
           = Giá gốc × 110%
           = Giá gốc × 1.1
           = Giá gốc × (1 + 10/100)
```

---

#### D. Hàm ThemHoaDon() - Thêm vào đầu danh sách

**Code thực tế (HoaDon.cpp, dòng 179-188):**
```cpp
void ThemHoaDon(PTRHD &head, PTRHD newNode) {
    if (head == NULL) {
        head = newNode;         // Danh sách rỗng
    }
    else {
        newNode->next = head;   // newNode trỏ đến head cũ
        head = newNode;         // head trỏ đến newNode
    }
}
```

**Giải thích chi tiết:**

**Trường hợp 1: Danh sách rỗng**
```
Trước:  head = NULL

Sau:    head ──→ [HD0001] ──→ NULL
```

**Trường hợp 2: Danh sách có sẵn**
```
BƯỚC 1: Trước thêm
  head ──→ [HD0001] ──→ [HD0002] ──→ NULL
  
  newNode ──→ [HD0003] ──→ NULL

BƯỚC 2: newNode->next = head
  head ──→ [HD0001] ──→ [HD0002] ──→ NULL
           ↑
  newNode ──→ [HD0003] ─┘

BƯỚC 3: head = newNode
  head ──→ [HD0003] ──→ [HD0001] ──→ [HD0002] ──→ NULL

KẾT QUẢ: HD0003 ở đầu (mới nhất)
```

**Tại sao thêm vào đầu?**
```
✅ Thời gian: O(1) - Không cần duyệt
✅ Hợp lý: Hóa đơn mới nhất hiển thị đầu tiên
✅ Đơn giản: Chỉ 2 dòng code
```

---

#### E. Hàm XoaHoaDon() - 3 trường hợp

**Code thực tế (HoaDon.cpp, dòng 190-224):**
```cpp
bool XoaHoaDon(PTRHD &head, const char* soHD) {
    if (head == NULL) return false;
    
    // ===== TRƯỜNG HỢP 1: Xóa node đầu =====
    if (strcmp(head->hd.SoHD, soHD) == 0) {
        PTRHD temp = head;
        head = head->next;
        
        // Giải phóng danh sách chi tiết trước
        HuyDanhSachCTHD(temp->hd.dscthd);
        delete temp;
        return true;
    }
    
    // ===== TRƯỜNG HỢP 2 & 3: Xóa node giữa/cuối =====
    PTRHD prev = head;
    PTRHD current = head->next;
    
    while (current != NULL) {
        if (strcmp(current->hd.SoHD, soHD) == 0) {
            prev->next = current->next;  // Bỏ qua current
            
            // Giải phóng danh sách chi tiết trước
            HuyDanhSachCTHD(current->hd.dscthd);
            delete current;
            return true;
        }
        prev = current;
        current = current->next;
    }
    
    return false;  // Không tìm thấy
}
```

**Giải thích 3 trường hợp:**

**Trường hợp 1: Xóa node đầu**
```
Trước:  head ──→ [HD0001*] ──→ [HD0002] ──→ [HD0003] ──→ NULL
                    ↑ Xóa cái này

Sau:    head ──→ [HD0002] ──→ [HD0003] ──→ NULL

Code:
  temp = head;           // Lưu địa chỉ HD0001
  head = head->next;     // head trỏ sang HD0002
  delete temp;           // Xóa HD0001
```

**Trường hợp 2: Xóa node giữa**
```
Trước:  head ──→ [HD0001] ──→ [HD0002*] ──→ [HD0003] ──→ NULL
                   prev         current     current->next
                                ↑ Xóa cái này

Sau:    head ──→ [HD0001] ──────────→ [HD0003] ──→ NULL

Code:
  prev->next = current->next;  // HD0001 trỏ thẳng sang HD0003
  delete current;              // Xóa HD0002
```

**Trường hợp 3: Xóa node cuối**
```
Trước:  head ──→ [HD0001] ──→ [HD0002] ──→ [HD0003*] ──→ NULL
                               prev       current
                                          ↑ Xóa cái này

Sau:    head ──→ [HD0001] ──→ [HD0002] ──→ NULL

Code:
  prev->next = current->next;  // = NULL
  delete current;
```

**Lưu ý quan trọng:**
```cpp
HuyDanhSachCTHD(temp->hd.dscthd);
```
- **Phải giải phóng danh sách chi tiết trước** khi xóa hóa đơn
- Nếu không → Rò rỉ bộ nhớ (memory leak)
- Thứ tự: Chi tiết → Hóa đơn

---

#### F. Hàm SinhSoHDTiepTheo() - Duyệt 2 cấp

**Code thực tế (HoaDon.cpp, dòng 230-254):**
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

**Phân tích duyệt 2 cấp:**

**Cấu trúc dữ liệu:**
```
DS_NHANVIEN
│
├─ nodes[0] (NV0001) ──→ dshd ──→ [HD0001] ──→ [HD0005] ──→ NULL
│
├─ nodes[1] (NV0002) ──→ dshd ──→ [HD0010] ──→ [HD0015] ──→ [HD0020] ──→ NULL
│
└─ nodes[2] (NV0005) ──→ dshd ──→ [HD0003] ──→ NULL
```

**Quá trình duyệt:**
```
i = 0 (NV0001):
  hd = HD0001 → so = 1, maxSo = max(0, 1) = 1
  hd = HD0005 → so = 5, maxSo = max(1, 5) = 5
  hd = NULL → Dừng

i = 1 (NV0002):
  hd = HD0010 → so = 10, maxSo = max(5, 10) = 10
  hd = HD0015 → so = 15, maxSo = max(10, 15) = 15
  hd = HD0020 → so = 20, maxSo = max(15, 20) = 20
  hd = NULL → Dừng

i = 2 (NV0005):
  hd = HD0003 → so = 3, maxSo = max(20, 3) = 20
  hd = NULL → Dừng

KẾT QUẢ: maxSo = 20
Số HD mới: HD0021
```

**Tại sao phải duyệt TẤT CẢ nhân viên?**
```
Vì hóa đơn phân tán ở từng nhân viên:
- NV0001 lập: HD0001, HD0005, HD0008
- NV0002 lập: HD0003, HD0010, HD0025  ← Có HD0025 (lớn nhất)
- NV0005 lập: HD0002

Nếu chỉ duyệt NV0001 → maxSo = 8 → HD0009 (TRÙNG với NV0002!)
Phải duyệt HẾT → maxSo = 25 → HD0026 ✅
```

**Độ phức tạp:**
```
O(n × m) trong đó:
  n = Số nhân viên (tối đa 500)
  m = Số hóa đơn trung bình mỗi nhân viên

Ví dụ: 100 nhân viên × 50 hóa đơn = 5,000 phép toán (rất nhanh)
```

---

#### G. Hàm LapHoaDonInterface() - Giao diện lập hóa đơn

**Logic xử lý chính (HoaDon.cpp, dòng 1500-2150):**

**Bước 1: Nhập loại hóa đơn**
```cpp
char loaiStr[2];
NhapChuoiTrongBang(x + 22, y + 8, loaiStr, 1, "");

if (loaiStr[0] == 'N' || loaiStr[0] == 'n') {
    loai = 'N';  // Nhập kho
}
else if (loaiStr[0] == 'X' || loaiStr[0] == 'x') {
    loai = 'X';  // Xuất kho
}
```

**Bước 2: Tự động sinh số hóa đơn**
```cpp
SinhSoHDTiepTheo(dsNV, soHD);
// Hiển thị số HD tự động
gotoxy(65, 4);
cout << soHD;
```

**Bước 3: Nhập từng chi tiết**
```cpp
while (dangNhapChiTiet) {
    // 1. Nhập mã vật tư
    NhapChuoiTrongBang(89, 4, maVT, MAX_MAVT - 1, "");
    
    // 2. Kiểm tra vật tư tồn tại
    treeVT vt = TimKiemVatTu(root, maVT);
    if (vt == NULL) {
        HienThiLoi("Ma vat tu khong ton tai!");
        continue;
    }
    
    // 3. Hiển thị tên và số lượng tồn
    gotoxy(65, 11);
    cout << vt->vt.TENVT;
    gotoxy(65, 12);
    cout << vt->vt.SoLuongTon;
    
    // 4. Nhập VAT, số lượng, đơn giá
    // ...
    
    // 5. Cập nhật số lượng tồn NGAY LẬP TỨC
    if (loai == 'N') {
        vt->vt.SoLuongTon += soLuong;  // Nhập → Tăng
    }
    else {
        if (vt->vt.SoLuongTon < soLuong) {
            HienThiLoi("Khong du so luong ton!");
            continue;
        }
        vt->vt.SoLuongTon -= soLuong;  // Xuất → Giảm
    }
    
    // 6. Thêm vào danh sách chi tiết tạm
    ThemChiTietHD(dscthd, maVT, soLuong, donGia, vat);
}
```

**Bước 4: Xử lý ESC (Hủy)**
```cpp
if (phimBamChiTiet == 27) {  // ESC
    // UNDO tất cả cập nhật số lượng tồn
    PTRCTHD ct = dscthd;
    while (ct != NULL) {
        treeVT vt = TimKiemVatTu(root, ct->cthd.MAVT);
        if (vt != NULL) {
            if (loai == 'N') {
                vt->vt.SoLuongTon -= ct->cthd.SoLuong;  // Trừ lại
            }
            else {
                vt->vt.SoLuongTon += ct->cthd.SoLuong;  // Cộng lại
            }
        }
        ct = ct->next;
    }
    
    // Giải phóng danh sách chi tiết
    HuyDanhSachCTHD(dscthd);
    return;
}
```

**Bước 5: Lưu hóa đơn (F10)**
```cpp
if (phimBamChiTiet == KEY_F10) {
    // Tạo hóa đơn mới
    PTRHD hdMoi = TaoHoaDon(soHD, NgayLap, loai);
    hdMoi->hd.dscthd = dscthd;
    
    // Thêm vào danh sách nhân viên
    ThemHoaDon(nv->dshd, hdMoi);
    
    HienThiThongBao("Lap hoa don thanh cong!", MAU_XANH);
}
```

**Điểm quan trọng:**
1. **Cập nhật số lượng tồn NGAY** khi nhập chi tiết (không đợi đến khi lưu)
2. **UNDO tất cả** nếu người dùng nhấn ESC
3. **Validate nghiêm ngặt:** Kiểm tra mã vật tư, số lượng tồn
4. **Hiển thị realtime:** Tên VT, SL tồn hiện tại

---

### 4.5. Kỹ thuật Cập nhật Số lượng tồn

**Quan trọng:** Khi thêm chi tiết hóa đơn, phải cập nhật số lượng tồn ngay lập tức.

```cpp
bool CapNhatSoLuongTon(treeVT root, const char* maVT, 
                       int soLuong, char loai) {
    // Tìm vật tư trong cây AVL
    VatTu* vt = TimVatTuTheoMa(root, maVT);
    if (vt == NULL) return false;
    
    if (loai == 'N') {
        // Nhập: TĂNG số lượng tồn
        vt->SoLuongTon += soLuong;
    } 
    else if (loai == 'X') {
        // Xuất: GIẢM số lượng tồn
        if (vt->SoLuongTon < soLuong) {
            // Không đủ hàng để xuất
            return false;
        }
        vt->SoLuongTon -= soLuong;
    }
    
    return true;
}
```

**Lưu ý:**
- Cập nhật ngay khi thêm chi tiết (F2)
- Nếu nhấn ESC (hủy), phải **UNDO** lại các cập nhật

---

## 5. KỸ THUẬT SINH MÃ TỰ ĐỘNG

### 5.1. Tại sao cần sinh mã tự động?

✅ **Tránh trùng lặp**: Đảm bảo mỗi mã là duy nhất
✅ **Tiện lợi**: Người dùng không phải nhập mã
✅ **Nhất quán**: Mã có định dạng chuẩn

### 5.2. Quy tắc sinh mã

| Loại | Định dạng | Ví dụ |
|------|-----------|-------|
| Vật tư | VT + 4 số | VT0001, VT0002... VT9999 |
| Nhân viên | NV + 4 số | NV0001, NV0002... NV9999 |
| Hóa đơn | HD + 4 số | HD0001, HD0002... HD9999 |

### 5.3. Thuật toán sinh mã Vật tư

```cpp
void SinhMaVTTiepTheo(treeVT root, char* maVT) {
    if (root == NULL) {
        // Cây rỗng → Mã đầu tiên
        strcpy(maVT, "VT0001");
        return;
    }
    
    // Bước 1: Tìm mã lớn nhất trong cây
    treeVT maxNode = root;
    while (maxNode->right != NULL) {
        maxNode = maxNode->right;  // Đi sang phải hết cỡ
    }
    
    // Bước 2: Lấy phần số từ mã lớn nhất
    // Ví dụ: "VT0025" → lấy "0025" → 25
    int soHienTai = atoi(maxNode->vt.MAVT + 2);
    
    // Bước 3: Tăng lên 1
    int soMoi = soHienTai + 1;
    
    // Bước 4: Format lại thành chuỗi "VT0026"
    sprintf(maVT, "VT%04d", soMoi);
    // %04d = in số với 4 chữ số, thêm số 0 phía trước
}
```

**Ví dụ:**
```
Cây có: VT0001, VT0005, VT0010, VT0023
         ↓
Node phải nhất: VT0023
         ↓
Lấy số: 23
         ↓
Tăng: 24
         ↓
Mã mới: VT0024
```

### 5.4. Lý thuyết: Định dạng chuỗi với sprintf

**sprintf** giống như **printf** nhưng ghi vào chuỗi thay vì màn hình.

```cpp
// Cú pháp
sprintf(chuoiDich, "định_dạng", giá_trị);

// Ví dụ
sprintf(maVT, "VT%04d", 25);
// Kết quả: maVT = "VT0025"

// %04d:
// % = bắt đầu format
// 0 = thêm số 0 phía trước
// 4 = tổng 4 chữ số
// d = số nguyên (decimal)
```

### 5.5. Thuật toán sinh mã Nhân viên

```cpp
void SinhMaNVTiepTheo(DS_NHANVIEN &ds, char* maNV) {
    if (ds.n == 0) {
        strcpy(maNV, "NV0001");
        return;
    }
    
    // Tìm mã lớn nhất trong mảng
    int maxSo = 0;
    for (int i = 0; i < ds.n; i++) {
        int soHienTai = atoi(ds.nodes[i]->MANV + 2);
        if (soHienTai > maxSo) {
            maxSo = soHienTai;
        }
    }
    
    // Mã mới = mã lớn nhất + 1
    sprintf(maNV, "NV%04d", maxSo + 1);
}
```

### 5.6. Thuật toán sinh Số hóa đơn

```cpp
void SinhSoHDTiepTheo(DS_NHANVIEN &ds, char* soHD) {
    int maxSo = 0;
    
    // Duyệt tất cả nhân viên
    for (int i = 0; i < ds.n; i++) {
        PTRHD hd = ds.nodes[i]->dshd;
        
        // Duyệt danh sách hóa đơn của nhân viên
        while (hd != NULL) {
            int soHienTai = atoi(hd->hd.SoHD + 2);
            if (soHienTai > maxSo) {
                maxSo = soHienTai;
            }
            hd = hd->next;
        }
    }
    
    sprintf(soHD, "HD%04d", maxSo + 1);
}
```

**Lưu ý:** Phải duyệt **TẤT CẢ** hóa đơn của **TẤT CẢ** nhân viên để tìm số lớn nhất.

---

## 6. KỸ THUẬT UNDO

### 6.1. UNDO là gì?

**UNDO** (hoàn tác) là khả năng hủy bỏ thao tác vừa thực hiện.

**Ví dụ:**
- Thêm VT0030 → Nhấn Ctrl+Z → Xóa VT0030
- Xóa NV0005 → Nhấn Ctrl+Z → Thêm lại NV0005
- Sửa tên "BÁNH" → "KẸO" → Ctrl+Z → "BÁNH"

### 6.2. Cấu trúc dữ liệu: Stack (Ngăn xếp)

**Stack** là cấu trúc LIFO (Last In, First Out) - Vào sau, ra trước.

```
           │     │
           │     │
  Push →   │ [3] │   ← Top (đỉnh)
           │ [2] │
           │ [1] │
           └─────┘
```

**Các thao tác:**
- **Push**: Thêm vào đỉnh
- **Pop**: Lấy ra từ đỉnh
- **Peek/Top**: Xem đỉnh (không lấy ra)

### 6.3. Template Stack cho UNDO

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
    int gioiHan;            // Giới hạn (mặc định 50)
    
public:
    void LuuThemMoi(T duLieuMoi);     // Lưu thao tác THÊM
    void LuuXoa(T duLieuBiXoa);       // Lưu thao tác XÓA
    void LuuSua(T duLieuCu, T duLieuMoi);  // Lưu thao tác SỬA
    bool LayHanhDong(UndoAction<T>& ketQua);  // Lấy để UNDO
    void XoaTatCa();                  // Xóa stack khi thoát
};
```

### 6.4. Cách hoạt động UNDO

#### Khi THÊM vật tư:
```cpp
// 1. Thêm vào cây AVL
ThemVatTu(root, "VT0030", "KẸO MÚT", "CÁI", 100);

// 2. Lưu vào Undo Stack
VATTU vtMoi = SaoChepVatTu(vt);
undoStack.LuuThemMoi(vtMoi);
```

#### Khi nhấn Ctrl+Z:
```cpp
// 1. Lấy hành động từ stack
UndoAction<VATTU> hanhDong;
undoStack.LayHanhDong(hanhDong);

// 2. Kiểm tra loại
if (hanhDong.loaiHanhDong == HANH_DONG_THEM) {
    // 3. UNDO THÊM = XÓA đi
    XoaVatTu(root, hanhDong.duLieuMoi.MAVT);
}
```

### 6.5. Session-based UNDO

**Session** = Phiên làm việc

```cpp
void MenuQuanLyVatTu(treeVT &root) {
    // Tạo Undo Stack KHI VÀO menu
    UndoStack<VATTU> undoVatTu;
    
    while (!thoat) {
        // Các thao tác Thêm/Xóa/Sửa
        // → Lưu vào undoVatTu
    }
    
    // Khi thoát (ESC) → Stack tự động bị hủy
}
```

**Lợi ích:**
- Mỗi chức năng có stack riêng
- Không bị xung đột giữa Vật tư và Nhân viên
- Thoát ra → Xóa stack → Không tốn bộ nhớ

---

## 7. CÂU HỎI THẦY CÓ THỂ HỎI

### 7.1. Câu hỏi về Vật Tư (Cây AVL)

#### Câu 1: Em giải thích cây AVL là gì?
**Trả lời:**
- Cây AVL là cây nhị phân tìm kiếm **tự cân bằng**
- Đặc điểm: Chiều cao 2 nhánh con chênh nhau không quá 1
- Được đặt tên theo 2 nhà khoa học: Adelson-Velsky và Landis (1962)
- Ưu điểm: Tìm kiếm, thêm, xóa đều O(log n) - rất nhanh

#### Câu 2: Tại sao dùng cây AVL cho vật tư mà không dùng mảng?
**Trả lời:**
- **Mảng**: Tìm kiếm O(n), thêm/xóa cần dịch chuyển → chậm
- **Cây AVL**: Tìm kiếm O(log n), thêm/xóa không cần dịch → nhanh
- **Số lượng vật tư nhiều** và **thay đổi thường xuyên** → Cây AVL phù hợp

#### Câu 3: Khi nào cần xoay cây? Có mấy loại xoay?
**Trả lời:**
- **Khi nào**: Sau khi thêm/xóa node, nếu hệ số cân bằng > 1 hoặc < -1
- **4 loại xoay**:
  1. **Left-Left (LL)**: Xoay phải
  2. **Right-Right (RR)**: Xoay trái
  3. **Left-Right (LR)**: Xoay trái rồi xoay phải
  4. **Right-Left (RL)**: Xoay phải rồi xoay trái

#### Câu 4: Hệ số cân bằng là gì? Tính thế nào?
**Trả lời:**
```cpp
Balance Factor = Height(Left) - Height(Right)

// Nếu BF > 1: Cây lệch trái
// Nếu BF < -1: Cây lệch phải
// Nếu -1 ≤ BF ≤ 1: Cây cân bằng
```

#### Câu 5: Em code hàm duyệt cây InOrder để lấy danh sách vật tư đã sắp xếp?
**Trả lời:**
```cpp
void DuyetInOrder(treeVT root, treeVT* arr, int &index) {
    if (root == NULL) return;
    
    DuyetInOrder(root->left, arr, index);   // Duyệt trái
    arr[index++] = root;                    // Xử lý node
    DuyetInOrder(root->right, arr, index);  // Duyệt phải
}
// Kết quả: Mảng arr chứa các node theo thứ tự tăng dần
```

### 7.2. Câu hỏi về Nhân Viên (Mảng Con Trỏ)

#### Câu 6: Tại sao dùng mảng con trỏ mà không dùng mảng thường?
**Trả lời:**
- **Mảng thường**: Lưu toàn bộ struct NHANVIEN (~80 bytes/nhân viên)
- **Mảng con trỏ**: Chỉ lưu địa chỉ (8 bytes trên x64)
- **Lợi ích**:
  - Sắp xếp nhanh hơn (chỉ đổi con trỏ, không copy dữ liệu)
  - Tiết kiệm bộ nhớ khi chưa đầy
  - Dễ dàng chia sẻ dữ liệu

#### Câu 7: Em giải thích cách sắp xếp nhân viên theo Tên + Họ?
**Trả lời:**
```cpp
int SoSanhNhanVien(NHANVIEN* nv1, NHANVIEN* nv2) {
    // Bước 1: So sánh TÊN trước
    int cmpTen = strcmp(nv1->TEN, nv2->TEN);
    if (cmpTen != 0) return cmpTen;
    
    // Bước 2: Nếu TÊN bằng nhau → so sánh HỌ
    return strcmp(nv1->HO, nv2->HO);
}
// Ví dụ: AN (NGUYỄN) < AN (TRẦN) < BÍCH (LÊ)
```

#### Câu 8: Tại sao giới hạn 500 nhân viên?
**Trả lời:**
- Theo yêu cầu đề bài: Cửa hàng nhỏ, không cần quá nhiều
- Mảng tĩnh dễ quản lý, không cần cấp phát động
- 500 là đủ lớn, không lãng phí bộ nhớ (500 * 8 bytes = 4KB)

### 7.3. Câu hỏi về Hóa Đơn (Danh Sách Liên Kết)

#### Câu 9: Tại sao dùng danh sách liên kết cho hóa đơn?
**Trả lời:**
- **Số lượng không xác định**: Không biết trước có bao nhiêu hóa đơn
- **Thêm dễ dàng**: Chỉ cần tạo node mới và nối vào
- **Tiết kiệm bộ nhớ**: Chỉ cấp phát khi cần
- **Phù hợp yêu cầu**: Mỗi nhân viên có danh sách riêng

#### Câu 10: Tại sao thêm hóa đơn vào đầu danh sách?
**Trả lời:**
- **Hiệu quả**: Thêm vào đầu O(1), thêm vào cuối O(n)
- **Hợp lý**: Hóa đơn mới nhất nên hiển thị trước
- **Code đơn giản**: Không cần duyệt đến cuối

#### Câu 11: Em giải thích cách xóa hóa đơn khỏi danh sách liên kết?
**Trả lời:**
```cpp
bool XoaHoaDon(PTRHD &head, const char* soHD) {
    if (head == NULL) return false;
    
    // Trường hợp 1: Xóa node đầu
    if (strcmp(head->hd.SoHD, soHD) == 0) {
        PTRHD tam = head;
        head = head->next;
        delete tam;
        return true;
    }
    
    // Trường hợp 2: Xóa node giữa hoặc cuối
    PTRHD truoc = head;
    PTRHD hienTai = head->next;
    
    while (hienTai != NULL) {
        if (strcmp(hienTai->hd.SoHD, soHD) == 0) {
            truoc->next = hienTai->next;  // Bỏ qua node hiện tại
            delete hienTai;
            return true;
        }
        truoc = hienTai;
        hienTai = hienTai->next;
    }
    
    return false;  // Không tìm thấy
}
```

### 7.4. Câu hỏi về Sinh Mã Tự Động

#### Câu 12: Em giải thích cách sinh mã vật tư tự động?
**Trả lời:**
```
Bước 1: Kiểm tra cây rỗng
   → Nếu rỗng: Mã = "VT0001"

Bước 2: Tìm node phải nhất (mã lớn nhất)
   → Ví dụ: "VT0025"

Bước 3: Lấy phần số
   → atoi("VT0025" + 2) = atoi("0025") = 25

Bước 4: Tăng lên 1
   → 25 + 1 = 26

Bước 5: Format lại
   → sprintf(maVT, "VT%04d", 26) = "VT0026"
```

#### Câu 13: Hàm sprintf dùng để làm gì?
**Trả lời:**
- **sprintf** = "string printf" - In vào chuỗi thay vì màn hình
- **Cú pháp**: `sprintf(dest, "format", values)`
- **Ví dụ**:
  ```cpp
  sprintf(maVT, "VT%04d", 5);  // maVT = "VT0005"
  // %04d: 4 chữ số, thêm 0 phía trước
  ```

### 7.5. Câu hỏi về UNDO

#### Câu 14: Em giải thích cách hoạt động của UNDO?
**Trả lời:**
```
1. Khi THÊM vật tư:
   - Thêm vào cây AVL
   - Lưu vào Undo Stack: LuuThemMoi(vtMoi)

2. Khi XÓA vật tư:
   - Lưu vào Stack trước: LuuXoa(vtCu)
   - Xóa khỏi cây AVL

3. Khi SỬA vật tư:
   - Lưu cả dữ liệu cũ và mới: LuuSua(vtCu, vtMoi)

4. Khi nhấn Ctrl+Z:
   - Lấy hành động từ Stack
   - Thực hiện ngược lại:
     + THÊM → XÓA
     + XÓA → THÊM lại
     + SỬA → Khôi phục dữ liệu cũ
```

#### Câu 15: Stack trong UNDO hoạt động thế nào?
**Trả lời:**
- **Stack** là cấu trúc LIFO (Last In First Out)
- **Push**: Thêm vào đỉnh
- **Pop**: Lấy ra từ đỉnh
- **Ví dụ**:
  ```
  Thêm VT1 → [VT1]
  Xóa VT2  → [VT2, VT1]
  Sửa VT3  → [VT3, VT2, VT1]
  
  Undo → Lấy VT3 (Undo sửa)
  Undo → Lấy VT2 (Undo xóa)
  Undo → Lấy VT1 (Undo thêm)
  ```

### 7.6. Câu hỏi tổng hợp

#### Câu 16: Em có thể so sánh 3 cấu trúc dữ liệu đã dùng?
**Trả lời:**

| Tiêu chí | Cây AVL (Vật tư) | Mảng Con Trỏ (Nhân viên) | DSLK (Hóa đơn) |
|----------|------------------|---------------------------|----------------|
| **Tìm kiếm** | O(log n) | O(n) | O(n) |
| **Thêm** | O(log n) | O(n) | O(1) |
| **Xóa** | O(log n) | O(n) | O(n) |
| **Sắp xếp** | Tự động | Linh hoạt | Không cần |
| **Bộ nhớ** | Động | Tĩnh | Động |
| **Phù hợp** | Tìm kiếm nhanh | Giới hạn, sắp xếp | Không xác định |

#### Câu 17: Nếu vật tư có 10,000 sản phẩm, tại sao cây AVL tốt hơn mảng?
**Trả lời:**
- **Mảng**: Tìm kiếm nhị phân O(log n) nhưng thêm/xóa O(n) do phải dịch chuyển
- **Cây AVL**: Tất cả O(log n) = ~13 bước cho 10,000 phần tử
- **Hiệu suất**:
  ```
  Tìm: 10,000/2 = 5,000 bước (Mảng) vs 13 bước (AVL)
  Thêm: 5,000 bước (Mảng) vs 13 bước (AVL)
  ```

#### Câu 18: Em có biết độ phức tạp thuật toán không? Giải thích?
**Trả lời:**
- **O(1)**: Hằng số - Thời gian không đổi
  - Ví dụ: Truy cập mảng arr[5]
- **O(log n)**: Logarit - Tăng chậm
  - Ví dụ: Tìm kiếm nhị phân, cây AVL
- **O(n)**: Tuyến tính - Tỷ lệ thuận
  - Ví dụ: Duyệt mảng, tìm kiếm tuần tự
- **O(n²)**: Bình phương - Tăng nhanh
  - Ví dụ: Sắp xếp nổi bọt

---

## 8. LỜI KẾT

### Tóm tắt kiến thức quan trọng:

1. **Cây AVL**: Tự cân bằng, tìm kiếm nhanh O(log n)
2. **Mảng Con Trỏ**: Linh hoạt sắp xếp, phù hợp số lượng giới hạn
3. **Danh Sách Liên Kết**: Động, thêm nhanh, không giới hạn
4. **Sinh Mã Tự Động**: Tìm max → Tăng → Format
5. **UNDO**: Stack LIFO, session-based

### Lời khuyên khi bảo vệ:

✅ **Hiểu rõ LÝ DO** chọn cấu trúc dữ liệu
✅ **Biết ƯU/NHƯỢC ĐIỂM** của mỗi cấu trúc
✅ **Code được** các hàm quan trọng (Thêm AVL, Sinh mã, UNDO)
✅ **Giải thích ĐƯỢC** độ phức tạp thuật toán
✅ **Tự tin**, nói chậm, rõ ràng

---

**Chúc em bảo vệ thành công! 🎓**

*Tài liệu được soạn ngày 10/01/2026*
