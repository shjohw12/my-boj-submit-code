#include<iostream>
#include<vector>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

int n;


int dfs(vector<vector<int> > A, int cnt) {
    if (cnt == 5) {
        int ret = 0;
        for (int i=1; i<=n; i++) {
            for (int j=1; j<=n; j++) ret = max(ret, A[i][j]);
        }
        return ret;
    }





    vector<vector<int> > v = A;
    // up

    for (int j=1; j<=n; j++) {
        vector<int> tmp;
        for (int i=1; i<=n; i++) {
            if (v[i][j]) tmp.pb(v[i][j]);
        }
        for (int i=0; i<zmrl(tmp)-1; i++) {
            if (tmp[i]==tmp[i+1]) {
                tmp[i]<<=1;
                tmp[i+1] = 0;
            }
        }
        int idx = 0;
        for (auto &cur : tmp) {
            if (cur) v[idx++][j] = cur;
        }
        for (; idx<=n; idx++) v[idx][j] = 0;
    }

    int ret = dfs(v, cnt+1);


    v = A;
    // down


    for (int j=1; j<=n; j++) {
        vector<int> tmp;
        for (int i=n; i>=1; i--) {
            if (v[i][j]) tmp.pb(v[i][j]);
        }
        for (int i=0; i<zmrl(tmp)-1; i++) {
            if (tmp[i]==tmp[i+1]) {
                tmp[i]<<=1;
                tmp[i+1] = 0;
            }
        }
        int idx = n;
        for (auto &cur : tmp) {
            if (cur) v[idx--][j] = cur;
        }
        for (; idx>=1; idx--) v[idx][j] = 0;
    }




    ret = max(ret, dfs(v, cnt+1));



    v = A;
    // left



    for (int i=1; i<=n; i++) {
        vector<int> tmp;
        for (int j=1; j<=n; j++) {
            if (v[i][j]) tmp.pb(v[i][j]);
        }
        for (int j=0; j<zmrl(tmp)-1; j++) {
            if (tmp[j]==tmp[j+1]) {
                tmp[j]<<=1;
                tmp[j+1] = 0;
            }
        }
        int idx = 0;
        for (auto &cur : tmp) {
            if (cur) v[i][idx++] = cur;
        }
        for (; idx<=n; idx++) v[i][idx] = 0;
    }





    ret = max(ret, dfs(v, cnt+1));


    v = A;
    // right


    for (int i=1; i<=n; i++) {
        vector<int> tmp;
        for (int j=n; j>=1; j--) {
            if (v[i][j]) tmp.pb(v[i][j]);
        }
        for (int j=0; j<zmrl(tmp)-1; j++) {
            if (tmp[j]==tmp[j+1]) {
                tmp[j]<<=1;
                tmp[j+1] = 0;
            }
        }
        int idx = n;
        for (auto &cur : tmp) {
            if (cur) v[i][idx--] = cur;
        }
        for (; idx>=1; idx--) v[i][idx] = 0;
    }

    ret = max(ret, dfs(v, cnt+1));



    return ret;

}




signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    cin>>n;
    vector<vector<int> > A(n+5, vector<int>(n+5, 0));
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) cin>>A[i][j];
    }

    cout << dfs(A, 0) << '\n';


    return 0;
}