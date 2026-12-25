#include <algorithm>
#include <chrono>
#include <fstream>
#include <iostream>
#include <numeric>
#include <random>
#include <string>
#include <vector>

using namespace std;

struct Counts {
    long long comparisons = 0;
    long long shifts = 0;
};

void insertionSort(vector<int>& a, Counts* counts = nullptr) {
    for (size_t i = 1; i < a.size(); ++i) {
        int key = a[i];
        size_t j = i;
        while (j > 0) {
            if (counts) ++counts->comparisons;
            if (a[j - 1] <= key) break;
            a[j] = a[j - 1];
            if (counts) ++counts->shifts;
            --j;
        }
        a[j] = key;
    }
}

int main(int argc, char* argv[]) {
    if (argc > 2) {
        cerr << "Cach dung: ./insertion_sort [duong_dan_file_csv]\n";
        return 1;
    }
    // Duong dan mac dinh dung khi chay tu thu muc src.
    const string fileName = argc == 2 ? argv[1] : "../data/insertion_sort.csv";
    vector<int> sample = {5, 2, 4, 1, 3};
    insertionSort(sample);
    if (sample != vector<int>({1, 2, 3, 4, 5})) {
        cerr << "Kiem thu noi bo that bai!\n";
        return 1;
    }
    cout << "Kiem thu noi bo: PASS\n";

    ofstream out(fileName);
    if (!out) {
        cerr << "Khong mo duoc file: " << fileName << '\n'
             << "Hay chay tu thu muc src va kiem tra thu muc ../data co quyen ghi.\n";
        return 1;
    }
    out << "n,type,test_id,seed,run,time_ns,comparisons,shifts\n";
    const vector<int> sizes = {100, 200, 500, 1000, 2000, 5000, 10000, 20000};
    const int repeats = 5;
    for (int n : sizes) {
        vector<int> expected(n);
        iota(expected.begin(), expected.end(), 1);
        for (const string& type : {string("sorted"), string("random"), string("reverse")}) {
            int total = type == "random" ? 3 : 1;
            for (int id = 1; id <= total; ++id) {
                unsigned seed = 42u + 10u * static_cast<unsigned>(n) + id;
                vector<int> original = expected;
                if (type == "reverse") reverse(original.begin(), original.end());
                if (type == "random") {
                    mt19937 rng(seed);
                    shuffle(original.begin(), original.end(), rng);
                }
                Counts counts;
                vector<int> counted = original;
                insertionSort(counted, &counts);
                if (counted != expected) {
                    cerr << "Kiem thu dem phep toan that bai!\n";
                    return 1;
                }
                for (int run = 1; run <= repeats; ++run) {
                    vector<int> a = original;
                    auto start = chrono::steady_clock::now();
                    insertionSort(a);
                    auto end = chrono::steady_clock::now();
                    auto timeNs = chrono::duration_cast<chrono::nanoseconds>(end - start).count();
                    if (a != expected) {
                        cerr << "Kiem thu sap xep that bai!\n";
                        return 1;
                    }
                    out << n << ',' << type << ',' << id << ',' << seed << ','
                        << run << ',' << timeNs << ',' << counts.comparisons << ','
                        << counts.shifts << '\n';
                }
            }
        }
        cout << "Da hoan thanh n = " << n << '\n';
    }
    out.close();
    if (!out) {
        cerr << "Loi ghi file CSV: " << fileName << '\n';
        return 1;
    }
    cout << "Da xuat file: " << fileName << '\n';
    return 0;
}
