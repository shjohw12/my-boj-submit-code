#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;

int D;
int tree[40][100100<<1];

int solve(int le, int ri, int *T) {
    le = max(le, 0LL);
    int ret = -1;
    for (le+=2*D+1, ri+=2*D+1; le<=ri; le>>=1, ri>>=1) {
        if (le&1) ret = max(ret, T[le++]);
        if (~ri&1) ret = max(ret, T[ri--]);
    }
    return ret;
}

void update(int idx, int val, int *T) {
    for (idx+=2*D+1; idx; idx>>=1) T[idx] = max(T[idx], val);
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n, S, G, P; cin>>n>>S>>G>>P>>D;
    char A[40]; cin>>(A+1);
    memset(tree, -1, sizeof(tree));
    update(0, 0, tree[0]);
    for (int i=1; i<=n; i++) {
        if (A[i] == 'B') {
            for (int j=0; j<S; j++) {
                int ret = solve(-j, S-1-j, tree[i-1]);
                if (ret == -1) continue;
                update(j, ret+j, tree[i]);
            }
        }
        else if (A[i] == 'S') {
            for (int j=0; j<G; j++) {
                int ret = solve(S-j, G-1-j, tree[i-1]);
                if (ret == -1) continue;
                update(j, ret+j, tree[i]);
            }
        }
        else if (A[i] == 'G') {
            for (int j=0; j<P; j++) {
                int ret = solve(G-j, P-1-j, tree[i-1]);
                if (ret == -1) continue;
                update(j, ret+j, tree[i]);
            }
        }
        else if (A[i] == 'P') {
            for (int j=0; j<D; j++) {
                int ret = solve(P-j, D-1-j, tree[i-1]);
                if (ret == -1) continue;
                update(j, ret+j, tree[i]);
            }
        }
        else {
            for (int j=0; j<=D; j++) {
                int ret = solve(D-j, 2*D-j, tree[i-1]);
                if (ret == -1) continue;
                update(j, ret+j, tree[i]);
            }
        }
    }
    cout<<solve(0, D, tree[n])<<'\n';
    return 0;
}