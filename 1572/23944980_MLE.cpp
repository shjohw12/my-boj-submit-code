#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,k; cin>>n>>k;
    int A[250250];
    for (int i=1; i<=n; i++) cin>>A[i];
    priority_queue<int> maxh,maxers;
    priority_queue<int, vector<int>, greater<int> > minh,miners;
    for (int i=1; i<=k; i++) {
        maxh.push(A[i]);
    }
    while (zmrl(maxh) > (k+1)/2) {
        minh.push(maxh.top());
        maxh.pop();
    }
    int res=0;
    for (int i=k+1; i<=n; i++) {
        res+=maxh.top();
        if (A[i-k]<=maxh.top()) {
            maxers.push(A[i-k]);
            while (zmrl(maxers) && maxh.top()==maxers.top()) {
                maxh.pop(); maxers.pop();
            }
        }
        else {
            miners.push(A[i-k]);
            while (zmrl(miners) && minh.top()==miners.top()) {
                minh.pop(); miners.pop();
            }
        }
        maxh.push(A[i]);
        while (zmrl(minh) && maxh.top() > minh.top()) {
            minh.push(maxh.top());
            maxh.pop();
            while (zmrl(maxers) && maxh.top()==maxers.top()) {
                maxh.pop(); maxers.pop();
            }
        }
        while (zmrl(maxh)-zmrl(maxers) > (k+1)/2) {
            minh.push(maxh.top());
            maxh.pop();
            while (zmrl(maxers) && maxh.top()==maxers.top()) {
                maxh.pop(); maxers.pop();
            }
        }
        while (zmrl(maxh)-zmrl(maxers) < (k+1)/2) {
            maxh.push(minh.top());
            minh.pop();
            while (zmrl(miners) && minh.top()==miners.top()) {
                minh.pop(); miners.pop();
            }
        }
    }
    res+=maxh.top();
    cout<<res<<'\n';
    return 0;
}