#include <bits/stdc++.h>
using namespace std;
#define pb push_back
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 5e5+5;

struct qdata {
    int left, right;
};

int A[nsize];
stack <int> s;
pii B[nsize];
queue <qdata> q;
int main() {
    int n;
    scanf("%d", &n);
    int cnt = 0;
    for (int i = 1; i <= n; i++) {
        int a;
        scanf(" %d", &a);
        A[i] = a;
        B[i] = {a, i};
    }
    sort(B+1, B+n+1);
    ll res = 0;
    s.push(A[1]);
    for (int i = 2; i <= n; i++) {
        while ((!s.empty()) && (s.top() < A[i])) {
            res++;
            s.pop();
        }
        s.push(A[i]);
    }
    while (!s.empty()) s.pop();
    s.push(A[n]);
    for (int i = n-1; i >= 1; i--) {
        while ((!s.empty()) && (s.top() < A[i])) {
            res++;
            s.pop();
        }
        s.push(A[i]);
    }
    q.push({1, n});
    int bidx = n;
    while (!q.empty() && bidx >= 1) {
        int left = q.front().left, right = q.front().right;
        q.pop();
        if (right <= left) continue;
        vector <int> idx;
        int curmax = B[bidx].first;
        while (bidx >= 1 && B[bidx].first == curmax) {
            int maxidx = B[bidx].second;
            if (left <= maxidx && maxidx <= right) {
                idx.pb(maxidx);
                bidx--;
            }
            else break;
        }
        ll vs = idx.size();
        res += vs*(vs-1)/2;
        for (int i : idx) {
            q.push({i+1, right});
            right = i-1;
        }
        q.push({left, right});
    }
    printf("%lld", res);
    return 0;
}