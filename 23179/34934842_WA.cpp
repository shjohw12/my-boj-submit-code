#include<bits/stdc++.h>
#define int long long
using namespace std;


#define sz(x) ((x).size())
#define all(x) (x).begin(),(x).end()


signed main() {
    int n; cin >> n;
    vector<int> a(n);
    vector<int> x(n);
    for (int i = 0; i < n; i++) {
        cin >> x[i] >> a[i];
    }
    // if (count(all(a), a[0]) == 1) {
    //     int L = *max_element(all(x)) - *min_element(all(x));
    //     cout<<L<<' '<<
    // }

    int g = 0;

    vector<int> dd;

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (a[i] == a[j]) {
                g = gcd(g, abs(x[j] - x[i]));
            }
            else {
                int d = abs(x[j] - x[i]);
                for (int t = 1; t * t <= d; t++) {
                    if (d % t == 0) {
                        dd.push_back(t);
                        if (t * t != d) {
                            dd.push_back(d / t);
                        }
                    }
                }
            }
        }
    }


    int L = *max_element(all(x)) - *min_element(all(x)) + 1;

    sort(all(dd));
    dd.erase(unique(all(dd)), dd.end());

    set<int> gg;
    for (int i = 1; i * i <= g; i++) {
        if (g % i == 0) {
            gg.insert(i);
            if (i * i != g) {
                gg.insert(g / i);
            }
        }
    }

    for (auto i : dd) {
        auto it = gg.find(i);
        if (it != gg.end()) {
            gg.erase(it);
        }
    }

    int res1 = 0, res2 = 0;

    if (sz(gg) == 0) {
        res1 = sz(dd);
        res2 = accumulate(all(dd), 0LL);
    }
    else {
        int mn = *gg.begin();
        if (L == n) {
            res1 = L - 1;
            res2 = L * (L + 1) / 2 - mn;
        }
        else {
            res1 = L - 2;
            res2 = (L - 1) * L / 2 - mn;
        }
    }


    cout << res1 << ' ' << res2 << '\n';



    return 0;
}