# Tiểu luận Phân tích & Thiết kế Thuật toán — Đề 6: Chiến lược Giảm để trị

> **Thông tin kho mã chốt nộp bài**
> - **Nhóm thực hiện:** Nhóm 3
> - **GitHub:** `https://github.com/phuchongnguyen2007nhp-collab/PT_Va_TKTT_De6_GiamDeTri`
> - **Mã Commit chốt phiên bản:** 

---

## 1. Thành viên & Phân công

| STT | Họ và tên | MSSV | Công việc phụ trách | Mức độ hoàn thành |
| :-: | :--- | :---: | :--- | :---: |
| 1 | **Phan Thành Trung** | 2551012020 | **Dạng 1 (Giảm một hằng số — 4 thuật toán):** Insertion Sort, Topological Sort (DFS & Kahn), Johnson–Trotter, Gray Code; thực nghiệm Sắp xếp chèn; LeetCode; viết báo cáo mục tương ứng & chuẩn bị slide. | 100% |
| 2 | **Nguyễn Hồng Phúc** | 2551012015 | **Dạng 2 (Giảm một hệ số — 4 thuật toán):** Binary Search, Fake-coin, Russian Peasant Multiplication, Josephus; thực nghiệm Binary Search vs Interpolation Search; LeetCode; quản lý GitHub, script đo/README & vẽ đồ thị `plots/`. | 100% |
| 3 | **Kongphachanh Chackkaphanh** | 255101N001 | **Dạng 3 (Giảm kích thước biến thiên — 3 thuật toán):** Euclid, Interpolation Search, Quickselect; thực nghiệm Quickselect vs Sort & Select; script sinh bộ dữ liệu `tests/`. | 100% |

---

## 2. Cấu trúc thư mục

```text
PT_Va_TKTT_De6_GiamDeTri/
├── src/          # Mã nguồn C++ của các giải thuật và thư mục leetcode/
├── tests/        # Script gen_tests.cpp (SEED = 42) và bộ file dữ liệu .txt
├── data/         # File kết quả thực nghiệm (.csv)
├── plots/        # Biểu đồ thực nghiệm (.png)
├── report/       # Báo cáo tiểu luận (.pdf)
├── slide/        # Slide thuyết trình
└── plot_*.py     # Script Python (pandas, matplotlib) vẽ biểu đồ từ data/*.csv
```

---

## 3. Cách biên dịch và chạy code C++ (Developer Command Prompt for VS)


### Bước 1: Vào thư mục gốc và kiểm tra đúng commit nộp bài
```cmd
cd /d D:\github\PT-Va-TKTT\PT_Va_TKTT_De6_GiamDeTri
git log -1 --oneline
```

### Bước 2: Biên dịch và chạy thực nghiệm từ thư mục `src/`
Đứng từ thư mục `src/` để code đọc đúng đường dẫn tương đối `../tests/` và xuất ra `../data/`:

```cmd
cd src

:: --- NHÓM A: 4 bài thực nghiệm so sánh chính (xuất dữ liệu .csv) ---
cl /O2 /std:c++17 /EHsc insertion_sort.cpp && insertion_sort.exe
cl /O2 /std:c++17 /EHsc Binary_search.cpp && Binary_search.exe
cl /O2 /std:c++17 /EHsc interpolation_search.cpp && interpolation_search.exe
cl /O2 /std:c++17 /EHsc quickselect.cpp && quickselect.exe

:: --- NHÓM B: Các thuật toán còn lại (kiểm thử nội bộ) ---
:: Dạng 1 (Trung)
cl /O2 /std:c++17 /EHsc topological_sort.cpp && topological_sort.exe
cl /O2 /std:c++17 /EHsc johnson_trotter.cpp && johnson_trotter.exe
cl /O2 /std:c++17 /EHsc gray_code.cpp && gray_code.exe

:: Dạng 2 (Phúc)
cl /O2 /std:c++17 /EHsc fake_coin.cpp && fake_coin.exe
cl /O2 /std:c++17 /EHsc russian_peasant.cpp && russian_peasant.exe
cl /O2 /std:c++17 /EHsc josephus.cpp && josephus.exe

:: Dạng 3 (Phanh)
cl /O2 /std:c++17 /EHsc euclid.cpp && euclid.exe
```

*(Ghi chú: Nếu chạy bằng trình biên dịch `g++` trên Linux/macOS/Git Bash hoặc MSYS2, thay `cl /O2 /std:c++17 /EHsc <file>.cpp` thành `g++ -O2 -std=c++17 <file>.cpp -o <file>` và chạy `./<file>`.)*

---

## 4. Kết quả thực nghiệm & Vẽ lại biểu đồ

### Dữ liệu đầu ra (`data/`)
- `insertion_sort.csv`: Thời gian trung bình (ms), độ lệch chuẩn (`std`) và số phép so sánh của Insertion Sort trên 3 dạng dữ liệu (`sorted`, `random`, `reverse`) với $n \in [100, 50\,000]$.
- `binary_search.csv` & `interpolation_search.csv`: Thời gian tìm kiếm trung bình (ns) trên mảng đã sắp xếp với $n \in [100, 1\,000\,000]$.
- `quickselect.csv`: Thời gian trung bình (µs) so sánh Quickselect và Sort & Select với $n \in [100, 1\,000\,000]$.

### Cách vẽ lại biểu đồ (`plots/`)
Cài thư viện Python (nếu chưa có):

```cmd
pip install pandas matplotlib
```

Quay lại **thư mục gốc của repo** (`cd ..`) và chạy:

```cmd
python plot_insertion.py
python plot_search.py
python plot_quickselect.py
```

Các biểu đồ được xuất tự động vào thư mục `plots/`:
- `plots/insertion_sort.png`
- `plots/binary_vs_interpolation.png`
- `plots/quickselect_vs_sort.png`

---

## 5. Kiểm chứng trên LeetCode (`src/leetcode/`)
- **Phan Thành Trung:** LeetCode 210 (*Course Schedule II*), LeetCode 89 (*Gray Code*)
- **Nguyễn Hồng Phúc:** LeetCode 704 (*Binary Search*), LeetCode 1823 (*Find the Winner of the Circular Game*)
- **Kongphachanh Chackkaphanh:** LeetCode 46 (*Permutations*)
