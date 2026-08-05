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
const int N = 105, M = 1010;

int Chd[N*M][26];
int fail[N*M];
vector<bool> output(N*M);
int sz = 1;

void Insert(string &s) {
    int cur = 0;
    for (auto &i : s) {
        int nxt = i-'a';
        if (!Chd[cur][nxt]) Chd[cur][nxt] = sz++;
        cur = Chd[cur][nxt];
    }
    output[cur] = true;
}

// 실패함수 만드는 bfs 함수
void make_fail() {
    queue<int> q;
    for (int i=0; i<26; i++) {
        // 루트가 가리키는 노드의 실패함수는 루트이다
        if (Chd[0][i]) {
            fail[Chd[0][i]] = 0;
            q.push(Chd[0][i]);
        }
    }
    while (sz(q)) {
        int cur = q.front(); q.pop();
        for (int i=0; i<26; i++) {
            // Chd[cur][i] : 나 -> i
            if (Chd[cur][i]) {
                // 나의 실패함수 prv
                int prv = fail[cur];
                // 루트까지 가거나 i를 가리키는 노드가 있을 때까지 prv 이동
                while (prv && !Chd[prv][i]) prv = fail[prv];
                // 그러한 prv를 찾았고 (prv -> i)는
                prv = Chd[prv][i];
                // (나 -> i) 의 실패함수가 됨
                fail[Chd[cur][i]] = prv;
                // prv가 output이라면, (나 -> i) 또한 output이 됨
                if (output[prv]) output[Chd[cur][i]] = 1;
                q.push(Chd[cur][i]);
            }
        }
    }
}

bool Search(string &s) {
    int cur = 0;
    for (auto &i : s) {
        int nxt = i-'a';
        while (cur && !Chd[cur][nxt]) cur = fail[cur];
        cur = Chd[cur][nxt];
        if (output[cur]) return true;
    }
    return false;
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n; cin>>n;
    while (n--) {
        string s; cin>>s;
        Insert(s);
    }
    make_fail();
    int q; cin>>q;
    while (q--) {
        string s; cin>>s;
        cout<<(Search(s) ? "YES" : "NO")<<'\n';
    }
    return 0;
}