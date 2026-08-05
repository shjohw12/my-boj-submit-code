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
priority_queue < pii, vector <pii>, less <pii> > pq;
queue <qdata> q;
int main() {
    int n;
    scanf("%d", &n);
    int cnt = 0;
    for (int i = 1; i <= n; i++) {
        int a;
        scanf(" %d", &a);
        A[i] = a;
        pq.push({a, i});
    }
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
    while (!q.empty() && !pq.empty()) {
        int left = q.front().left, right = q.front().right;
        q.pop();
        if (right <= left) continue;
        vector <int> idx;
        int curmax = pq.top().first;
        while ((!pq.empty()) && (pq.top().first == curmax)) {
            int maxidx = pq.top().second;
            if (left <= maxidx && maxidx <= right) {
                idx.pb(maxidx);
                pq.pop();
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