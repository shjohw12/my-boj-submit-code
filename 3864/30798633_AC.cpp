#include<bits/stdc++.h>
using namespace std;
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


struct LCP {
    // group[i] : suffix[i] 의 그룹 번호
    // sa[i] : 사전순으로 i번째 접미사의 suffix 값
    // lcp[i] : 사전순으로 i, i+1번째 접미사의 최대 공통 prefix
    vector<int> group,tmp,sa,lcp,cnt;
    string s;
    int n;

    LCP(string &s) : s(s), n(sz(s)), group(sz(s)+5), tmp(sz(s)+5), sa(sz(s)+5), lcp(sz(s)+5), cnt(max(sz(s)+5, int(128))) {
        for (int i=0; i<n; i++) {
            // sa는 0~n-1 의 값 가짐
            sa[i] = i;
            // 처음에는 맨 앞 글자로 그룹 번호 부여
            group[i] = s[i];
        }
        group[n] = tmp[n] = 0;

        for (int k=1;; k<<=1) {
            // 앞 [k, 2*k) 글자를 기준으로 counting sort
            fill(all(cnt), 0);
            for (int i=0; i<n; i++) {
                ++cnt[group[min(i+k, n)]];
            }
            for (int i=1; i<sz(cnt); i++) {
                cnt[i] += cnt[i-1];
            }

            // tmp[i] : 앞 [k, 2*k) 글자 기준으로 사전순으로 i번에 있어야 할 suffix 값
            for (int i=n-1; ~i; i--) {
                tmp[--cnt[group[min(i+k, n)]]] = i;
            }

            // 앞 [0, k) 글자를 기준으로 counting sort
            fill(all(cnt), 0);
            for (int i=0; i<n; i++) {
                ++cnt[group[i]];
            }
            for (int i=1; i<sz(cnt); i++) {
                cnt[i] += cnt[i-1];
            }

            // sa[i] : 앞 [0, 2*k) 글자 기준으로 사전순으로 i번에 있어야 할 suffix 값
            for (int i=n-1; ~i; i--) {
                sa[--cnt[group[tmp[i]]]] = tmp[i];
            }

            // tmp[sa[i]] : sa[i]의 그룹 번호, group의 임시 값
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

        for (int i=0,k=0; i<n; i++) {
            if (group[i] == n-1) continue;
            for (int j=sa[group[i]+1]; s[i+k]==s[j+k]; k++);
            lcp[group[i]] = k;
            if (k) --k;
        }
        // lcp 문제에서 인덱스 넘어가는 것 주의
    }


    pi solve(int M) {
        pi ret = pi(0,0);

        multiset<int> mn;
        multiset<int,greater<int>> mx;

        for (int i=0; i<M; i++) {
            if (i != M-1) mn.insert(lcp[i]);
            mx.insert(sa[i]);
        }

        ret = max(ret, pi(*mn.begin(), *mx.begin()));

        for (int i=M; i<n; i++) {
            mn.insert(lcp[i-1]);
            mn.erase(mn.find(lcp[i-M]));

            mx.insert(sa[i]);
            mx.erase(mx.find(sa[i-M]));
            ret = max(ret, pi(*mn.begin(), *mx.begin()));
        }

        return ret;
    }
};


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    while (1) {
        int M; cin>>M; if (M == 0) break;
        string s; cin>>s;
        if (M == 1) {
            cout<<sz(s)<<' '<<0<<'\n';
            continue;
        }

        LCP lcp(s);
        pi ret = lcp.solve(M);
        if (ret.first == 0) {
            cout<<"none"<<'\n';
        }
        else {
            cout<<ret.first<<' '<<ret.second<<'\n';
        }
    }


    return 0;
}