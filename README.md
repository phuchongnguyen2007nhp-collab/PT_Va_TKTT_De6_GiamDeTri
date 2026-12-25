# Tiểu luận Phân tích & Thiết kế Thuật toán — Đề 6: Chiến lược Giảm để trị

## 1. Thành viên & Phân công
- **Nguyễn Hồng Phúc** — Dạng 2 (Giảm một hệ số): Binary Search, Fake-coin, Russian Peasant Multiplication, Josephus.
- **Trung** — Dạng 1 (Giảm một hằng số): Insertion Sort, Topological Sort (DFS & Kahn), Johnson–Trotter, Gray Code.
- **Phanh** — Dạng 3 (Giảm kích thước biến thiên): Euclid, Interpolation Search, Quickselect.

## 2. Cấu trúc thư mục
PT_Va_TKTT_De6_GiamDeTri/
- src/          : Mã nguồn C++ của các giải thuật và thư mục leetcode/
- tests/        : Script gen_tests.cpp (SEED = 42) và 24 file dữ liệu .txt
- data/         : File kết quả thực nghiệm (.csv)
- plots/        : Biểu đồ thực nghiệm (.png)
- report/       : Báo cáo tiểu luận (.pdf)
- slide/        : Slide thuyết trình
- plot_*.py     : Script Python (matplotlib) vẽ biểu đồ từ data/*.csv

## 3. Cách biên dịch và chạy code C++
Đứng từ thư mục `src/` (để code đọc đúng đường dẫn tương đối `../tests/` và xuất ra `../data/`):

    cd src
    g++ -O2 Binary_search.cpp -o binary_search && ./binary_search
    g++ -O2 fake_coin.cpp -o fake_coin && ./fake_coin
    g++ -O2 russian_peasant.cpp -o russian_peasant && ./russian_peasant
    g++ -O2 josephus.cpp -o josephus && ./josephus
    g++ -O2 euclid.cpp -o euclid && ./euclid
    g++ -O2 interpolation_search.cpp -o interpolation_search && ./interpolation_search
    g++ -O2 quickselect.cpp -o quickselect && ./quickselect

## 4. Cách vẽ lại biểu đồ thực nghiệm
Cài thư viện Python (nếu chưa có):

    pip install pandas matplotlib

Chạy từ thư mục gốc của repo:

    python plot_search.py
    python plot_quickselect.py
    python plot_insertion.py

## 5. Kiểm chứng trên LeetCode (`src/leetcode/`)
- **Phúc:** LeetCode 704 (Binary Search), LeetCode 1823 (Find the Winner of the Circular Game)
- **Trung:** LeetCode 210 (Course Schedule II), LeetCode 89 (Gray Code)
- **Phanh:** LeetCode 46 (Permutations), LeetCode 215 (Kth Largest Element in an Array)
