#include<bits/stdc++.h>
#define int long long
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

pi operator+(pi p1, pi p2) { return mp(p1.x+p2.x, p1.y+p2.y); }
pi operator-(pi p1, pi p2) { return mp(p1.x-p2.x, p1.y-p2.y); }
int dot(pi p1, pi p2) { return p1.x*p2.x + p1.y*p2.y; }
int det(pi p1, pi p2) { return p1.x*p2.y - p1.y*p2.x; }
int ccw(pi a, pi b, pi c) {
    int d = det(b-a, c-a);
    return d < 0 ? -1 : d > 0;
}

// 0-indexed
bool pip(pi p, pi *A, int n) {
    if (ccw(A[0], A[1], p) == -1 || ccw(A[0], A[n-1], p) == 1) return false;
    if (!ccw(A[0], A[n-1], p)) {
        return min(A[0], A[n-1]) <= p && p <= max(A[0], A[n-1]);
    }
    int le=1, ri=n-1, idx;
    while (le<=ri) {
        int mid = le+ri>>1;
        if (ccw(A[0], A[mid], p) >= 0) {
            idx=mid;
            le=mid+1;
        }
        else ri=mid-1;
    }
    int s1 = abs(det(A[idx]-A[0], A[idx+1]-A[0]));
    int s2 = abs(det(A[idx]-p, A[idx+1]-p)) + abs(det(A[idx]-p, A[0]-p)) + abs(det(A[idx+1]-p, A[0]-p));
    return s1 == s2;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n,m,k; cin>>n>>m>>k;
    pi A[10010];
    pi B[10010];
    for (int i=0; i<n; i++) cin>>A[i].x>>A[i].y;
    sort(A, A+n, [](pi &p1, pi &p2) {
        return p1.y != p2.y ? p1.y < p2.y : p1.x < p2.x;
    });
    sort(A+1, A+n, [&](pi &p1, pi &p2) {
        int d = det(p1-A[0], p2-A[0]);
        return d ? d > 0 : p1 < p2;
    });
    A[n] = A[0];
    for (int i=0; i<m; i++) cin>>B[i].x>>B[i].y;
    sort(B, B+m, [](pi &p1, pi &p2) {
        return p1.y != p2.y ? p1.y < p2.y : p1.x < p2.x;
    });
    sort(B+1, B+m, [&](pi &p1, pi &p2) {
        int d = det(p1-B[0], p2-B[0]);
        return d ? d > 0 : p1 < p2;
    });
    B[m] = B[0];
    int cnt = 0;
    while (k--) {
        pi p; cin>>p.x>>p.y;
        if (!pip(p, A, n)) {
            ++cnt;
            continue;
        }
        if (pip(p, B, m)) {
            ++cnt;
        }
    }
    if (cnt) cout<<cnt<<'\n';
    else cout<<"YES"<<'\n';
    return 0;
}