#include<bits/stdc++.h>
#define zmrl(x) int((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    char A[1515], B[1515]; cin>>(A+1)>>(B+1);
    int n = strlen(A+1), m = strlen(B+1);
    int len = min(n,m);
    for (int i=len; i>=1; i--) {
        set<vector<short> > s;
        vector<short> v(26, 0);
        for (int j=1; j<=i; j++) {
            v[A[j]-'a']++;
        }
        s.insert(v);
        for (int j=i+1; j<=n; j++) {
            v[A[j]-'a']++;
            v[A[j-i]-'a']--;
            s.insert(v);
        }
        for (int j=0; j<26; j++) v[j]=0;
        for (int j=1; j<=i; j++) {
            v[B[j]-'a']++;
        }
        if (s.count(v)) {
            cout<<i<<'\n';
            return 0;
        }
        for (int j=i+1; j<=m; j++) {
            v[B[j]-'a']++;
            v[B[j-i]-'a']--;
            if (s.count(v)) {
                cout<<i<<'\n';
                return 0;
            }
        }
    }
    cout<<0<<'\n';
    return 0;
}