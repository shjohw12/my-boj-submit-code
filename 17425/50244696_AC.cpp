#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;


const int MAXN = 1001001;

int divsum[MAXN];

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    for (int i = 1; i < MAXN; i++) {
        for (int j = i; j < MAXN; j += i) {
            divsum[j] += i;
        }
    }


    for (int i = 1; i < MAXN;i++) {
        divsum[i] += divsum[i - 1];
    }

    int T; cin >> T;
    while (T--) {
        int t; cin >> t;
        cout << divsum[t] << '\n';
    }



    return 0;
}