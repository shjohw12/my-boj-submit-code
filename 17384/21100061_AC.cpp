#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1024*1024+5;

int pw2[21], lg2[N];
pii lv[N];
int minlev, maxlev;
bitset<N> res;

pii f(int n) {
    if (n == 1 || lv[n].fi) return lv[n];
    pii p1 = f(n/2), p2 = f(n-n/2);
    return lv[n] = {min(p1.fi, p2.fi)+1, max(p1.se, p2.se)+1};
}

void g(int le, int ri, int n, int curlev) {
    if (le == ri) {
        if (n) res[le] = true;
        return;
    }
    int len = ri-le+1;
    if (n <= len/2) {
        g(le, le+len/2-1, n, curlev+1);
        return;
    }
    if (len == n) {
        for (; le<=ri; le++) res[le] = true;
        return;
    }
    int small = n/2, big = n-n/2;
    while (1) {
        if (small == 1 || curlev+f(small-1).fi < minlev || curlev+f(big+1).se > maxlev) break;
        big++, small--;
    }
    g(le, le+len/2-1, big, curlev+1);
    g(le+len/2, ri, small, curlev+1);
}

int main() {
    int n;
    scanf("%d", &n);
    if (n == 1) {
        putchar('#');
        return 0;
    }
    pw2[0] = 1;
    for (int i=1; i<=20; i++) {
        pw2[i] = pw2[i-1]*2;
        lg2[pw2[i]] = i;
    }
    for (int i=1024*1024-1; i>=3; i--) {
        if (!lg2[i]) lg2[i] = lg2[i+1];
    }
    int small = n/2, big = n-n/2;
    while (1) {
        if (small == 1 || (f(big+1).se - f(small-1).fi >= 2)) break;
        big++, small--;
    }
    int len = pw2[lg2[n]];
    minlev = f(small).fi, maxlev = f(big).se;
    g(0, len/2-1, big, 1);
    g(len/2, len-1, small, 1);
    for (int i=0; i<len; i++) putchar(res[i] ? '#' : '.');
    return 0;
}