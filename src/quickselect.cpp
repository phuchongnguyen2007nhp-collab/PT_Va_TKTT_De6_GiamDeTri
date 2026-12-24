#include <iostream>
#include <vector>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <string>
#include <algorithm>

using namespace std;
using namespace std::chrono;

// Phan hoach Lomuto cho Quickselect
int partition(vector<int>& A, int left, int right) {
    int pivot = A[right];
    int i = left;
    for (int j = left; j < right; j++) {
        if (A[j] <= pivot) {
            swap(A[i], A[j]);
            i++;
        }
    }
    swap(A[i], A[right]);
    return i;
}

// Cach 1: Quickselect (trung binh O(n))
int quickSelect(vector<int>& A, int left, int right, int k) {
    while (left <= right) {
        int p = partition(A, left, right);
        if (p == k) return A[p];
        else if (p < k) left = p + 1;
        else right = p - 1;
    }
    return -1;
}

// Cach 2: Sap xep roi lay phan tu (O(n log n))
int sortAndSelect(vector<int>& A, int k) {
    sort(A.begin(), A.end());
    return A[k];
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
    cout << "=== KIEM THU NOI BO: QUICKSELECT vs SORT & SELECT ===\n";
    vector<int> test1 = { 7, 10, 4, 3, 20, 15 };
    vector<int> test2 = test1;
    int k = 2; // {3, 4, 7, 10, 15, 20} -> index 2 la 7

    int resQS = quickSelect(test1, 0, (int)test1.size() - 1, k);
    int resSort = sortAndSelect(test2, k);

    cout << "Quickselect (k=2): Ket qua = " << resQS << " | Mong doi = 7 -> " << (resQS == 7 ? "PASS" : "FAIL") << "\n";
    cout << "Sort&Select (k=2): Ket qua = " << resSort << " | Mong doi = 7 -> " << (resSort == 7 ? "PASS" : "FAIL") << "\n\n";

    // 2. THUC NGHIEM DO THOI GIAN & XUAT FILE CSV
    cout << "=== SO SANH THUC NGHIEM (DOC TU ../tests/) ===\n";
    vector<int> sizes = { 100, 500, 1000, 5000, 10000, 50000, 100000, 500000, 1000000 };
    const int REPEATS = 5;

    ofstream out("../data/quickselect.csv");
    if (!out.is_open()) {
        cout << "Loi: Khong tao duoc file ../data/quickselect.csv (kiem tra thu muc data/)\n";
        return 1;
    }
    out << "n,quickselect_us,sort_select_us\n";

    cout << left << setw(12) << "n"
        << setw(18) << "Quickselect (us)"
        << "Sort+Select (us)\n";
    cout << "----------------------------------------------\n";

    for (int n : sizes) {
        vector<int> original = loadTestFile("../tests/random_" + to_string(n) + ".txt");
        if (original.empty()) continue;

        int targetK = n / 2; // tim trung vi
        double totalQS = 0, totalSort = 0;

        for (int r = 0; r < REPEATS; r++) {
            vector<int> A1 = original;
            auto s1 = high_resolution_clock::now();
            volatile int v1 = quickSelect(A1, 0, n - 1, targetK);
            auto e1 = high_resolution_clock::now();
            totalQS += duration_cast<microseconds>(e1 - s1).count();

            vector<int> A2 = original;
            auto s2 = high_resolution_clock::now();
            volatile int v2 = sortAndSelect(A2, targetK);
            auto e2 = high_resolution_clock::now();
            totalSort += duration_cast<microseconds>(e2 - s2).count();
        }

        double avgQS = totalQS / REPEATS;
        double avgSort = totalSort / REPEATS;

        cout << left << setw(12) << n
            << fixed << setprecision(2)
            << setw(18) << avgQS
            << avgSort << "\n";

        out << n << "," << fixed << setprecision(2)
            << avgQS << "," << avgSort << "\n";
    }

    out.close();
    cout << "\nDa xuat file thanh cong: ../data/quickselect.csv\n";
    return 0;
}
