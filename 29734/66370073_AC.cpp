#include<bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    long long N, M;
    cin >> N >> M;

    long long T, S;
    cin >> T >> S;

    long long zzz = (N - 1) / 8;
    N += zzz * S;

    zzz = (M - 1) / 8;
    M += zzz * (S + 2 * T) + T;

    if (N < M) {
        cout << "Zip" << '\n' << N << '\n';
    }
    else {
        cout << "Dok" << '\n' << M << '\n';
    }


    return 0;
}