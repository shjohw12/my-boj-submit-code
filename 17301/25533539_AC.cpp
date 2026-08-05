#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define fi first
#define se second
using namespace std;
using pi = pair<int,int>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const int mod = 1e9+7;

int n;
string A[100100];
int Cnt[100100];

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    cin>>n;
    for (int i=1; i<=n; i++) cin>>A[i];
    Cnt[0] = 1;
    for (int i=1; i<=n; i++) {
        Cnt[i] = (Cnt[i-1]*i%mod+1)%mod;
    }
    int t1=0, t2=0, t3=0, t4=0;
    for (int i=1; i<=n; i++) {
        int nidx=-1, cidx=-1;
        for (int j=0; j<zmrl(A[i]); j++) {
            if (A[i][j] == 'N' && nidx==-1) {
                nidx = j;
            }
            else if (A[i][j] == 'C') {
                cidx = j;
            }
        }
        if (nidx>=0 && cidx==-1) t1++;
        else if (nidx==-1 && cidx>=0) t2++;
        else if (nidx < cidx) t3++;
        else t4++;
    }
    int x = Cnt[n];
    int y = Cnt[t1]*Cnt[t2]%mod*(t4+1)%mod;
    cout<<((x-y)%mod+mod)%mod<<'\n';
    return 0;
}