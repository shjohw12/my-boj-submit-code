#include<bits/stdc++.h>
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;

int main() {
    vector<int> idx[26];
    vector<int> apart[5000];
    char c=getchar();
    int n=0;
    while (c != '\n') {
        idx[c-'a'].pb(++n);
        c=getchar();
    }
    for (int k=0; k<26; k++) {
        auto it = idx[k].begin();
        while (it != idx[k].end()) {
            auto iit = next(it);
            while (iit != idx[k].end()) {
                apart[*iit-*it].pb(*it);
                ++iit;
            }
            ++it;
        }
    }
    for (int k=1; k<n; k++) sort(ahen(apart[k]));

    int res=0;

    for (int k=1; k<n; k++) {
        if (!zmrl(apart[k])) continue;
        int prv = apart[k].front();
        int t=1;
        auto it = next(apart[k].begin());
        while (it != apart[k].end()) {
            if (*it-prv == 1) ++t;
            else {
                res=max(res,t);
                t=1;
            }
            prv=*(it++);
        }
        res=max(res,t);
    }
    printf("%d", res);
    return 0;
}