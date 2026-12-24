#include <iostream>
#include <fstream>
#include <vector>
#include <random>
#include <string>

using namespace std;

// Ham luu mang vao file .txt (dong 1 la n, dong 2 la n so nguyen)
void saveToFile(const string& filename, const vector<int>& arr) {
    ofstream out(filename);
    if (!out.is_open()) {
        cout << "Loi: Khong tao duoc file " << filename << "\n";
        return;
    }
    out << arr.size() << "\n";
    for (size_t i = 0; i < arr.size(); i++) {
        out << arr[i] << (i + 1 < arr.size() ? " " : "");
    }
    out << "\n";
    out.close();
}

int main() {
    // Seed co dinh = 42 de giang vien chay lai van ra dung bo so lieu nay
    const unsigned int SEED = 42;
    mt19937 rng(SEED);
    uniform_int_distribution<int> dist(0, 1000000);

    // Cac kich thuoc mang (khop voi Binary Search, Insertion Sort, Quickselect)
    vector<int> sizes = { 100, 500, 1000, 5000, 10000, 50000, 100000, 500000, 1000000 };

    cout << "=== DANG SINH DU LIEU TEST (SEED = " << SEED << ") ===\n";

    for (int n : sizes) {
        // 1. Mang tang dan (dung cho Binary Search, Interpolation Search, Insertion Sort tot nhat)
        vector<int> sortedArr(n);
        for (int i = 0; i < n; i++) {
            sortedArr[i] = i;
        }
        saveToFile("sorted_" + to_string(n) + ".txt", sortedArr);

        // 2. Mang ngau nhien (dung cho Quickselect, Insertion Sort TB)
        vector<int> randomArr(n);
        for (int i = 0; i < n; i++) {
            randomArr[i] = dist(rng);
        }
        saveToFile("random_" + to_string(n) + ".txt", randomArr);

        // 3. Mang giam dan (dung cho Insertion Sort truong hop xau nhat - chi sinh toi 50000 de nhe file)
        if (n <= 50000) {
            vector<int> reverseArr(n);
            for (int i = 0; i < n; i++) {
                reverseArr[i] = n - i;
            }
            saveToFile("reverse_" + to_string(n) + ".txt", reverseArr);
        }

        cout << "Da sinh xong bo test kich thuoc n = " << n << "\n";
    }

    cout << "\nHoan tat! Tat ca file .txt da nam trong thu muc hien tai.\n";
    return 0;
}
