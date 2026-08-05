#include<bits/stdc++.h>
#define int long long
#define double long double
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const int N = 100100;

// suffix[i] 의 그룹 번호
int group[N];

int tmp[N];
int Cnt[N];

// sa[i] : 사전순으로 i번째 접미사의 suffix 값
int sa[N];

// lcp[i] : 사전순으로 i, i+1번째 접미사의 최대 공통 prefix
int lcp[N];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        string s; cin>>s;
        int n = sz(s);
        for (int i=0; i<n; i++) {
            // sa는 0~n-1 의 값 가짐
            sa[i] = i;
            // 처음에는 맨 앞 글자로 그룹 번호 부여
            group[i] = s[i];
        }
        group[n] = tmp[n] = 0;
        for (int k=1;; k<<=1) {
            // 앞 [k, 2*k) 글자를 기준으로 counting sort
            memset(Cnt, 0, sizeof Cnt);
            for (int i=0; i<n; i++) {
                ++Cnt[group[min(i+k, n)]];
            }
            for (int i=1; i<=max(n, 255LL); i++) {
                Cnt[i] += Cnt[i-1];
            }
            // tmp[x] : 앞 [k, 2*k) 글자 기준으로 사전순으로 x번에 있어야 할 suffix 값
            for (int i=n-1; ~i; i--) {
                tmp[--Cnt[group[min(i+k, n)]]] = i;
            }
            // 앞 [0, k) 글자를 기준으로 counting sort
            memset(Cnt, 0, sizeof Cnt);
            for (int i=0; i<n; i++) {
                ++Cnt[group[i]];
            }
            for (int i=1; i<=max(n, 255LL); i++) {
                Cnt[i] += Cnt[i-1];
            }
            // sa[x] : 앞 [0, 2*k) 글자 기준으로 사전순으로 x번에 있어야 할 suffix 값
            for (int i=n-1; ~i; i--) {
                sa[--Cnt[group[tmp[i]]]] = tmp[i];
            }
            // tmp[sa[x]] : sa[x]의 그룹 번호, group의 임시 값
            tmp[sa[0]] = 1;
            for (int i=1; i<n; i++) {
                tmp[sa[i]] = tmp[sa[i-1]] +
                (group[sa[i-1]] != group[sa[i]] || group[ sa[i-1] + k ] != group[ sa[i] + k ]);
            }
            swap(group, tmp);
            if (group[sa[n-1]] == n) break;
        }

        for (int i=0; i<n; i++) --group[i];
        // 이제 group[sa[i]] = i가 성립
        // 즉, group[i] : sa의 역함수, suffix[i] 의 sa 값(suffix[i] 가 사전순으로 몇번째?)

        for (int i=0,k=0; i<n; i++, k=k?k-1:0) {
            if (group[i] == n-1) continue;
            for (int j=sa[group[i]+1]; s[i+k]==s[j+k]; k++);
            lcp[group[i]] = k;
        }
        int prv = 0;
        int res = 0;
        for (int i=0; i<n-1; i++) {
            if (lcp[i] > prv) {
                res += lcp[i] - prv;
            }
            prv = lcp[i];
        }
        cout<<res<<'\n';
    }
    return 0;
}