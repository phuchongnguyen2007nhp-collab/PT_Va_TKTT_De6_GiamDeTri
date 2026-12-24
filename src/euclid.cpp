#include <iostream>
#include <cmath>

using namespace std;

// Thuat toan Euclid (lap) tinh UCLN cua a va b
int gcdEuclid(int a, int b) {
    a = abs(a);
    b = abs(b);
    while (b != 0) {
        int r = a % b;
        a = b;
        b = r;
    }
    return a;
}

int main() {
    cout << "=== KIEM THU NOI BO: THUAT TOAN EUCLID (GCD) ===\n";

    int r1 = gcdEuclid(48, 18);
    int r2 = gcdEuclid(60, 24);
    int r3 = gcdEuclid(17, 13);
    int r4 = gcdEuclid(0, 15);

    cout << "Test 1 (gcd(48, 18)): Ket qua = " << r1 << " | Mong doi = 6  -> " << (r1 == 6 ? "PASS" : "FAIL") << "\n";
    cout << "Test 2 (gcd(60, 24)): Ket qua = " << r2 << " | Mong doi = 12 -> " << (r2 == 12 ? "PASS" : "FAIL") << "\n";
    cout << "Test 3 (gcd(17, 13)): Ket qua = " << r3 << " | Mong doi = 1  -> " << (r3 == 1 ? "PASS" : "FAIL") << "\n";
    cout << "Test 4 (gcd(0, 15)):  Ket qua = " << r4 << " | Mong doi = 15 -> " << (r4 == 15 ? "PASS" : "FAIL") << "\n";

    return 0;
}
