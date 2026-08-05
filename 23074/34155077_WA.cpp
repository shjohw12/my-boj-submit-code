#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



int a[500500];



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);



    int n; cin >> n;

    a[1] = 1;

    for (int i = 2; i <= n; i++) {
        if (a[i]) {
            continue;
        }
        a[i] = 1;
        set<int> se;
        se.insert(1);
        for (int j = i * 2; j <= n; j += i) {
            if (a[j]) {
                se.insert(a[j]);
            }
        }
        for (int j = i * 2, k = 1; j <= n; j += i) {
            if (a[j]) {
                continue;
            }
            while (se.count(k)) {
                ++k;
            }
            a[j] = k++;
        }
    }

    cout << *max_element(a + 1, a + n + 1) << '\n';
    for (int i = 1; i <= n; i++) {
        cout << a[i] << ' ';
    }
    cout << '\n';




    return 0;
}