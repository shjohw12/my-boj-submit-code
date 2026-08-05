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
const int N = 200200;

// suffix[i] 의 그룹 번호
int group[N];

// sa[i] 의 그룹 번호
// group[sa[i]] = tmp[i];
int tmp[N];

// sa[i] : 사전순으로 i번째 접미사의 suffix 값
int sa[N];

// 매번 앞 2*D 글자로 비교
int D;

// lcp[i] : suffix[i] 의 사전순으로 바로 뒤에 있는 접미사와의 최대 공통 접두사 크기
int lcp[N];

// suffix 값의 그룹 번호로 비교
bool cmp(int &i, int &j) {
    return group[i] != group[j] ? group[i] < group[j] : group[i+D] < group[j+D];
}

string s,t;

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cin>>s>>t;
    int sn = sz(s);
    s.pb(0); s+=t;
    int n = sz(s);

    for (int i=0; i<n; i++) {
        // 처음에는 맨 앞 글자로 그룹 번호 부여
        group[i] = s[i];
        // sa는 0~n-1 의 값 가짐
        sa[i] = i;
    }
    group[n] = -1;

    for (D=1; D<n; D<<=1) {
        sort(sa, sa+n, cmp);
        // tmp[i] : sa[i] 의 그룹 번호
        for (int i=0; i<n-1; i++) {
            tmp[i+1] = tmp[i] + cmp(sa[i], sa[i+1]);
        }
        for (int i=0; i<n; i++) {
            group[sa[i]] = tmp[i];
        }
    }
    // n = 1 일 때 예외처리
    group[0] = 0;

    // 이제 group[sa[i]] = i가 성립
    // 즉, group[i] : sa의 역함수, suffix[i] 의 sa 값(suffix[i] 가 사전순으로 몇번째?)
    int res = 0, residx = 0;
    for (int i=0, k=0; i<n; i++, k=k?k-1:0) {
        if (group[i] == n-1) continue;
        for (int j=sa[group[i]+1]; s[i+k]==s[j+k]; k++);
        lcp[group[i]] = k;
        if ((i < sn && sa[group[i]+1] > sn) || (i > sn && sa[group[i]+1] < sn)) {
            if (k > res) {
                res = k; residx = i;
            }
        }
    }
    cout<<res<<'\n'<<s.substr(residx, res)<<'\n';
    return 0;
}