#include<iostream>
#include<vector>
#include<algorithm>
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
    int n,k; cin>>n>>k;
    vector<vector<int> > A(n+5, vector<int>(n+5, -4));
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) A[i][j] = 1;
    }
    while (k--) {
        int a,b; cin>>a>>b;
        A[a][b] = 2;
    }
    int m; cin>>m;
    vector<pii> rot;
    while (m--) {
        int a; char b; cin>>a>>b;
        rot.pb({a, (b == 'L' ? 0 : 1)});
    }
    reverse(ahen(rot));
    int T = 0;
    int dir = 0;
    int headr = 1, headc = 1;
    int tailr = 1, tailc = 1;
    // 0 right 1 down 2 left 3 up
    while (++T) {
        A[headr][headc] = -dir;

        bool flag = false;

        if (!dir) {
            if (A[headr][headc+1] <= 0) flag = true;
            else if (A[headr][headc+1] == 1) {
                headc++;
                int a = A[tailr][tailc];
                A[tailr][tailc] = 1;
                if (!a) tailc++;
                else if (a == -1) tailr++;
                else if (a == -2) tailc--;
                else tailr--;
            }
            else {
                headc++;
            }
        }
        else if (dir == 1) {
            if (A[headr+1][headc] <= 0) flag = true;
            else if (A[headr+1][headc] == 1) {
                headr++;
                int a = A[tailr][tailc];
                A[tailr][tailc] = 1;
                if (!a) tailc++;
                else if (a == -1) tailr++;
                else if (a == -2) tailc--;
                else tailr--;
            }
            else {
                headr++;
            }
        }
        else if (dir == 2) {
            if (A[headr][headc-1] <= 0) flag = true;
            else if (A[headr][headc-1] == 1) {
                headc--;
                int a = A[tailr][tailc];
                A[tailr][tailc] = 1;
                if (!a) tailc++;
                else if (a == -1) tailr++;
                else if (a == -2) tailc--;
                else tailr--;
            }
            else {
                headc--;
            }
        }
        else {
            if (A[headr-1][headc] <= 0) flag = true;
            else if (A[headr-1][headc] == 1) {
                headr--;
                int a = A[tailr][tailc];
                A[tailr][tailc] = 1;
                if (!a) tailc++;
                else if (a == -1) tailr++;
                else if (a == -2) tailc--;
                else tailr--;
            }
            else {
                headr--;
            }
        }


        if (flag) {
            cout << T << '\n';
            break;
        }


        if (zmrl(rot) && rot.back().fi == T) {
            // right
            if (rot.back().se) {
                dir=(dir+1)%4;
            }
            // left
            else {
                dir=(dir-1+4)%4;
            }

            rot.pop_back();
        }
    }


    return 0;
}