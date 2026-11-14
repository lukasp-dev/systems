#include <bits/stdc++.h>
using namespace std;

int main() {
    int S = 16 // (10000 in binary)

    // idx 번째 비트 끄기
    int idx = 5;
    cout << "before: " << S << '\n';
    S &= ~(1<<idx)
    cout << "after: " << S << '\n';

    // idx 번째 XOR 비트 연산 (idx 번째 비트 토글)
    S = 16
    cout << "before: " << S << '\n';
    S ^= (1<<idx)
    cout << "after: " << S << '\n';

    // 최하위 켜져 있는 비트 찾기
    S = 18
    cout << "before: " << S << '\n';
    idx = S & -S;
    cout << "after: " << S << '\n';

    // 크기가 n인 집합의 모든 비트를 켜기
    int n = 6;
    cout << (1 << n) - 1 << '\n';

    // idx 번째 비트를 켜기
    idx = 3
    S |= (1 << idx)

    // idx 번째 비트가 켜져 있는지 확인하기
    idx = 3
    if (S & (1 << idx)) {
        cout << "this bit is on!\n";
    }

    return 0;
}