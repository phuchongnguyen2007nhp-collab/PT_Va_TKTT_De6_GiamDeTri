
#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Sinh ma Gray bang phuong phap de quy
vector<string> grayCode(int n) {
    // Truong hop co so
    if (n == 0)
        return {""};

    // Sinh ma Gray n - 1 bit
    vector<string> previous = grayCode(n - 1);
    vector<string> result;

    // Them bit 0 theo thu tu ban dau
    for (const string& code : previous) {
        result.push_back("0" + code);
    }

    // Them bit 1 theo thu tu dao nguoc
    for (int i = previous.size() - 1; i >= 0; i--) {
        result.push_back("1" + previous[i]);
    }

    return result;
}

// Chuyen ma Gray thanh tap con
void printSubset(const string& code) {
    cout << "{";
    bool first = true;

    for (int i = 0; i < code.size(); i++) {
        if (code[i] == '1') {
            if (!first)
                cout << ", ";

            cout << i + 1;
            first = false;
        }
    }

    cout << "}";
}

int main() {
    int n;

    cout << "Nhap so phan tu: ";

    if (!(cin >> n) || n < 0) {
        cout << "So phan tu khong hop le!";
        return 1;
    }

    // Sinh danh sach ma Gray
    vector<string> codes = grayCode(n);

    // Xuat ma Gray va tap con tuong ung
    cout << "Ma Gray - Tap con:" << endl;

    for (const string& code : codes) {
        if (code.empty())
            cout << "(rong)";
        else
            cout << code;

        cout << " - ";
        printSubset(code);
        cout << endl;
    }

    cout << "Tong so tap con: " << codes.size() << endl;

    return 0;
}
