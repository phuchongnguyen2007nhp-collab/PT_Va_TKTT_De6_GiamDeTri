#include <iostream>
#include <vector>

using namespace std;

// Hàm phụ: tính tổng trọng lượng các đồng xu từ chỉ số l đến r
int weighSum(const vector<int>& coins, int l, int r) {
    int sum = 0;
    for (int i = l; i <= r; i++) {
        sum += coins[i];
    }
    return sum;
}

// Tìm đồng xu giả (nhẹ hơn) bằng chiến lược Giảm một hệ số (chia 2)
int findFakeCoin(const vector<int>& coins, int l, int r) {
    if (l == r) {
        return l; // Còn đúng 1 đồng xu -> chắc chắn là xu giả
    }

    int len = r - l + 1;
    int half = len / 2;

    int sumLeft = weighSum(coins, l, l + half - 1);
    int sumRight = weighSum(coins, l + half, l + 2 * half - 1);

    if (sumLeft < sumRight) {
        return findFakeCoin(coins, l, l + half - 1);
    }
    else if (sumRight < sumLeft) {
        return findFakeCoin(coins, l + half, l + 2 * half - 1);
    }
    else {
        // Hai nhóm bằng nhau -> đồng xu lẻ còn lại là xu giả
        return r;
    }
}

int main() {
    cout << "=== KIEM THU NOI BO: FAKE-COIN PROBLEM ===\n";

    vector<int> coins = { 10, 10, 10, 9, 10 };
    int res = findFakeCoin(coins, 0, (int)coins.size() - 1);

    cout << "Test (n = 5, xu gia o vi tri 3): Ket qua = " << res
        << " | Mong doi = 3 -> " << (res == 3 ? "PASS" : "FAIL") << "\n";

    return 0;
}
