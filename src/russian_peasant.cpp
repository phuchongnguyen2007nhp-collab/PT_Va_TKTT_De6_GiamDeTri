#include <iostream>

using namespace std;

// Nhân hai số nguyên dương n và m bằng thuật toán Nhân kiểu Nga
long long russianPeasant(long long n, long long m) {
    long long result = 0;

    while (n > 0) {
        if (n % 2 == 1) { // Nếu n lẻ thì cộng dồn m vào kết quả
            result += m;
        }
        n /= 2; // Giảm n đi một nửa
        m *= 2; // Nhân đôi m
    }

    return result;
}

int main() {
    cout << "=== KIEM THU NOI BO: RUSSIAN PEASANT MULTIPLICATION ===\n";

    long long res = russianPeasant(13, 7);

    cout << "Test (13 * 7): Ket qua = " << res
        << " | Mong doi = 91 -> " << (res == 91 ? "PASS" : "FAIL") << "\n";

    return 0;
}
