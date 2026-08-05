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

int Chd[26][N*M];
int fail[N*M];
vector<bool> output(N*M);
int sz = 1;

void Insert(string &s) {
    int idx = 0;
    for (auto &i : s) {
        int cur = i-'a';
        if (!Chd[cur][idx]) Chd[cur][idx] = sz++;
        idx = Chd[cur][idx];
    }
    output[idx] = true;
}

// 실패함수 만드는 bfs 함수
void make_fail() {
    queue<int> q;
    for (int i=0; i<26; i++) {
        // 루트가 가리키는 노드의 실패함수는 루트이다
        if (Chd[i][0]) {
            fail[Chd[i][0]] = 0;
            q.push(Chd[i][0]);
        }
    }
    while (sz(q)) {
        int idx = q.front(); q.pop();
        for (int i=0; i<26; i++) {
            // Chd[i][idx] : 현재 -> i
            if (Chd[i][idx]) {
                // 나의 실패함수 pidx
                int pidx = fail[idx];
                // 루트까지 가거나 i를 가리키는 노드가 있을 때까지 pidx 이동
                while (pidx && !Chd[i][pidx]) pidx = fail[pidx];
                // 그러한 pidx를 찾았고 (pidx -> i)는
                pidx = Chd[i][pidx];
                // (현재 -> i) 의 실패함수가 됨
                // 물론 그러한 pidx가 없으면 루트가 실패함수가 됨
                fail[Chd[i][idx]] = pidx;
                // f가 output이라면, (현재 -> i) 또한 output이 됨
                if (output[pidx]) output[Chd[i][idx]] = 1;
                q.push(Chd[i][idx]);
            }
        }
    }
}

bool Search(string &s) {
    int idx = 0;
    for (auto &i : s) {
        int cur = i-'a';
        while (idx && !Chd[cur][idx]) idx = fail[idx];
        idx = Chd[cur][idx];
        if (output[idx]) return true;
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