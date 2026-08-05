#include<iostream>
#include<map>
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
    int A[25][25];
    int n,m,x,y,k; cin>>n>>m>>x>>y>>k;
    for (int i=0; i<n; i++) {
        for (int j=0; j<m; j++) cin>>A[i][j];
    }
    map<char, int> mp;
    mp['U'] = mp['D'] = mp['L'] = mp['R'] = mp['F'] = mp['B'] = 0;
    while (k--) {
        int a; cin>>a;
        map<char, int> tmp = mp;
        if (a==1) {
            if (y+1 == m) continue;
            mp['D'] = tmp['R'];
            mp['R'] = tmp['U'];
            mp['U'] = tmp['L'];
            mp['L'] = tmp['D'];
            if (!A[x][++y]) {
                A[x][y] = mp['D'];
            }
            else {
                mp['D'] = A[x][y];
                A[x][y] = 0;
            }
        }
        else if (a==2) {
            if (y-1 == -1) continue;
            mp['R'] = tmp['D'];
            mp['U'] = tmp['R'];
            mp['L'] = tmp['U'];
            mp['D'] = tmp['L'];
            if (!A[x][--y]) {
                A[x][y] = mp['D'];
            }
            else {
                mp['D'] = A[x][y];
                A[x][y] = 0;
            }
        }
        else if (a==3) {
            if (x-1 == -1) continue;
            mp['B'] = tmp['U'];
            mp['U'] = tmp['F'];
            mp['F'] = tmp['D'];
            mp['D'] = tmp['B'];
            if (!A[--x][y]) {
                A[x][y] = mp['D'];
            }
            else {
                mp['D'] = A[x][y];
                A[x][y] = 0;
            }
        }
        else {
            if (x+1 == n) continue;
            mp['U'] = tmp['B'];
            mp['F'] = tmp['U'];
            mp['D'] = tmp['F'];
            mp['B'] = tmp['D'];
            if (!A[++x][y]) {
                A[x][y] = mp['D'];
            }
            else {
                mp['D'] = A[x][y];
                A[x][y] = 0;
            }
        }
        cout << mp['U'] << '\n';
    }
    return 0;
}