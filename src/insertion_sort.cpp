#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <chrono>
#include <cmath>
#include <iomanip>
#include <filesystem>

using namespace std;
using namespace std::chrono;
namespace fs = std::filesystem;

// Ham doc mang tu file trong thu muc ../tests/
vector<int> readTestFile(const string& filepath) {
    ifstream in(filepath);
    if (!in.is_open()) {
        return {};
    }
    int n;
    in >> n;
    vector<int> arr(n);
    for (int i = 0; i < n; ++i) {
        in >> arr[i];
    }
    in.close();
    return arr;
}

// Thuat toan Insertion Sort co dem so phep so sanh
long long insertionSort(vector<int>& a) {
    long long comparisons = 0;
    int n = static_cast<int>(a.size());
    for (int i = 1; i < n; ++i) {
        int key = a[i];
        int j = i - 1;
        while (j >= 0) {
            comparisons++;
            if (a[j] > key) {
                a[j + 1] = a[j];
                j--;
            }
            else {
                break;
            }
        }
        a[j + 1] = key;
    }
    return comparisons;
}

// Kiem thu noi bo
bool runUnitTests() {
    cout << "=== KIEM THU NOI BO: INSERTION SORT ===\n";

    vector<int> t1 = { 5, 2, 4, 6, 1, 3 };
    vector<int> exp1 = { 1, 2, 3, 4, 5, 6 };
    insertionSort(t1);
    bool ok1 = (t1 == exp1);
    cout << "Test 1 (mang ngau nhien): " << (ok1 ? "PASS" : "FAIL") << "\n";

    vector<int> t2 = { 1, 2, 3, 4 };
    vector<int> exp2 = { 1, 2, 3, 4 };
    insertionSort(t2);
    bool ok2 = (t2 == exp2);
    cout << "Test 2 (mang da sap xep): " << (ok2 ? "PASS" : "FAIL") << "\n\n";

    return ok1 && ok2;
}

struct BenchResult {
    double mean_ms = 0.0;
    double std_ms = 0.0;
    long long comparisons = 0;
    bool ok = false;
};

BenchResult benchmarkCase(const string& filepath, int runs = 5) {
    BenchResult res;
    vector<int> base = readTestFile(filepath);
    if (base.empty()) {
        return res;
    }

    vector<double> times;
    times.reserve(runs);

    for (int r = 0; r < runs; ++r) {
        vector<int> arr = base;
        auto start = high_resolution_clock::now();
        res.comparisons = insertionSort(arr);
        auto end = high_resolution_clock::now();

        double ms = duration<double, milli>(end - start).count();
        times.push_back(ms);
    }

    double sum = 0.0;
    for (double t : times) sum += t;
    res.mean_ms = sum / runs;

    double var = 0.0;
    for (double t : times) var += (t - res.mean_ms) * (t - res.mean_ms);
    res.std_ms = sqrt(var / runs);
    res.ok = true;
    return res;
}

int main() {
    if (!runUnitTests()) {
        return 1;
    }

    // Tu dong tao thu muc ../data neu chua co
    fs::create_directories("../data");

    // 6 muc kich thuoc mang hop ly cho Insertion Sort O(n^2)
    vector<int> sizes = { 100, 500, 1000, 5000, 10000, 50000 };
    const int RUNS = 5;

    string outPath = "../data/insertion_sort.csv";
    ofstream csv(outPath);
    if (!csv.is_open()) {
        cout << "Loi: Khong the tao file " << outPath << "\n";
        return 1;
    }

    csv << "n,sorted_ms,random_ms,reverse_ms,sorted_cmp,random_cmp,reverse_cmp,sorted_std,random_std,reverse_std\n";
    csv << fixed << setprecision(4);

    cout << "=== DO THOI GIAN & SO PHEP SO SANH (DOC TU ../tests/) ===\n";
    cout << left << setw(8) << "n"
        << setw(12) << "sorted(ms)"
        << setw(12) << "sorted_cmp"
        << setw(12) << "random(ms)"
        << setw(14) << "random_cmp"
        << setw(12) << "reverse(ms)"
        << "reverse_cmp\n";
    cout << "--------------------------------------------------------------------------------\n";

    for (int n : sizes) {
        string fSorted = "../tests/sorted_" + to_string(n) + ".txt";
        string fRandom = "../tests/random_" + to_string(n) + ".txt";
        string fReverse = "../tests/reverse_" + to_string(n) + ".txt";

        BenchResult rSorted = benchmarkCase(fSorted, RUNS);
        BenchResult rRandom = benchmarkCase(fRandom, RUNS);
        BenchResult rReverse = benchmarkCase(fReverse, RUNS);

        if (!rSorted.ok || !rRandom.ok || !rReverse.ok) {
            cout << "Bo qua n = " << n << " (thieu file trong ../tests/)\n";
            continue;
        }

        cout << left << setw(8) << n
            << fixed << setprecision(4)
            << setw(12) << rSorted.mean_ms
            << setw(12) << rSorted.comparisons
            << setw(12) << rRandom.mean_ms
            << setw(14) << rRandom.comparisons
            << setw(12) << rReverse.mean_ms
            << rReverse.comparisons << "\n";

        csv << n << ","
            << rSorted.mean_ms << ","
            << rRandom.mean_ms << ","
            << rReverse.mean_ms << ","
            << rSorted.comparisons << ","
            << rRandom.comparisons << ","
            << rReverse.comparisons << ","
            << rSorted.std_ms << ","
            << rRandom.std_ms << ","
            << rReverse.std_ms << "\n";
    }

    csv.close();
    cout << "\nDa xuat file thanh cong: " << outPath << "\n";
    return 0;
}
