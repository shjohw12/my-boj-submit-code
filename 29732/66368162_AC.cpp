#include<bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int N, M, K;
    cin >> N >> M >> K;

    string S; cin >> S;

    vector<int> cnt(N);

    for (int i = 0; i < N; i++) {
        cnt[i] = S[i] == 'R';
    }

    for (int i = 1; i < N; i++) {
        cnt[i] += cnt[i - 1];
    }

    int v = 0;

    for (int i = 0; i < N; i++) {
        int l = i - K;
        l = max(l, 0);
        int r = i + K;
        r = min(r, N - 1);

        int c = cnt[r];
        if (l > 0) {
            c -= cnt[l - 1];
        }

        if (c > 0) {
            ++v;
        }
    }

    cout << (M >= v ? "Yes" : "No") << '\n';



    return 0;
}