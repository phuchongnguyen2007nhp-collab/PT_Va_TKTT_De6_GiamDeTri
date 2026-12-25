#include <iostream>
#include <vector>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;
using namespace std::chrono;

// Thuat toan Tim kiem noi suy (Interpolation Search)
int interpolationSearch(const vector<int>& A, int x, long long& comparisons) {
    int low = 0;
    int high = (int)A.size() - 1;

    while (low <= high && x >= A[low] && x <= A[high]) {
        if (low == high) {
            comparisons++;
            if (A[low] == x) return low;
            return -1;
        }
        // Cong thuc noi suy dung long long de tranh tran so
        int pos = low + (int)(((long long)(x - A[low]) * (high - low)) / (A[high] - A[low]));

        comparisons++; // Dem phep so sanh voi A[pos]
        if (A[pos] == x) return pos;
        if (A[pos] < x) low = pos + 1;
        else high = pos - 1;
    }
    return -1;
}

vector<int> loadTestFile(const string& filename) {
    ifstream in(filename);
    if (!in.is_open()) {
        cout << "Loi: Khong mo duoc file " << filename << "\n";
        return {};
    }
    int n;
    in >> n;
    vector<int> A(n);
    for (int i = 0; i < n; i++) in >> A[i];
    in.close();
    return A;
}

int main() {
    // 1. KIEM THU NOI BO
    cout << "=== KIEM THU NOI BO: INTERPOLATION SEARCH ===\n";
    vector<int> testArr = { 10, 20, 30, 40, 50, 60, 70 };
    long long dummyComps = 0;
    int r1 = interpolationSearch(testArr, 50, dummyComps);
    int r2 = interpolationSearch(testArr, 25, dummyComps);

    cout << "Test 1 (tim x = 50): Ket qua = " << r1 << " | Mong doi = 4  -> " << (r1 == 4 ? "PASS" : "FAIL") << "\n";
    cout << "Test 2 (tim x = 25): Ket qua = " << r2 << " | Mong doi = -1 -> " << (r2 == -1 ? "PASS" : "FAIL") << "\n\n";

    // 2. THUC NGHIEM DO THOI GIAN, SO PHEP SO SANH & XUAT FILE CSV
    cout << "=== DO THOI GIAN THUC NGHIEM (DOC TU ../tests/) ===\n";
    vector<int> sizes = { 100, 500, 1000, 5000, 10000, 50000, 100000, 500000, 1000000 };
    const int REPEATS = 10000;

    ofstream out("../data/interpolation_search.csv");
    if (!out.is_open()) {
        cout << "Loi: Khong tao duoc file ../data/interpolation_search.csv (kiem tra thu muc data/)\n";
        return 1;
    }
    out << "n,avg_time_ns,avg_comparisons\n";

    cout << left << setw(12) << "n" << setw(20) << "Thoi gian TB (ns)" << "So phep so sanh TB\n";
    cout << "--------------------------------------------------\n";

    for (int n : sizes) {
        vector<int> A = loadTestFile("../tests/sorted_" + to_string(n) + ".txt");
        if (A.empty()) continue;

        // Tim phan tu nam trong mang (vi tri 75% cua mang) de do truong hop trung binh O(log log n)
        int target = A[(n * 3) / 4];
        long long totalComps = 0;

        auto start = high_resolution_clock::now();
        volatile int sink = 0;
        for (int r = 0; r < REPEATS; r++) {
            sink += interpolationSearch(A, target, totalComps);
        }
        auto end = high_resolution_clock::now();

        double avgNs = duration_cast<nanoseconds>(end - start).count() / (double)REPEATS;
        double avgComps = (double)totalComps / REPEATS;

        cout << left << setw(12) << n << setw(20) << fixed << setprecision(2) << avgNs << avgComps << "\n";
        out << n << "," << fixed << setprecision(2) << avgNs << "," << avgComps << "\n";
    }

    out.close();
    cout << "\nDa xuat file thanh cong: ../data/interpolation_search.csv\n";
    return 0;
}
