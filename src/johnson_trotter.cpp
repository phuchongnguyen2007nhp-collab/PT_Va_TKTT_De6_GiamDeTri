
#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>
using namespace std;

// Tim vi tri cua phan tu di dong lon nhat
int findLargestMobile(const vector<int>& a,
                      const vector<int>& dir) {
    int n = a.size();
    int mobileIndex = -1;

    for (int i = 0; i < n; i++) {
        int j = i + dir[a[i]];

        // Kiem tra phan tu co di dong hay khong
        if (j >= 0 && j < n && a[i] > a[j]) {
            if (mobileIndex == -1 || a[i] > a[mobileIndex])
                mobileIndex = i;
        }
    }

    return mobileIndex;
}

// Ham xuat hoan vi
void printPermutation(const vector<int>& a) {
    for (int x : a)
        cout << x << " ";

    cout << endl;
}

// Sinh hoan vi bang Johnson-Trotter
void johnsonTrotter(int n) {
    vector<int> a(n);

    // Khoi tao hoan vi ban dau: 1, 2, ..., n
    iota(a.begin(), a.end(), 1);

    // -1: sang trai, 1: sang phai
    vector<int> dir(n + 1, -1);

    printPermutation(a);

    while (true) {
        int i = findLargestMobile(a, dir);

        // Ket thuc neu khong con phan tu di dong
        if (i == -1)
            break;

        int mobile = a[i];
        int j = i + dir[mobile];

        // Doi cho hai phan tu lien ke
        swap(a[i], a[j]);

        // Dao huong cac phan tu lon hon mobile
        for (int x : a) {
            if (x > mobile)
                dir[x] = -dir[x];
        }

        // Xuat hoan vi moi
        printPermutation(a);
    }
}

int main() {
    int n;

    cout << "Nhap so phan tu: ";

    if (!(cin >> n) || n <= 0) {
        cout << "So phan tu khong hop le!";
        return 1;
    }

    cout << "Cac hoan vi:" << endl;

    johnsonTrotter(n);

    return 0;
}
