#include <bits/stdc++.h>
using namespace std;
#define pb push_back
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 5e5+5;

int A[nsize];
map <int, int> m;
stack <int> s;
int main() {
    int n;
    scanf("%d", &n);
    int cnt = 0;
    for (int i = 1; i <= n; i++) {
        int a;
        scanf(" %d", &a);
        A[i] = a;
        m[a] = i;
    }
    ll res = 0;
    ll same = 1;
    s.push(A[1]);
    for (int i = 2; i <= n; i++) {
        while (!s.empty()) {
            if (s.top() < A[i]) {
                if (same > 1) {
                    res += same*(same-1)/2;
                    same = 1;
                }
                res++;
                s.pop();
            }
            else if (s.top() == A[i]) {
                if (m[A[i]] == i) {
                    res += same*(same+1)/2;
                    same = 1;
                }
                else same++;
                break;
            }
            else break;
        }
        s.push(A[i]);
    }
    while (!s.empty()) s.pop();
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