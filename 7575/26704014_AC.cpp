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

string s[105];
int len[105];
int A[105][1010];
int fail[1010];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n,k; cin>>n>>k;
    for (int i=1; i<=n; i++) {
        cin>>len[i];
        for (int j=1; j<=len[i]; j++) cin>>A[i][j];
    }
    bool yes = false;
    for (int it=0; it<=len[1]-k; it++) {
        for (int i=2,j=1; i<=k; i++) {
            while (j>1 && A[1][it+i] != A[1][it+j]) j = fail[j-1] + 1;
            if (A[1][it+i] == A[1][it+j]) fail[i] = j++;
            else fail[i] = 0;
        }
        vector<bool> flag(n+5, false);
        for (int iit=2; iit<=n; iit++) {
            for (int i=1, j=1; i<=len[iit]; i++) {
                while (j>1 && A[iit][i] != A[1][it+j]) j = fail[j-1] + 1;
                if (A[iit][i] == A[1][it+j]) {
                    if (j == k) {
                        flag[iit] = true;
                        break;
                    }
                    else j++;
                }
            }
        }
        reverse(A[1]+it+1, A[1]+it+k+1);
        for (int i=2,j=1; i<=k; i++) {
            while (j>1 && A[1][it+i] != A[1][it+j]) j = fail[j-1] + 1;
            if (A[1][it+i] == A[1][it+j]) fail[i] = j++;
            else fail[i] = 0;
        }
        bool yyes = true;
        for (int iit=2; iit<=n; iit++) {
            if (flag[iit]) continue;
            for (int i=1, j=1; i<=len[iit]; i++) {
                while (j>1 && A[iit][i] != A[1][it+j]) j = fail[j-1] + 1;
                if (A[iit][i] == A[1][it+j]) {
                    if (j == k) {
                        flag[iit] = true;
                        break;
                    }
                    else j++;
                }
            }
            if (!flag[iit]) {
                yyes = false;
                break;
            }
        }
        if (yyes) {
            yes = true;
            break;
        }
        reverse(A[1]+it+1, A[1]+it+k+1);
    }
    cout<<(yes ? "YES" : "NO")<<'\n';
    return 0;
}