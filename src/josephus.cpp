#include <iostream>

using namespace std;

// Hàm Josephus tổng quát trả về vị trí người sống sót (đánh số từ 1 đến n)
int josephus(int n, int k) {
    int winner = 0; // Chỉ số 0-based với n = 1
    for (int i = 2; i <= n; i++) {
        winner = (winner + k) % i;
    }
    return winner + 1; // Đổi về chỉ số 1-based
}

int main() {
    cout << "=== KIEM THU NOI BO: JOSEPHUS PROBLEM ===\n";

    int res1 = josephus(6, 2);
    int res2 = josephus(5, 2);

    cout << "Test 1 (n = 6, k = 2): Ket qua = " << res1
        << " | Mong doi = 5 -> " << (res1 == 5 ? "PASS" : "FAIL") << "\n";
    cout << "Test 2 (n = 5, k = 2): Ket qua = " << res2
        << " | Mong doi = 3 -> " << (res2 == 3 ? "PASS" : "FAIL") << "\n";

    return 0;
}
