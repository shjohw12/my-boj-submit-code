#include<bits/stdc++.h>
#define int ll
#define sz(v) (int)((v).size())
#define all(x) (x).begin(), (x).end()
#define forn(i, n) for (int i = 0; i < (int)(n); ++i)
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

const int MN = 1010;

struct vertex_cover
{

    int N, M;
    vector<int> g[MN];

    bool vst[MN];
    int xy[MN], yx[MN];
    bool dfs(int x)
    {
        if (vst[x])
            return false;
        vst[x] = 1;
        for (auto &y : g[x])
        {
            if (yx[y] == -1 || dfs(yx[y]))
            {
                yx[y] = x;
                xy[x] = y;
                return true;
            }
        }
        return false;
    }
    bool altX[MN], altY[MN];
    void altpath(int x)
    {
        if (altX[x])
            return;
        altX[x] = 1;
        for (auto &y : g[x])
        {
            if (xy[x] != y && yx[y] != -1)
            {
                altY[y] = 1;
                altpath(yx[y]);
            }
        }
    }
    int matching()
    {
        memset(xy, -1, sizeof xy);
        memset(yx, -1, sizeof yx);
        int ret = 0;
        for (int x = 0; x < N; ++x)
        {
            memset(vst, 0, sizeof vst);
            ret += dfs(x);
        }
        return ret;
    }
    void altpathing()
    {
        forn(x, N) if (xy[x] == -1)
            altpath(x);
    }
    bool is_coverX(int x) { return !altX[x]; }
    bool is_coverY(int y) { return altY[y]; }
};



signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);



    int n, k; cin >> n >> k;

    vertex_cover cover;

    memset(cover.altX, 0, sizeof(cover.altX));
    memset(cover.altY, 0, sizeof(cover.altY));

    cover.N = cover.M = n;

    while (k--) {
        int a, b; cin >> a >> b;
        --a, --b;
        cover.g[a].push_back(b);
    }

    int res = cover.matching();

    int chk = 0;

    cover.altpathing();

    for (int i = 0; i < n; i++) {
        chk += cover.is_coverX(i);
        chk += cover.is_coverY(i);
    }

    assert(chk == res);

    cout << res << '\n';




    return 0;
}