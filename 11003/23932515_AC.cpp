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

int A[5000500];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,L; cin>>n>>L;
    for (int i=1; i<=n; i++) cin>>A[i];
    priority_queue<int, vector<int>, greater<int> > pq;
    priority_queue<int, vector<int>, greater<int> > ers;
    for (int i=1; i<=n; i++) {
        pq.push(A[i]);
        if (i-L>=1) ers.push(A[i-L]);
        while (zmrl(ers) && ers.top()==pq.top()) {
            ers.pop(); pq.pop();
        }
        cout<<pq.top()<<' ';
    }
    cout<<'\n';
    return 0;
}