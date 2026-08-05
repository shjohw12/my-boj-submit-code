#include<bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int N; cin >> N;
    map<int, int> mp;
    for (int i = 0; i < N; i++) {
        int x; cin >> x;
        mp[x]++;
    }

    int Q; cin >> Q;
    map<int, int> del;
    map<int, int> add;

    while (Q--) {
        del.clear();
        add.clear();
        int A; cin >> A;
        for (int i = 0; i < A; i++) {
            int a; cin >> a;
            del[a]++;
        }
        int B; cin >> B;
        for (int i = 0; i < B; i++) {
            int b; cin >> b;
            add[b]++;
        }

        bool fail = false;

        for (auto [k, v] : del) {
            if (mp[k] < v) {
                fail = true;
                break;
            }
        }

        if (fail) {
            continue;
        }

        for (auto [k, v] : del) {
            mp[k] -= v;
        }
        for (auto [k, v] : add) {
            mp[k] += v;
        }
    }

    int cnt = 0;
    for (auto [k, v] : mp) {
        cnt += v;
    }

    cout << cnt << '\n';

    if (cnt > 0) {
        for (auto [k, v] : mp) {
            if (v > 0) {
                while (v--) {
                    cout << k << ' ';
                }
            }
        }
        cout << '\n';
    }





    return 0;
}