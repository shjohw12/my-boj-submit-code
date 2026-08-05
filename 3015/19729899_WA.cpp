#include <bits/stdc++.h>
using namespace std;
#define pb push_back
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 5e5+5;

int A[nsize];
stack <int> s;

int main() {
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        int a;
        scanf(" %d", &a);
        A[i] = a;
    }
    ll res = 0;
    s.push(A[1]);
    for (int i = 2; i <= n; i++) {
        int t = s.top();
        int same = 0;
        while (!s.empty() && s.top() < A[i]) {
            if (s.top() > t) {
                t = s.top();
                res += same*(same-1)/2;
                same = 0;
            }
            s.pop();
            same++;
            res++;
        }
        res += same*(same-1)/2;
        s.push(A[i]);
    }
    int t = s.top();
    int same = 0;
    while (!s.empty()) {
        if (s.top() > t) {
            t = s.top();
            res += same*(same-1)/2;
            same = 0;
        }
        s.pop();
        same++;
    }
    res += same*(same-1)/2;
    s.push(A[n]);
    for (int i = n-1; i >= 1; i--) {
        while (!s.empty() && s.top() < A[i]) {
            res++;
            s.pop();
        }
        s.push(A[i]);
    }
    printf("%lld", res);
    return 0;
}