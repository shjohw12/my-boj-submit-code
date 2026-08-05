#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int N = 5e6;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    vector<bool> isprime(N+5, true);
    vector<bool> flag(N+5, false);
    isprime[0] = isprime[1] = false;
    isprime[2] = true;
    for (int i=4; i<N; i+=2) isprime[i] = false;
    for (int i=3; i<N; i+=2) {
        if (!isprime[i]) continue;
        for (int j=i*i; j<N; j+=i*2) isprime[j] = false;
    }
    priority_queue<int> pq1, pq2;
    int s1=0, s2=0;
    while (n--) {
        int a,b; cin>>a>>b;
        if (!isprime[a]) {
            if (zmrl(pq1) < 3) s2+=1000;
            else {
                int t1 = pq1.top(); pq1.pop();
                int t2 = pq1.top(); pq1.pop();
                s2+=pq1.top();
                pq1.push(t1); pq1.push(t2);
            }
        }
        else if (flag[a]) {
            s1 -= 1000;
        }
        else {
            pq2.push(a);
            flag[a] = true;
        }

        if (!isprime[b]) {
            if (zmrl(pq2) < 3) s1+=1000;
            else {
                int t1 = pq2.top(); pq2.pop();
                int t2 = pq2.top(); pq2.pop();
                s1+=pq2.top();
                pq2.push(t1); pq2.push(t2);
            }
        }
        else if (flag[b]) {
            s2 -= 1000;
        }
        else {
            pq1.push(b);
            flag[b] = true;
        }
    }

    cout << (s1 > s2 ? "소수의 신 갓대웅" : (s1 < s2 ? "소수 마스터 갓규성" : "우열을 가릴 수 없음")) << '\n';

    return 0;
}