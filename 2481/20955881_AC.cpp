#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1e5+5;

int n, k;
int A[N];
map <int, int> M;
int par[N];
queue <int> q;

int main() {
    scanf("%d%d", &n,&k);
    for (int i=1; i<=n; i++) {
        getchar();
        bitset<30> bs;
        bs.reset();
        for (int j=0; j<k; j++) {
            if (getchar() == '1') bs[j] = true;
        }
        int key = int(bs.to_ulong());
        A[i] = key;
        M[key] = i;
    }

    q.push(1);
    par[1] = 1;
    while (q.size()) {
        int cur = q.front();
        q.pop();
        for (int i=0; i<k; i++) {
            int next = A[cur]^(1<<i);
            auto it = M.find(next);
            if (it == M.end()) continue;
            int num = it->second;
            if (!par[num]) {
                par[num] = cur;
                q.push(num);
            }
        }
    }
    int m;
    scanf("%d", &m);
    while (m--) {
        int a;
        scanf("%d", &a);
        if (!par[a]) {
            printf("-1\n");
            continue;
        }
        stack <int> res;
        for (int i = a; i != 1; i = par[i]) res.push(i);
        printf("1 ");
        while (res.size()) {
            printf("%d ", res.top());
            res.pop();
        }
        printf("\n");
    }
    return 0;
}