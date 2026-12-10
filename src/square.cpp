#include <bits/stdc++.h>
using namespace std;

int main() {
    long long N, D, S;
    cin >> N >> D >> S;

    if (S > D) {
        cout << S << endl;
        return 0;
    }

    long long ans = S;

    long long l = S;

    while (l <= D) {
        long long qD = D / l;
        long long qN = N / l;

        long long r = min(D / qD, N / qN);

        long long x = (r / S) * S;

        if (x >= l) {
            long long k = min(qD + 1, qN);
            long long y = x * k;

            ans = max(ans, y);
        }

        l = r + 1;
    }

    cout << ans << endl;

    return 0;
} 