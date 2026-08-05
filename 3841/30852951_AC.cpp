#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


// heap_set
template<typename T,typename U=less<T>>
struct heap_set {
    priority_queue<T,vector<T>,U> pq,del;
    const T& top() {
        return pq.top();
    }
    int size() {
        return sz(pq) - sz(del);
    }
    void flush() {
        while (sz(del) && pq.top() == del.top()) {
            pq.pop(); del.pop();
        }
    }
    void push(const T &x) {
        pq.push(x);
    }
    void pop() {
        pq.pop(); flush();
    }
    void erase(const T &x) {
        del.push(x); flush();
    }
};


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    while (1) {
        int n; cin>>n;
        if (n == 0) break;

        vector<int> A(n);
        for (auto &i : A) cin>>i;

        int sum = 0;
        heap_set<int,greater<int>> pq;

        for (int i=0; i<n; i++) {
            pq.push(sum += A[i]);
        }

        if (sum < 0) {
            cout<<0<<'\n';
            continue;
        }

        int res = pq.top() >= 0;

        int level = 0;

        for (int i=0; i<n-1; i++) {
            level -= A[i];
            pq.erase(-level);
            pq.push(sum - level);
            res += pq.top() >= -level;
        }
        
        cout<<res<<'\n';
    }


    return 0;
}