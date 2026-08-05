#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1050000;

int pw2[21], lg2[N], lv[N];
bitset<N> res;

void f(int le, int ri, int n) {
    if (le == ri) {
        if (n) res[le] = true;
        return;
    }
    int len = ri-le+1;
    if (n <= len/2) {
        f(le, le+len/2-1, n);
        return;
    }
    if (len == n) {
        for (; le<=ri; le++) res[le] = true;
        return;
    }
    int small = n/2, big = n-n/2;
    while (1) {
        if (lv[big+1]-lv[small-1] >= 2) break;
        big++, small--;
    }
    f(le, le+len/2-1, big);
    f(le+len/2, ri, small);
}

int main() {
    int n;
    scanf("%d", &n);
    for (int i=0, p=1; i<21; i++, p<<=1) {
        pw2[i] = p;
        lg2[p] = i;
    }
    lv[1] = 1;
    for (int i=2; i<N; i++) {
        if (lg2[i]) lv[i] = lv[i-1]+1;
        else {
            if (lg2[i-1]) lv[i] = lv[i-1]+1;
            else lv[i] = lv[i-1];
        }
    }
    for (int i=N-2; i>=2; i--) {
        if (!lg2[i]) lg2[i] = lg2[i+1];
    }
    int ri = pw2[lg2[n]];
    f(0, ri-1, n);
    for (int i=0; i<ri; i++) putchar(res[i] ? '#' : '.');
    return 0;
}