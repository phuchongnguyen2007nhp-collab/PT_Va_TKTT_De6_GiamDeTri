#include <iostream>
#include <vector>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;
using namespace std::chrono;

// Thuat toan Tim kiem nhi phan (Binary Search - lap)
int binarySearch(const vector<int>& A, int x, long long& comparisons) {
    int left = 0;
    int right = (int)A.size() - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2; // tranh tran so
        comparisons++; // Dem phep so sanh voi A[mid]
        if (A[mid] == x) {
            return mid; // tim thay
        }
        else if (A[mid] < x) {
            left = mid + 1; // bo nua trai
        }
        else {
            right = mid - 1; // bo nua phai
        }
    }
    return -1; // khong tim thay
}

// Ham doc mang tu file trong thu muc tests/
vector<int> loadTestFile(const string& filename) {
    ifstream in(filename);
    if (!in.is_open()) {
        cout << "Loi: Khong mo duoc file " << filename << "\n";
        return {};
    }
    int n;
    in >> n;
    vector<int> A(n);
    for (int i = 0; i < n; i++) {
        in >> A[i];
    }
    in.close();
    return A;
}

int main() {
    // 1. KIEM THU NOI BO
    cout << "=== KIEM THU NOI BO: BINARY SEARCH ===\n";
    vector<int> testArr = { -1, 0, 3, 5, 9, 12 };
    long long dummyComps = 0;

    int res1 = binarySearch(testArr, 9, dummyComps);
    int res2 = binarySearch(testArr, 2, dummyComps);

    cout << "Test 1 (tim x = 9): Ket qua = " << res1
        << " | Mong doi = 4 -> " << (res1 == 4 ? "PASS" : "FAIL") << "\n";
    cout << "Test 2 (tim x = 2): Ket qua = " << res2
        << " | Mong doi = -1 -> " << (res2 == -1 ? "PASS" : "FAIL") << "\n\n";

    // 2. THUC NGHIEM DO THOI GIAN, SO PHEP SO SANH & XUAT FILE CSV
    cout << "=== DO THOI GIAN THUC NGHIEM (DOC TU ../tests/) ===\n";
    vector<int> sizes = { 100, 500, 1000, 5000, 10000, 50000, 100000, 500000, 1000000 };
    const int REPEATS = 10000;

    ofstream out("../data/binary_search.csv");
    if (!out.is_open()) {
        cout << "Loi: Khong tao duoc file ../data/binary_search.csv (kiem tra thu muc data/)\n";
        return 1;
    }
    out << "n,avg_time_ns,avg_comparisons\n";

    cout << left << setw(12) << "n" << setw(20) << "Thoi gian TB (ns)" << "So phep so sanh TB\n";
    cout << "--------------------------------------------------\n";

    for (int n : sizes) {
        string filename = "../tests/sorted_" + to_string(n) + ".txt";
        vector<int> A = loadTestFile(filename);
        if (A.empty()) continue;

        // Truong hop xau nhat: tim phan tu khong co trong mang (-1)
        int target = -1;
        long long totalComps = 0;

        auto start = high_resolution_clock::now();
        volatile int sink = 0;
        for (int r = 0; r < REPEATS; r++) {
            sink += binarySearch(A, target, totalComps);
        }
        auto end = high_resolution_clock::now();

        double totalNs = duration_cast<nanoseconds>(end - start).count();
        double avgNs = totalNs / REPEATS;
        double avgComps = (double)totalComps / REPEATS;

        cout << left << setw(12) << n << setw(20) << fixed << setprecision(2) << avgNs << avgComps << "\n";
        out << n << "," << fixed << setprecision(2) << avgNs << "," << avgComps << "\n";
    }

    out.close();
    cout << "\nDa xuat file thanh cong: ../data/binary_search.csv\n";

    return 0;
}
