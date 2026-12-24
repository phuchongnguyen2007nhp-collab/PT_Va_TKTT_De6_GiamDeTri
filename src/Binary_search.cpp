#include <iostream>
#include <vector>
#include <chrono>
#include <fstream>
#include <iomanip>

using namespace std;
using namespace std::chrono;

// Thuat toan Tim kiem nhi phan (Binary Search - lap)
int binarySearch(const vector<int>& A, int x) {
    int left = 0;
    int right = (int)A.size() - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2; // tranh tran so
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

int main() {
    // 1. KIEM THU NOI BO (Bo test nho co dap an biet truoc)
    cout << "=== KIEM THU NOI BO: BINARY SEARCH ===\n";
    vector<int> testArr = { -1, 0, 3, 5, 9, 12 };

    int res1 = binarySearch(testArr, 9);
    int res2 = binarySearch(testArr, 2);

    cout << "Test 1 (tim x = 9): Ket qua = " << res1
        << " | Mong doi = 4 -> " << (res1 == 4 ? "PASS" : "FAIL") << "\n";
    cout << "Test 2 (tim x = 2): Ket qua = " << res2
        << " | Mong doi = -1 -> " << (res2 == -1 ? "PASS" : "FAIL") << "\n\n";

    // 2. THUC NGHIEM DO THOI GIAN & XUAT FILE CSV
    cout << "=== DO THOI GIAN THUC NGHIEM ===\n";
    vector<int> sizes = { 100, 500, 1000, 5000, 10000, 50000, 100000, 500000, 1000000 };
    const int REPEATS = 10000; // Lap 10.000 lan roi lay trung binh cho chinh xac

    ofstream out("binary_search.csv");
    out << "n,avg_time_ns\n";

    cout << left << setw(12) << "n" << "Thoi gian TB (ns)\n";
    cout << "------------------------------\n";

    for (int n : sizes) {
        // Tao mang da sap xep tang dan: 0, 1, 2, ..., n - 1
        vector<int> A(n);
        for (int i = 0; i < n; i++) {
            A[i] = i;
        }

        // Truong hop xau nhat: tim phan tu khong co trong mang (-1)
        int target = -1;

        auto start = high_resolution_clock::now();
        volatile int sink = 0; // tranh trinh bien dich toi uu bo vong lap
        for (int r = 0; r < REPEATS; r++) {
            sink += binarySearch(A, target);
        }
        auto end = high_resolution_clock::now();

        double totalNs = duration_cast<nanoseconds>(end - start).count();
        double avgNs = totalNs / REPEATS;

        cout << left << setw(12) << n << fixed << setprecision(2) << avgNs << "\n";
        out << n << "," << fixed << setprecision(2) << avgNs << "\n";
    }

    out.close();
    cout << "\nDa xuat file thanh cong: binary_search.csv\n";

    return 0;
}
