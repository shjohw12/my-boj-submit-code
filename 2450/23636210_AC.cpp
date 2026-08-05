#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    int A[100100];
    int Cnt[4] = {0,0,0,0};
    for (int i=1; i<=n; i++) {
        cin>>A[i];
        Cnt[A[i]]++;
    }

    int Iter[6][4]={{0,1,2,3},{0,1,3,2},{0,2,1,3},{0,2,3,1},{0,3,1,2},{0,3,2,1}};

    int res = n;

    for (int iter=0; iter<6; iter++) {

        map<pii, int> M;


        for (int i=1; i<=Cnt[Iter[iter][1]]; i++) {
            if (A[i] != Iter[iter][1]) {
                ++M[{A[i], Iter[iter][1]}];
            }
        }
        for (int i=1+Cnt[Iter[iter][1]]; i<=Cnt[Iter[iter][1]]+Cnt[Iter[iter][2]]; i++) {
            if (A[i] != Iter[iter][2]) {
                ++M[{A[i], Iter[iter][2]}];
            }
        }
        for (int i=1+Cnt[Iter[iter][1]]+Cnt[Iter[iter][2]]; i<=n; i++) {
            if (A[i] != Iter[iter][3]) {
                ++M[{A[i], Iter[iter][3]}];
            }
        }

        int tmp = 0;

        int a = M[{1,2}], b = M[{2,1}];

        // printf("a%lld b%lld ", a,b);

        int mmin = min(a,b);

        a -= mmin, b -= mmin;
        tmp += mmin;

        int c = M[{1,3}], d = M[{3,1}];

        // printf("c%lld d%lld ", c,d);

        mmin = min(c,d);

        c -= mmin, d -= mmin;

        tmp += mmin;

        int e = M[{2,3}], f = M[{3,2}];

        // printf("e%lld f%lld ", e,f);

        mmin = min(e,f);

        e -= mmin, f -= mmin;

        tmp += mmin;

        tmp += (a+b+c+d+e+f)/3*2;

        // printf("tmp%lld\n", tmp);

        res = min(res, tmp);

    }

    cout << res << '\n';



    return 0;
}