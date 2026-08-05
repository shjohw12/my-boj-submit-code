#include<iostream>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

int A[15][15];

int dfs(pii red, pii blue, int cnt) {

    if (cnt > 10 || !blue.fi) return 20;

    if (!red.fi) return cnt;


    // up
    int cur_red_r = red.fi, cur_red_c = red.se;
    int cur_blue_r = blue.fi, cur_blue_c = blue.se;


    while (1) {
        if (!A[cur_red_r-1][cur_red_c] || (cur_red_r-1 == cur_blue_r && cur_red_c == cur_blue_c)) break;
        if (A[cur_red_r-1][cur_red_c] == 2) {
            cur_red_r = cur_red_c = 0;
            break;
        }
        cur_red_r--;
    }

    while (1) {
        if (!A[cur_blue_r-1][cur_blue_c] || (cur_blue_r-1 == cur_red_r && cur_blue_c == cur_red_c)) break;
        if (A[cur_blue_r-1][cur_blue_c] == 2) {
            cur_blue_r = cur_blue_c = 0;
            break;
        }
        cur_blue_r--;
    }

    while (cur_red_r) {
        if (!A[cur_red_r-1][cur_red_c] || (cur_red_r-1 == cur_blue_r && cur_red_c == cur_blue_c)) break;
        if (A[cur_red_r-1][cur_red_c] == 2) {
            cur_red_r = cur_red_c = 0;
            break;
        }
        cur_red_r--;
    }

    int ret = dfs({cur_red_r, cur_red_c}, {cur_blue_r, cur_blue_c}, cnt+1);

    // down


    cur_red_r = red.fi, cur_red_c = red.se;
    cur_blue_r = blue.fi, cur_blue_c = blue.se;

    while (1) {
        if (!A[cur_red_r+1][cur_red_c] || (cur_red_r+1 == cur_blue_r && cur_red_c == cur_blue_c)) break;
        if (A[cur_red_r+1][cur_red_c] == 2) {
            cur_red_r = cur_red_c = 0;
            break;
        }
        cur_red_r++;
    }

    while (1) {
        if (!A[cur_blue_r+1][cur_blue_c] || (cur_blue_r+1 == cur_red_r && cur_blue_c == cur_red_c)) break;
        if (A[cur_blue_r+1][cur_blue_c] == 2) {
            cur_blue_r = cur_blue_c = 0;
            break;
        }
        cur_blue_r++;
    }

    while (cur_red_r) {
        if (!A[cur_red_r+1][cur_red_c] || (cur_red_r+1 == cur_blue_r && cur_red_c == cur_blue_c)) break;
        if (A[cur_red_r+1][cur_red_c] == 2) {
            cur_red_r = cur_red_c = 0;
            break;
        }
        cur_red_r++;
    }


    ret = min(ret, dfs({cur_red_r, cur_red_c}, {cur_blue_r, cur_blue_c}, cnt+1));



    // left



    cur_red_r = red.fi, cur_red_c = red.se;
    cur_blue_r = blue.fi, cur_blue_c = blue.se;


    while (1) {
        if (!A[cur_red_r][cur_red_c-1] || (cur_red_r == cur_blue_r && cur_red_c-1 == cur_blue_c)) break;
        if (A[cur_red_r][cur_red_c-1] == 2) {
            cur_red_r = cur_red_c = 0;
            break;
        }
        cur_red_c--;
    }

    while (1) {
        if (!A[cur_blue_r][cur_blue_c-1] || (cur_blue_r == cur_red_r && cur_blue_c-1 == cur_red_c)) break;
        if (A[cur_blue_r][cur_blue_c-1] == 2) {
            cur_blue_r = cur_blue_c = 0;
            break;
        }
        cur_blue_c--;
    }

    while (cur_red_r) {
        if (!A[cur_red_r][cur_red_c-1] || (cur_red_r == cur_blue_r && cur_red_c-1 == cur_blue_c)) break;
        if (A[cur_red_r][cur_red_c-1] == 2) {
            cur_red_r = cur_red_c = 0;
            break;
        }
        cur_red_c--;
    }

    ret = min(ret, dfs({cur_red_r, cur_red_c}, {cur_blue_r, cur_blue_c}, cnt+1));




    // right



    cur_red_r = red.fi, cur_red_c = red.se;
    cur_blue_r = blue.fi, cur_blue_c = blue.se;


    while (1) {
        if (!A[cur_red_r][cur_red_c+1] || (cur_red_r == cur_blue_r && cur_red_c+1 == cur_blue_c)) break;
        if (A[cur_red_r][cur_red_c+1] == 2) {
            cur_red_r = cur_red_c = 0;
            break;
        }
        cur_red_c++;
    }

    while (1) {
        if (!A[cur_blue_r][cur_blue_c+1] || (cur_blue_r == cur_red_r && cur_blue_c+1 == cur_red_c)) break;
        if (A[cur_blue_r][cur_blue_c+1] == 2) {
            cur_blue_r = cur_blue_c = 0;
            break;
        }
        cur_blue_c++;
    }

    while (cur_red_r) {
        if (!A[cur_red_r][cur_red_c+1] || (cur_red_r == cur_blue_r && cur_red_c+1 == cur_blue_c)) break;
        if (A[cur_red_r][cur_red_c+1] == 2) {
            cur_red_r = cur_red_c = 0;
            break;
        }
        cur_red_c++;
    }


    ret = min(ret, dfs({cur_red_r, cur_red_c}, {cur_blue_r, cur_blue_c}, cnt+1));


    return ret;
}


signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    pii red, blue;
    for (int i=1; i<=n; i++) {
        char buf[15]; cin>>(buf+1);
        for (int j=1; j<=m; j++) {
            if (buf[j] == '#') continue;
            A[i][j] = 1;
            if (buf[j] == 'O') A[i][j] = 2;
            if (buf[j] == 'R') red = {i, j};
            if (buf[j] == 'B') blue = {i, j};
        }
    }

    int res = dfs(red, blue, 0);

    cout << (res > 10 ? -1 : res) << '\n';

    return 0;
}