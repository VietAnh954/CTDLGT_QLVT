# Cấu trúc Dữ liệu & Giải thuật - Quản lý Vật tư

**Sinh viên thực hiện:** Nguyễn Việt Anh - PTITHCM

---

## 📋 Mục lục

- [Tổng quan dự án](#-tổng-quan-dự-án)
- [Công nghệ sử dụng](#-công-nghệ-sử-dụng)
- [Cấu trúc dữ liệu](#-cấu-trúc-dữ-liệu)
- [Kiến trúc hệ thống](#-kiến-trúc-hệ-thống)
- [Chức năng chính](#-chức-năng-chính)
- [Hướng dẫn cài đặt](#-hướng-dẫn-cài-đặt)
- [Hướng dẫn sử dụng](#-hướng-dẫn-sử-dụng)
- [Cấu trúc file dự án](#-cấu-trúc-file-dự-án)
- [Chi tiết implementation](#-chi-tiết-implementation)
- [Tài liệu tham khảo](#-tài-liệu-tham-khảo)

---

## 🎯 Tổng quan dự án

**Đồ án Quản lý Vật tư** là một ứng dụng console được phát triển bằng C++ nhằm quản lý hoạt động nhập xuất vật tư của cửa hàng. Dự án áp dụng các cấu trúc dữ liệu và giải thuật đã học trong môn Cấu trúc Dữ liệu & Giải thuật để giải quyết bài toán thực tế.

### Mục tiêu dự án

- Áp dụng các cấu trúc dữ liệu nâng cao: **Cây AVL**, **Mảng con trỏ**, **Danh sách liên kết đơn**
- Xây dựng hệ thống quản lý vật tư hoàn chỉnh với đầy đủ CRUD operations
- Thực hiện các thống kê, báo cáo phức tạp
- Lưu trữ và truy xuất dữ liệu từ file
- Xây dựng giao diện console thân thiện với người dùng

### Đặc điểm nổi bật

✅ **Cây AVL tự cân bằng** - Tối ưu tìm kiếm vật tư  
✅ **Menu thanh sáng** - Điều hướng bằng phím mũi tên  
✅ **Validation đầy đủ** - Kiểm tra dữ liệu nghiêm ngặt  
✅ **Lưu trữ file** - Dữ liệu persistent qua các phiên làm việc  
✅ **Thống kê đa dạng** - Báo cáo doanh thu, top vật tư  
✅ **Modular Code** - Tách file rõ ràng, dễ bảo trì  

---

## 💻 Công nghệ sử dụng

### Ngôn ngữ & Công cụ

- **Ngôn ngữ:** C++ (chuẩn C++11)
- **Compiler:** g++ (MinGW hoặc GCC)
- **IDE:** Visual Studio Code
- **OS:** Windows (sử dụng `windows.h` thay vì `dos.h`)

### Thư viện sử dụng

```cpp
#include <iostream>     // Input/Output cơ bản
#include <fstream>      // Đọc/ghi file
#include <string.h>     // Xử lý chuỗi
#include <windows.h>    // Console API (gotoxy, SetConsoleTextAttribute)
#include <conio.h>      // Xử lý phím bấm (getch, kbhit)
```

---

## 🗂️ Cấu trúc dữ liệu

### 1. Vật tư (AVL Tree)

**Cấu trúc dữ liệu:** Cây nhị phân tìm kiếm cân bằng AVL

```cpp
struct VATTU {
    char MAVT[11];        // Mã vật tư (C10) - Khóa chính
    char TENVT[51];       // Tên vật tư
    char DVT[11];         // Đơn vị tính (kg, cái, hộp, ...)
    int SoLuongTon;       // Số lượng tồn kho
    int height;           // Chiều cao node (cho AVL)
};

struct nodeVT {
    VATTU vt;             // Dữ liệu vật tư
    nodeVT *left;         // Con trái
    nodeVT *right;        // Con phải
};
```

**Lý do chọn AVL Tree:**
- Tìm kiếm nhanh O(log n) khi tra cứu vật tư theo mã
- Tự động cân bằng khi thêm/xóa
- Hỗ trợ duyệt cây InOrder để liệt kê vật tư theo thứ tự tên

**Các thao tác chính:**
- Thêm vật tư mới với cân bằng AVL
- Xóa vật tư (nếu không có trong hóa đơn)
- Tìm kiếm theo mã vật tư
- Cập nhật số lượng tồn khi nhập/xuất
- Duyệt cây để liệt kê hoặc thống kê

### 2. Nhân viên (Mảng con trỏ)

**Cấu trúc dữ liệu:** Danh sách tuyến tính - Mảng con trỏ (tối đa 500 nhân viên)

```cpp
struct NHANVIEN {
    char MANV[11];        // Mã nhân viên (NV0001) - Khóa chính
    char HO[31];          // Họ và tên đệm
    char TEN[21];         // Tên
    char PHAI[10];        // Giới tính: "NAM" hoặc "NU"
    PTRHD dshd;           // Con trỏ tới danh sách hóa đơn
};

struct DS_NHANVIEN {
    int n;                         // Số lượng nhân viên hiện tại
    NHANVIEN* nodes[MAX_NV];       // Mảng con trỏ (MAX_NV = 500)
};
```

**Đặc điểm:**
- Luôn sắp xếp tăng dần theo **TEN + HO** (tên trước, họ sau)
- Khi thêm nhân viên mới, tự động chèn đúng vị trí để duy trì thứ tự
- Mỗi nhân viên có một danh sách hóa đơn riêng

**Các thao tác chính:**
- Thêm nhân viên với sắp xếp tự động
- Xóa nhân viên (nếu không có hóa đơn)
- Tìm kiếm nhân viên theo mã
- Sinh mã nhân viên tự động (NV0001, NV0002, ...)

### 3. Hóa đơn (Linked List)

**Cấu trúc dữ liệu:** Danh sách liên kết đơn

```cpp
struct Date {
    int ngay;
    int thang;
    int nam;
};

struct HOADON {
    char SoHD[21];        // Số hóa đơn (C20) - Khóa chính
    Date NgayLap;         // Ngày lập hóa đơn
    char Loai;            // 'N' = Nhập, 'X' = Xuất
    PTRCTHD dscthd;       // Con trỏ tới danh sách chi tiết
};

struct nodeHD {
    HOADON hd;            // Dữ liệu hóa đơn
    nodeHD *next;         // Con trỏ node tiếp theo
};
```

**Đặc điểm:**
- Mỗi nhân viên quản lý một danh sách hóa đơn riêng
- Hóa đơn có thể là **Nhập (N)** hoặc **Xuất (X)**
- Mỗi hóa đơn chứa nhiều chi tiết vật tư

### 4. Chi tiết hóa đơn (Linked List)

**Cấu trúc dữ liệu:** Danh sách liên kết đơn

```cpp
struct CT_HOADON {
    char MAVT[11];        // Mã vật tư (khóa ngoại)
    int SoLuong;          // Số lượng nhập/xuất
    float DonGia;         // Đơn giá
    float VAT;            // % VAT (thuế)
};

struct nodeCTHD {
    CT_HOADON cthd;       // Dữ liệu chi tiết
    nodeCTHD *next;       // Con trỏ node tiếp theo
};
```

**Công thức tính:**
- **Thành tiền** = SoLuong × DonGia × (1 + VAT/100)
- **Tổng trị giá hóa đơn** = Σ Thành tiền của tất cả chi tiết

---

## 🏗️ Kiến trúc hệ thống

Dự án được tổ chức theo mô hình **Modular Programming** với sự tách biệt rõ ràng giữa các module:

```
┌─────────────────────────────────────────────┐
│              main.cpp                        │
│  (Điểm khởi đầu, vòng lặp chính)            │
└──────────────┬──────────────────────────────┘
               │
               ├─────────────┬─────────────┬────────────┬─────────────┐
               ▼             ▼             ▼            ▼             ▼
         ┌─────────┐   ┌─────────┐   ┌─────────┐  ┌──────────┐  ┌──────────┐
         │ VatTu   │   │NhanVien │   │ HoaDon  │  │ GiaoDien │  │XuLyFile  │
         │  .h/.cpp│   │ .h/.cpp │   │ .h/.cpp │  │  .h/.cpp │  │  .h/.cpp │
         └────┬────┘   └────┬────┘   └────┬────┘  └─────┬────┘  └─────┬────┘
              │             │             │             │             │
              └─────────────┴─────────────┴─────────────┴─────────────┘
                                        │
                                        ▼
                              ┌───────────────────┐
                              │   CauTruc.h       │
                              │ (Struct toàn cục) │
                              └─────────┬─────────┘
                                        │
                                        ▼
                                  ┌──────────┐
                                  │ mylib.h  │
                                  │(Console) │
                                  └──────────┘
```

### Chi tiết các module

| Module | File | Chức năng |
|--------|------|-----------|
| **Cấu trúc** | `CauTruc.h` | Định nghĩa tất cả struct dữ liệu |
| **Vật tư** | `VatTu.h`, `VatTu.cpp` | Quản lý cây AVL vật tư |
| **Nhân viên** | `NhanVien.h`, `NhanVien.cpp` | Quản lý mảng con trỏ nhân viên |
| **Hóa đơn** | `HoaDon.h`, `HoaDon.cpp` | Quản lý hóa đơn và chi tiết |
| **Giao diện** | `GiaoDien.h`, `GiaoDien.cpp` | Vẽ menu, khung, xử lý phím |
| **File I/O** | `XuLyFile.h`, `XuLyFile.cpp` | Đọc/ghi dữ liệu từ file |
| **Console** | `mylib.h` | Các hàm cơ bản (gotoxy, textcolor) |
| **Main** | `main.cpp` | Điểm khởi đầu, vòng lặp chính |

---

## ⚙️ Chức năng chính

### 1. Quản lý Vật tư

#### a) Nhập vật tư
- ✏️ **Thêm vật tư mới**
  - Tự động sinh mã vật tư (VT0001, VT0002, ...)
  - Nhập: Tên vật tư, Đơn vị tính, Số lượng tồn ban đầu
  - Kiểm tra trùng mã vật tư
  - Thêm vào cây AVL với cân bằng tự động

- 🗑️ **Xóa vật tư**
  - Chỉ được xóa nếu vật tư chưa xuất hiện trong hóa đơn nào
  - Cây AVL tự động cân bằng lại sau khi xóa

- ✏️ **Sửa thông tin vật tư**
  - Sửa tên vật tư, đơn vị tính
  - **Lưu ý:** Số lượng tồn chỉ thay đổi thông qua hóa đơn nhập/xuất

#### b) In danh sách vật tư
- Liệt kê tất cả vật tư theo thứ tự **tên tăng dần**
- Hiển thị: Mã VT | Tên vật tư | Đơn vị tính | Số lượng tồn
- Sử dụng thuật toán duyệt cây InOrder

### 2. Quản lý Nhân viên

#### a) Nhập nhân viên
- ✏️ **Thêm nhân viên mới**
  - Tự động sinh mã nhân viên (NV0001, NV0002, ...)
  - Nhập: Họ, Tên, Phái (NAM/NU)
  - Tự động sắp xếp theo **Tên + Họ** khi thêm
  - Kiểm tra các trường không được rỗng

- 🗑️ **Xóa nhân viên**
  - Chỉ được xóa nếu nhân viên chưa lập hóa đơn nào

- ✏️ **Sửa thông tin nhân viên**
  - Sửa họ, tên, phái
  - Tự động sắp xếp lại sau khi sửa

#### b) In danh sách nhân viên
- Liệt kê theo thứ tự **Tên tăng dần**, nếu trùng tên thì tăng theo **Họ**
- Hiển thị: Mã NV | Họ | Tên | Phái | Số hóa đơn đã lập

### 3. Lập Hóa đơn

#### a) Lập hóa đơn nhập (N)
```
Quy trình:
1. Nhập số hóa đơn, ngày lập
2. Chọn nhân viên lập hóa đơn
3. Thêm từng vật tư:
   - Chọn mã vật tư (từ danh sách hoặc nhập)
   - Nhập số lượng, đơn giá, % VAT
   - Tự động tính thành tiền
4. Lưu hóa đơn → Cập nhật SoLuongTon (TĂNG)
```

**Tự động:**
- Kiểm tra số hóa đơn không trùng
- Cập nhật số lượng tồn: `SoLuongTon += SoLuong`

#### b) Lập hóa đơn xuất (X)
```
Quy trình tương tự hóa đơn nhập, nhưng:
- Kiểm tra số lượng tồn có đủ không
- Nếu không đủ: Báo lỗi và hiển thị số lượng tồn hiện tại
- Lưu hóa đơn → Cập nhật SoLuongTon (GIẢM)
```

**Tự động:**
- Cập nhật số lượng tồn: `SoLuongTon -= SoLuong`
- Validation: Không cho xuất vượt quá số lượng tồn

#### c) Sửa/Xóa chi tiết hóa đơn
- ⚠️ **Chỉ được sửa/xóa khi đang lập hóa đơn**
- Sau khi lưu hóa đơn: Không được phép sửa/xóa (tính toàn vẹn dữ liệu)

### 4. In Hóa đơn

**Tra cứu theo số hóa đơn:**
```
=================================================================
                        HÓA ĐƠN [NHẬP/XUẤT]
=================================================================
Số HĐ:          HD20240101001
Ngày lập:       01/01/2024
Nhân viên:      Nguyễn Văn A
Loại:           Nhập/Xuất
-----------------------------------------------------------------
STT | Mã VT   | Tên vật tư        | SL  | Đơn giá  | VAT  | Thành tiền
-----------------------------------------------------------------
 1  | VT0001  | Xi măng           | 100 | 50,000   | 10%  | 5,500,000
 2  | VT0002  | Sắt thép          | 50  | 20,000   | 10%  | 1,100,000
-----------------------------------------------------------------
                             Tổng trị giá hóa đơn: 6,600,000 VNĐ
=================================================================
```

### 5. Thống kê

#### a) Hóa đơn trong khoảng thời gian
```
Nhập: Từ ngày (dd/mm/yyyy) → Đến ngày (dd/mm/yyyy)
```
**Kết xuất:**
```
===========================================================================
     BẢNG LIỆT KÊ CÁC HÓA ĐƠN TRONG KHOẢNG THỜI GIAN
            Từ ngày: 01/01/2024   Đến ngày: 31/01/2024
===========================================================================
Số HĐ          | Ngày lập    | Loại | Họ tên NV      | Trị giá hóa đơn
---------------------------------------------------------------------------
HD20240101001  | 01/01/2024  | N    | Nguyễn Văn A   | 6,600,000
HD20240102001  | 02/01/2024  | X    | Trần Thị B     | 3,300,000
...
---------------------------------------------------------------------------
                                      Tổng cộng:        9,900,000 VNĐ
===========================================================================
```

#### b) Top 10 vật tư có doanh thu cao nhất
```
Nhập: Từ ngày → Đến ngày
Chỉ tính hóa đơn XUẤT (X)
```
**Thuật toán:**
1. Duyệt tất cả hóa đơn xuất trong khoảng thời gian
2. Tính doanh thu từng vật tư: Σ (SoLuong × DonGia × (1 + VAT/100))
3. Sắp xếp giảm dần theo doanh thu
4. Lấy 10 vật tư đầu tiên

**Kết xuất:**
```
===========================================================================
         TOP 10 VẬT TƯ CÓ DOANH THU CAO NHẤT
            Từ ngày: 01/01/2024   Đến ngày: 31/12/2024
===========================================================================
STT | Mã VT   | Tên vật tư           | Tổng số lượng bán | Doanh thu
---------------------------------------------------------------------------
 1  | VT0001  | Xi măng              | 1,000             | 55,000,000
 2  | VT0003  | Sơn nước             | 500               | 30,000,000
...
===========================================================================
```

#### c) Doanh thu theo tháng trong năm
```
Nhập: Năm (yyyy)
```
**Kết xuất:**
```
=======================================================
       BẢNG THỐNG KÊ DOANH THU NĂM 2024
=======================================================
  THÁNG           DOANH THU
-------------------------------------------------------
  01/2024         15,000,000 VNĐ
  02/2024         18,000,000 VNĐ
  03/2024         12,000,000 VNĐ
  ...
-------------------------------------------------------
  TỔNG CỘNG:      180,000,000 VNĐ
=======================================================
```

### 6. Lưu trữ dữ liệu

**Tự động lưu vào các file:**
- `data_vattu.txt` - Danh sách vật tư
- `data_nhanvien.txt` - Danh sách nhân viên
- `data_hoadon.txt` - Tất cả hóa đơn và chi tiết

**Định dạng file:**
- Mỗi dòng chứa một record
- Các trường ngăn cách bởi delimiter (ví dụ: `|`)
- Hỗ trợ Unicode UTF-8 (tiếng Việt có dấu)

**Tính năng:**
- Tự động đọc dữ liệu khi khởi động chương trình
- Tự động lưu khi thoát chương trình
- Có thể lưu thủ công bất kỳ lúc nào

---

## 📦 Hướng dẫn cài đặt

### Yêu cầu hệ thống

- **OS:** Windows 7/8/10/11
- **Compiler:** g++ (MinGW hoặc GCC)
- **IDE:** Visual Studio Code (khuyến nghị)
- **RAM:** Tối thiểu 2GB

### Bước 1: Cài đặt công cụ

#### Cài đặt g++ (MinGW)
```bash
# Tải MinGW tại: https://sourceforge.net/projects/mingw/
# Hoặc sử dụng MSYS2: https://www.msys2.org/
```

#### Cài đặt VS Code
```bash
# Tải tại: https://code.visualstudio.com/
# Extension khuyến nghị:
# - C/C++ (Microsoft)
# - Code Runner
```

### Bước 2: Clone/Download dự án

```bash
# Clone repository (nếu có)
git clone <repository-url>

# Hoặc download ZIP và giải nén
```

### Bước 3: Biên dịch chương trình

**Cách 1: Biên dịch từng file**
```bash
g++ -o QLVT.exe main.cpp VatTu.cpp NhanVien.cpp HoaDon.cpp XuLyFile.cpp GiaoDien.cpp -std=c++11
```

**Cách 2: Biên dịch tất cả file .cpp**
```bash
g++ -o QLVT.exe *.cpp -std=c++11
```

**Cách 3: Sử dụng Makefile (nếu có)**
```bash
make
```

### Bước 4: Chạy chương trình

```bash
# Windows CMD/PowerShell
QLVT.exe

# Git Bash/Terminal
./QLVT.exe
```

---

## 📖 Hướng dẫn sử dụng

### Khởi động chương trình

1. Chạy file `QLVT.exe`
2. Màn hình sẽ hiển thị **Menu chính** với các tùy chọn

### Điều hướng menu

- **↑/↓**: Di chuyển lên/xuống trong menu
- **←/→**: Di chuyển trái/phải (nếu có)
- **ENTER**: Chọn mục menu
- **ESC**: Thoát/Quay lại menu trước

### Menu chính

```
╔═══════════════════════════════════════════════╗
║      HỆ THỐNG QUẢN LÝ VẬT TƯ                ║
╠═══════════════════════════════════════════════╣
║  1. Quản lý Vật tư                           ║
║  2. Quản lý Nhân viên                        ║
║  3. Lập Hóa đơn                              ║
║  4. Tra cứu & In                             ║
║  5. Thống kê & Báo cáo                       ║
║  6. Lưu dữ liệu                              ║
║  7. Thoát                                    ║
╚═══════════════════════════════════════════════╝
```

### Luồng làm việc đề xuất

```
1. Khởi động chương trình → Dữ liệu tự động load từ file
                            ↓
2. Nhập danh sách Vật tư (nếu lần đầu sử dụng)
                            ↓
3. Nhập danh sách Nhân viên
                            ↓
4. Lập Hóa đơn nhập → Số lượng tồn tự động tăng
                            ↓
5. Lập Hóa đơn xuất → Số lượng tồn tự động giảm
                            ↓
6. Tra cứu/In hóa đơn → Xem chi tiết từng hóa đơn
                            ↓
7. Thống kê → Top vật tư, doanh thu theo tháng
                            ↓
8. Lưu dữ liệu → Ghi vào file
                            ↓
9. Thoát chương trình → Tự động lưu (nếu cấu hình)
```

---

## 📂 Cấu trúc file dự án

```
QLVT_demo1/
│
├── 📄 main.cpp                    # Hàm main, vòng lặp chính
├── 📄 mylib.h                     # Thư viện console (gotoxy, textcolor)
│
├── 📄 CauTruc.h                   # Định nghĩa tất cả struct
│
├── 📄 VatTu.h                     # Khai báo hàm xử lý vật tư
├── 📄 VatTu.cpp                   # Implement cây AVL vật tư
│
├── 📄 NhanVien.h                  # Khai báo hàm xử lý nhân viên
├── 📄 NhanVien.cpp                # Implement mảng con trỏ nhân viên
│
├── 📄 HoaDon.h                    # Khai báo hàm xử lý hóa đơn
├── 📄 HoaDon.cpp                  # Implement danh sách liên kết hóa đơn
│
├── 📄 GiaoDien.h                  # Khai báo hàm giao diện
├── 📄 GiaoDien.cpp                # Implement menu, khung, phím bấm
│
├── 📄 XuLyFile.h                  # Khai báo hàm đọc/ghi file
├── 📄 XuLyFile.cpp                # Implement file I/O
│
├── 📄 Undo.h                      # Cấu trúc hỗ trợ Undo (nếu có)
│
├── 📄 data_vattu.txt              # File lưu dữ liệu vật tư
├── 📄 data_nhanvien.txt           # File lưu dữ liệu nhân viên
├── 📄 data_hoadon.txt             # File lưu dữ liệu hóa đơn
│
├── 📄 plan.txt                    # Kế hoạch phát triển dự án
├── 📄 README.md                   # File này
│
└── 📁 li_thuyet/                  # Thư mục tài liệu
    ├── debai.txt                  # Đề bài chi tiết
    ├── khaibao.txt                # Khai báo cấu trúc theo đề
    ├── CODE_CHI_TIET.md           # Giải thích code chi tiết
    ├── GIAI_THICH_KY_THUAT.md     # Giải thích kỹ thuật
    ├── BAO_CAO_FIX_LOI_KHOANG_TRANG.md  # Báo cáo fix lỗi
    ├── DSTT_FILE.CPP              # Code mẫu DSTT
    ├── DSTT_FILE - MangConTro.CPP # Code mẫu mảng con trỏ
    ├── mylib.h                    # Thư viện console mẫu
    └── *.pdf                      # Tài liệu tham khảo
```

---

## 🔍 Chi tiết Implementation

### 1. Cây AVL - Vật tư

#### Các thao tác cân bằng

**Rotation operations:**
```cpp
// Xoay phải (Right Rotation)
treeVT XoayPhai(treeVT y) {
    treeVT x = y->left;
    treeVT T2 = x->right;
    
    x->right = y;
    y->left = T2;
    
    // Cập nhật chiều cao
    y->vt.height = Max(LayChieuCao(y->left), LayChieuCao(y->right)) + 1;
    x->vt.height = Max(LayChieuCao(x->left), LayChieuCao(x->right)) + 1;
    
    return x;
}

// Xoay trái (Left Rotation) - tương tự
```

**4 trường hợp mất cân bằng:**
1. **Left-Left (LL):** Xoay phải tại node gốc
2. **Right-Right (RR):** Xoay trái tại node gốc
3. **Left-Right (LR):** Xoay trái tại con trái, sau đó xoay phải tại gốc
4. **Right-Left (RL):** Xoay phải tại con phải, sau đó xoay trái tại gốc

#### Tìm kiếm trong AVL

**Độ phức tạp:** O(log n)

```cpp
treeVT TimKiemVatTu(treeVT root, const char* maVT) {
    if (root == NULL) return NULL;
    
    int cmp = strcmp(maVT, root->vt.MAVT);
    if (cmp == 0) return root;          // Tìm thấy
    if (cmp < 0) return TimKiemVatTu(root->left, maVT);   // Tìm bên trái
    return TimKiemVatTu(root->right, maVT);                // Tìm bên phải
}
```

### 2. Sắp xếp Nhân viên

**Thuật toán:** Insertion Sort (sắp xếp chèn khi thêm)

```cpp
int SoSanhNhanVien(NHANVIEN* nv1, NHANVIEN* nv2) {
    // So sánh Tên trước
    int cmpTen = strcmp(nv1->TEN, nv2->TEN);
    if (cmpTen != 0) return cmpTen;
    
    // Nếu trùng Tên, so sánh Họ
    return strcmp(nv1->HO, nv2->HO);
}
```

**Khi thêm nhân viên:**
1. Tìm vị trí chèn sao cho danh sách vẫn sắp xếp
2. Dịch các phần tử sau về phía sau
3. Chèn nhân viên mới vào vị trí tìm được

### 3. Xử lý File

#### Định dạng file Vật tư
```
VT0001|Xi măng|Bao|150
VT0002|Sắt thép|Tấn|20
VT0003|Sơn nước|Thùng|50
```

#### Định dạng file Nhân viên
```
NV0001|Nguyễn Văn|An|NAM
NV0002|Trần Thị|Bình|NU
```

#### Định dạng file Hóa đơn
```
[HOADON]
HD001|01|01|2024|N|NV0001
[CTHD]
VT0001|100|50000|10
VT0002|50|20000|10
[END]
[HOADON]
HD002|02|01|2024|X|NV0002
[CTHD]
VT0001|20|55000|10
[END]
```

### 4. Giao diện Console

#### Vẽ khung bảng
```cpp
void VeKhung(int x, int y, int width, int height) {
    // Góc và cạnh
    // ╔═══╗
    // ║   ║
    // ╚═══╝
}
```

#### Menu thanh sáng
```cpp
void HienThiMenuThanhSang(const char* menu[], int soLuong, int luaChon) {
    for (int i = 0; i < soLuong; i++) {
        if (i == luaChon) {
            textcolor(MAU_TRANG_SANG);     // Highlight
            textbackground(MAU_XANH_DUONG);
        } else {
            textcolor(MAU_TRANG);
            textbackground(MAU_DEN);
        }
        gotoxy(x, y + i);
        printf("  %s  ", menu[i]);
    }
}
```

### 5. Validation & Error Handling

**Kiểm tra dữ liệu đầu vào:**
- Mã vật tư/nhân viên không trùng
- Tên, họ không rỗng
- Số lượng > 0
- Ngày tháng hợp lệ (1-31, 1-12, năm > 1900)
- Loại hóa đơn chỉ nhận 'N' hoặc 'X'

**Xử lý lỗi:**
- Hiển thị thông báo lỗi rõ ràng
- Yêu cầu nhập lại nếu dữ liệu không hợp lệ
- Không cho phép thao tác nếu vi phạm ràng buộc

---

## 🎓 Kiến thức áp dụng

### Cấu trúc dữ liệu

| Cấu trúc | Ứng dụng | Độ phức tạp |
|----------|----------|-------------|
| **AVL Tree** | Quản lý vật tư | Tìm kiếm: O(log n) |
| **Mảng con trỏ** | Quản lý nhân viên | Truy cập: O(1), Tìm kiếm: O(n) |
| **Linked List** | Hóa đơn, chi tiết | Thêm/Xóa: O(1) |

### Giải thuật

- **Cân bằng cây AVL:** 4 loại Rotation (LL, RR, LR, RL)
- **Sắp xếp:** Insertion Sort khi thêm nhân viên
- **Tìm kiếm:** Binary Search trên cây AVL
- **Duyệt cây:** InOrder (để sắp xếp), PreOrder (để lưu file)

### Kỹ thuật lập trình

- **Modular Programming:** Tách file .h và .cpp
- **Memory Management:** Quản lý bộ nhớ động với `new` và `delete`
- **File I/O:** Đọc/ghi file văn bản
- **Console Programming:** Vẽ giao diện, xử lý phím bấm
- **String Processing:** Xử lý chuỗi với `string.h`

---

## 🐛 Xử lý lỗi & Debug

### Lỗi thường gặp

#### 1. Lỗi biên dịch
```
Error: 'gotoxy' was not declared in this scope
```
**Giải pháp:** Kiểm tra `#include "mylib.h"` và đảm bảo `windows.h` được include

#### 2. Lỗi runtime
```
Segmentation fault (core dumped)
```
**Nguyên nhân:** Truy cập con trỏ NULL hoặc vùng nhớ không hợp lệ  
**Giải pháp:** Kiểm tra khởi tạo con trỏ trước khi sử dụng

#### 3. Lỗi logic
```
Số lượng tồn bị âm sau khi xuất
```
**Nguyên nhân:** Không kiểm tra số lượng tồn trước khi xuất  
**Giải pháp:** Thêm validation trong hàm lập hóa đơn xuất

### Công cụ Debug

**Sử dụng gdb:**
```bash
g++ -g -o QLVT.exe *.cpp -std=c++11
gdb QLVT.exe
```

**Debug trong VS Code:**
- Đặt breakpoint tại dòng cần debug
- Nhấn F5 để bắt đầu debug
- Sử dụng Step Over (F10), Step Into (F11)

---

## 📊 Đánh giá & Kết quả

### Ưu điểm đạt được

✅ **Cấu trúc dữ liệu chính xác:** Đúng theo yêu cầu đề bài  
✅ **Giao diện thân thiện:** Menu thanh sáng, dễ sử dụng  
✅ **Code sạch:** Tách file rõ ràng, dễ đọc, dễ bảo trì  
✅ **Validation đầy đủ:** Kiểm tra dữ liệu nghiêm ngặt  
✅ **Hiệu năng tốt:** AVL Tree tìm kiếm O(log n)  
✅ **Lưu trữ persistent:** Dữ liệu không bị mất khi thoát  

### Hạn chế

⚠️ **Chỉ chạy trên Windows:** Sử dụng `windows.h`  
⚠️ **Console UI:** Không có giao diện đồ họa  
⚠️ **Số lượng nhân viên giới hạn:** Tối đa 500  
⚠️ **Không hỗ trợ Unicode đầy đủ:** Một số ký tự đặc biệt có thể bị lỗi  

### Hướng phát triển

🔮 **Tính năng mở rộng:**
- Backup/Restore dữ liệu
- Export báo cáo ra Excel/PDF
- Phân quyền người dùng (Admin, User)
- Tìm kiếm nâng cao (fuzzy search)
- Undo/Redo thao tác

🔮 **Cải thiện kỹ thuật:**
- Chuyển sang database (SQLite)
- Xây dựng GUI với Qt hoặc Windows Forms
- Hỗ trợ đa nền tảng (Linux, macOS)
- Viết Unit Tests

---

## 📚 Tài liệu tham khảo

### Sách & Giáo trình

1. **Cấu trúc Dữ liệu và Giải thuật** - Đỗ Xuân Lôi (PTITHCM)
2. **Introduction to Algorithms** - Thomas H. Cormen (CLRS)
3. **Data Structures and Algorithm Analysis in C++** - Mark Allen Weiss

### Tài liệu trong dự án

- [CODE_CHI_TIET.md](li_thuyet/CODE_CHI_TIET.md) - Giải thích code chi tiết
- [GIAI_THICH_KY_THUAT.md](li_thuyet/GIAI_THICH_KY_THUAT.md) - Giải thích kỹ thuật
- [BAO_CAO_FIX_LOI_KHOANG_TRANG.md](li_thuyet/BAO_CAO_FIX_LOI_KHOANG_TRANG.md) - Báo cáo fix lỗi
- [debai.txt](li_thuyet/debai.txt) - Đề bài gốc

### Website tham khảo

- [GeeksforGeeks - AVL Tree](https://www.geeksforgeeks.org/avl-tree-set-1-insertion/)
- [VisuAlgo - Data Structure Visualization](https://visualgo.net/)
- [CP-Algorithms](https://cp-algorithms.com/)

---

## 👨‍💻 Thông tin tác giả

**Sinh viên:** Nguyễn Việt Anh  
**Trường:** Học viện Công nghệ Bưu chính Viễn thông (PTITHCM)  
**Môn học:** Cấu trúc Dữ liệu & Giải thuật  
**Đề tài:** Quản lý Vật tư  

---

## 📞 Liên hệ & Hỗ trợ

Nếu bạn có câu hỏi hoặc gặp vấn đề khi sử dụng, vui lòng:
- Tạo Issue trên repository
- Liên hệ email: [email của bạn]
- Hoặc comment trực tiếp trong code

---

## 📝 License

Dự án này được phát triển cho mục đích học tập tại PTITHCM.  
Mã nguồn có thể được sử dụng cho mục đích tham khảo và học tập.

---

## 🙏 Lời cảm ơn

Cảm ơn:
- Giảng viên hướng dẫn môn Cấu trúc Dữ liệu & Giải thuật
- Các bạn trong nhóm đã hỗ trợ và đóng góp ý kiến
- Cộng đồng lập trình C++ Việt Nam

---

**© 2024 - Nguyễn Việt Anh - PTITHCM**
