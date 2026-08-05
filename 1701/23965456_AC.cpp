#include <bits/stdc++.h>
using namespace std;
#define pb push_back
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 5e3+5;

vector <int> idx[26];
vector <int> apart[nsize];
int main() {
    char c;
    int i, n;
    for (i = 1; (c = getchar()) != '\n'; i++) {
        idx[c - 'a'].pb(i);
    }
    n = i;
    for (i = 0; i < 26; i++) {
        vector <int> v = idx[i];
        auto j = v.begin();
        for (; j != v.end(); j++) {
            int l = *j;
            auto k = j;
            k++;
            for (; k != v.end(); k++) {
                int r = *k;
                apart[r - l].pb(l);
            }
        }
    }
    for (i = 1; i < n; i++) {
        sort(apart[i].begin(), apart[i].end());
    }
    int res = 0;
    for (i = 1; i < n; i++) {
        vector <int> v = apart[i];
        if (v.size() < 1) continue;
        int t = 1;
        int prev = apart[i][0];
        for (int j = 1; j < v.size(); j++) {
            if (v[j] - prev <= 1) t++;
            else {
                res = max(res, t);
                t = 1;
            }
            prev = v[j];
        }
        res = max(res, t);
    }
    printf("%d", res);
    return 0;
}