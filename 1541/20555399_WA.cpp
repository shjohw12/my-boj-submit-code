#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;

int main() {
    int n;
    vector <int> v;
    int res = 0;
    while (!cin.eof()) {
        cin >> n;
        v.pb(n);
        res += n;
    }
    res -= n;
    v.pop_back();
    
    int MAX = 0;
    for (int i = 0; i < v.size()-1; i++) {
        if (v[i] < 0) {
            int cur = 0;
            for (int j = i+1; j < v.size(); j++) {
                cur += v[j];
                MAX = max(MAX, cur);
            }
        }
    }
    printf("%d", res - 2 * MAX);
    return 0;
}