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

int heap[100100];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cout<<fixed<<setprecision(10);
    int n; cin>>n;
    heap[1] = 1;
    for (int i=2; i<=n; i++) {
        heap[i] = i;
        swap(heap[i-1], heap[i]);
        int cur = i-1;
        while (cur > 1) {
            swap(heap[cur/2], heap[cur]);
            cur>>=1;
        }
    }
    for (int i=1; i<=n; i++) cout<<heap[i]<<' ';
    cout<<'\n';
    return 0;
}