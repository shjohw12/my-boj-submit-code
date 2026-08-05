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

int a,b,c;
int A[1001001];
int psum[1001001];
int dp[1001001];
pi st[1001001];
int top=-1;

int f(int j) {
    return psum[j];
}

int g(int j) {
    return dp[j] + a*psum[j]*psum[j] - b*psum[j];
}

int h(int i) {
    return c+a*psum[i]*psum[i]+b*psum[i];
}

double cross(pi &a, pi &b) {
    return (b.y-a.y)/(double)(a.x-b.x);
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n; cin>>n>>a>>b>>c;
    for (int i=1; i<=n; i++) cin>>A[i];
    for (int i=1; i<=n; i++) {
        psum[i] = psum[i-1] + A[i];
    }
    st[++top] = pi(0,0);
    dp[1] = a*A[1]*A[1] + b*A[1] + c;
    for (int i=2; i<=n; i++) {
        st[++top] = pi(f(i-1), g(i-1));
        while (top>1 && cross(st[top], st[top-1]) < cross(st[top-1], st[top-2])) {
            st[top-1] = st[top];
            --top;
        }
        int here = top;
        for (int le=0, ri=top-1; le<=ri;) {
            int mid = le+ri>>1;
            if (cross(st[mid], st[mid+1]) > -2*a*psum[i]) {
                here=mid;
                ri=mid-1;
            }
            else {
                le=mid+1;
            }
        }
        dp[i] = st[here].x*(-2*a*psum[i]) + st[here].y + h(i);
    }
    cout<<dp[n]<<'\n';
    return 0;
}