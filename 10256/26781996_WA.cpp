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

int n,m;
int Chd[105*10010][4];
int fail[105*10010];
vector<bool> output(105*10010);
int sz;

inline int c2i(char x) {
    if (x == 'A') return 0;
    if (x == 'G') return 1;
    if (x == 'T') return 2;
    return 3;
}

void Insert(string &s) {
    int cur = 0;
    for (auto &i : s) {
        int nxt = c2i(i);
        if (!Chd[cur][nxt]) Chd[cur][nxt] = sz++;
        cur = Chd[cur][nxt];
    }
    output[cur] = true;
}

// 실패함수 만드는 bfs 함수
void make_fail() {
    queue<int> q;
    for (int i=0; i<4; i++) {
        // 루트가 가리키는 노드의 실패함수는 루트이다
        if (Chd[0][i]) {
            fail[Chd[0][i]] = 0;
            q.push(Chd[0][i]);
        }
    }
    while (sz(q)) {
        int cur = q.front(); q.pop();
        for (int i=0; i<4; i++) {
            // Chd[cur][i] : 나 -> i
            if (Chd[cur][i]) {
                // 나의 실패함수 prv
                int prv = fail[cur];
                // 루트까지 가거나 i를 가리키는 노드가 있을 때까지 prv 이동
                while (prv && !Chd[prv][i]) prv = fail[prv];
                // 그러한 prv를 찾았고 (prv -> i)는 (나 -> i) 의 실패함수가 됨
                prv = Chd[prv][i];
                fail[Chd[cur][i]] = prv;
                // (prv -> i)가 output이라면, (나 -> i) 또한 output이 됨
                if (output[prv]) output[Chd[cur][i]] = 1;
                q.push(Chd[cur][i]);
            }
        }
    }
}

int Search(string &s) {
    int ret = 0;
    int cur = 0;
    for (auto &i : s) {
        int nxt = c2i(i);
        while (cur && !Chd[cur][nxt]) cur = fail[cur];
        cur = Chd[cur][nxt];
        if (output[cur]) {
            ++ret;
        }
    }
    return ret;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        sz = 1;
        cin>>n>>m;
        string S; cin>>S;
        string s; cin>>s;
        Insert(s);
        for (int i=0; i<m-1; i++) {
            for (int j=i+1; j<m; j++) {
                string le = s.substr(0, i);
                string mid = s.substr(i, j-i+1);
                reverse(all(mid));
                string ri = s.substr(j+1);
                le += mid+ri;
                Insert(le);
            }
        }
        make_fail();
        cout<<Search(S)<<'\n';
        output.clear(); output.resize(m*m*m, 0);
        memset(Chd, 0, sizeof(int)*m*m*m*4);
    }
    return 0;
}