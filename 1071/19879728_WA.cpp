#include <bits/stdc++.h>
using namespace std;
#define pb push_back
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 1e3+5;

int A[nsize];
int main() {
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        int a;
        scanf("%d", &a);
        A[a]++;
    }
    vector <int> v;
    for (int i = 0; i <= 1000; i++) {
        if (A[i] > 0) v.pb(i);
    }
    bool sc = false;
    for (int i = 0; i < v.size() - 1; i++) {
        if (v[i] + 1 == v[i+1]) {
            if (!sc) sc = true;
            else {
                swap(v[i], v[i+1]);
                i++;
                sc = false;
            }
        }
    }
    if (sc) swap(v[v.size() - 2], v[v.size() - 1]);
    for (int i : v) {
        int cnt = A[i];
        while (cnt--) printf("%d ", i);
    }
    return 0;
}