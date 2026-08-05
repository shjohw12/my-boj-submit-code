#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


struct Fenwick {
    vector<int> A;
    int node_size,bias,size = 0;

    Fenwick(int st, int en) : node_size(en-st+1), bias(1-st), A(en-st+1 + 5) {}

    // Fenwick(int st, int en, auto origin) : node_size(en-st+1), bias(1-st), A(en-st+1 + 5) {
    //     for (int i=1, j=st; j<=en; i++, j++) {
    //         A[i] = origin[j];
    //     }

    //     for (int i=1; i<=node_size; i++) {
    //         int j = i + (i&-i);
    //         if (j <= node_size) {
    //             A[j] += A[i];
    //         }
    //     }
    // }

    int sumq(int idx) {
        idx += bias;
        int ret = 0;
        for (; idx; idx^=idx&-idx) {
            ret += A[idx];
        }
        return ret;
    }

    void update(int idx, int val) {
        idx += bias;
        size += val;
        for (; idx<=node_size; idx+=idx&-idx) {
            A[idx] += val;
        }
    }

    // find idx with k-th element
    int find_kth(int k) {
        if (k <= 0 || size < k) return -1;
        int sum = 0, pos = 0;
        for (int i=__lg(node_size); ~i; i--) {
            if ((pos | (1<<i)) < node_size && sum + A[pos | (1<<i)] < k) {
                sum += A[pos |= (1<<i)];
            }
        }
        return pos + 1 - bias;
    }
};


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n,K; cin>>n>>K;
    vector<int> A(n+5);
    for (int i=1; i<=n; i++) cin>>A[i];

    Fenwick myset(0, 65536);

    int res = 0;

    for (int le=1,ri=0; ri<n; myset.update(A[le++], -1)) {
        while (ri-le < K-1) {
            myset.update(A[++ri], 1);
        }
        res += myset.find_kth((K+1) / 2);
    }

    cout<<res<<'\n';


    return 0;
}