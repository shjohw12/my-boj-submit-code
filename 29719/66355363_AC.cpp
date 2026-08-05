#include<bits/stdc++.h>
using namespace std;

const int mod = (int)(1e9) + 7;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    long long U = 1;
    long long X = 1;

    int N, M; cin >> N >> M;

    for (int i = 1; i <= N; i++) {
        U *= M;
        U %= mod;

        X *= M - 1;
        X %= mod;
    }

    U += -X + mod;
    U %= mod;


    cout << U << '\n';


    return 0;
}