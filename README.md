# Tiểu luận Phân tích & Thiết kế Thuật toán — Đề 6: Chiến lược Giảm để trị

## 1. Thành viên & Phân công

| STT | Họ và tên | MSSV | Công việc phụ trách | Mức độ hoàn thành |

| 1 | **Phan Thành Trung** | 2551012020 | **Dạng 1 (Giảm một hằng số — 4 thuật toán):** Insertion Sort, Topological Sort (DFS & Kahn), Johnson–Trotter, Gray Code; thực nghiệm Sắp xếp chèn; LeetCode; viết báo cáo mục tương ứng & chuẩn bị slide. | 100% |
| 2 | **Nguyễn Hồng Phúc** | 2551012015 | **Dạng 2 (Giảm một hệ số — 4 thuật toán):** Binary Search, Fake-coin, Russian Peasant Multiplication, Josephus; thực nghiệm Binary Search vs Interpolation Search; LeetCode; quản lý GitHub, script đo/README & vẽ đồ thị `plots/`. | 100% |
| 3 | **Kongphachanh Chackkaphanh** | 255101N001 | **Dạng 3 (Giảm kích thước biến thiên — 3 thuật toán):** Euclid, Interpolation Search, Quickselect; thực nghiệm Quickselect vs Sort & Select; script sinh bộ dữ liệu `tests/`. | 100% |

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

## 3. Cách biên dịch và chạy code C++

Đứng từ thư mục `src/` (để code đọc đúng đường dẫn tương đối `../tests/` và xuất ra `../data/`):

```bash
cd src

# Dạng 1 (Trung)
g++ -O2 -std=c++17 insertion_sort.cpp -o insertion_sort && ./insertion_sort
g++ -O2 -std=c++17 topological_sort.cpp -o topological_sort && ./topological_sort
g++ -O2 -std=c++17 johnson_trotter.cpp -o johnson_trotter && ./johnson_trotter
g++ -O2 -std=c++17 gray_code.cpp -o gray_code && ./gray_code

# Dạng 2 (Phúc)
g++ -O2 -std=c++17 Binary_search.cpp -o binary_search && ./binary_search
g++ -O2 -std=c++17 fake_coin.cpp -o fake_coin && ./fake_coin
g++ -O2 -std=c++17 russian_peasant.cpp -o russian_peasant && ./russian_peasant
g++ -O2 -std=c++17 josephus.cpp -o josephus && ./josephus

# Dạng 3 (Phanh)
g++ -O2 -std=c++17 euclid.cpp -o euclid && ./euclid
g++ -O2 -std=c++17 interpolation_search.cpp -o interpolation_search && ./interpolation_search
g++ -O2 -std=c++17 quickselect.cpp -o quickselect && ./quickselect
```


## 4. Kết quả thực nghiệm & Vẽ lại biểu đồ

### Dữ liệu đầu ra (`data/`)
- `insertion_sort.csv`: Thời gian trung bình (ms), độ lệch chuẩn (`std`) và số phép so sánh của Insertion Sort trên 3 dạng dữ liệu (`sorted`, `random`, `reverse`) với $n \in [100, 50\,000]$.
- `binary_search.csv` & `interpolation_search.csv`: Thời gian tìm kiếm trung bình (ns) trên mảng đã sắp xếp với $n \in [100, 1\,000\,000]$.
- `quickselect.csv`: Thời gian trung bình (µs) so sánh Quickselect và Sort & Select với $n \in [100, 1\,000\,000].

### Cách vẽ lại biểu đồ (`plots/`)
Cài thư viện Python (nếu chưa có):

```bash
pip install pandas matplotlib
```

Chạy từ thư mục gốc của repo:

```bash
python plot_insertion.py
python plot_search.py
python plot_quickselect.py
```

Các biểu đồ được xuất tự động vào thư mục `plots/`:
- `plots/insertion_sort.png`
- `plots/binary_vs_interpolation.png`
- `plots/quickselect_vs_sort.png`

## 5. Kiểm chứng trên LeetCode (`src/leetcode/`)
- **Phan Thành Trung:** LeetCode 210 (*Course Schedule II*), LeetCode 89 (*Gray Code*)
- **Nguyễn Hồng Phúc:** LeetCode 704 (*Binary Search*), LeetCode 1823 (*Find the Winner of the Circular Game*)
- **Kongphachanh Chackkaphanh:** LeetCode 46 (*Permutations*), LeetCode 215 (*Kth Largest Element in an Array*)
