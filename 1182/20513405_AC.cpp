#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 2e6+5;
const int bias = 1e6;

vector <int> v1, v2;
int a1[nmax], a2[nmax];
int main() {
    int n, s, res = 0;
    scanf("%d%d", &n,&s);
    for (int i = 1; i <= n/2; i++) {
        int a;
        scanf("%d", &a);
        vector <int> tv;
        for (int b : v1) {
            tv.pb(a+b);
            a1[a+b+bias]++;
        }
        for (int b : tv) {
            v1.pb(b);
        }
        v1.pb(a);
        a1[a+bias]++;
    }
    for (int a : v1) {
        if (a == s) res++;
    }
    for (int i = n/2+1; i <= n; i++) {
        int a;
        scanf("%d", &a);
        vector <int> tv;
        for (int b : v2) {
            tv.pb(a+b);
            a2[a+b+bias]++;
        }
        for (int b : tv) {
            v2.pb(b);
        }
        v2.pb(a);
        a2[a+bias]++;
    }
    for (int a : v2) {
        if (a == s) res++;
    }
    for (int a : v1) {
        if (s-a+bias < 0 || s-a+bias >= nmax) continue;
        res += a1[a+bias] * a2[s-a+bias];
        a1[a+bias] = 0;
    }
    printf("%d", res);
    return 0;
}