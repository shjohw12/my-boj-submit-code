#include<bits/stdc++.h>
#define int long long
#define double long double
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

double cross(pi &a, pi &b) {
    return (b.y-a.y)/(double)(a.x-b.x);
}

int A[100100];
int B[100100];
int dp[100100];
pi st[100100];
int top=-1;

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n; cin>>n;
    for (int i=1; i<=n; i++) cin>>A[i];
    for (int i=1; i<=n; i++) cin>>B[i];
    dp[1] = 0;
    for (int i=2; i<=n; i++) {
        st[++top] = pi(B[i-1], dp[i-1]);
        // 새로 넣은 직선과의 교점(top, top-1) 이 원래 교점보다 앞에 있을 때 top-1 원소는 필요 없음
        while (top>0 && cross(st[top], st[top-1]) < cross(st[top-1], st[top-2])) {
            st[top-1] = st[top];
            --top;
        }
        int here=top;
        for (int le=0, ri=top-1; le<=ri;) {
            int mid = le+ri>>1;
            if (cross(st[mid], st[mid+1]) > A[i]) {
                here=mid;
                ri=mid-1;
            }
            else {
                le=mid+1;
            }
        }
        dp[i] = A[i]*st[here].x + st[here].y;
    }
    cout<<dp[n]<<'\n';
    return 0;
}