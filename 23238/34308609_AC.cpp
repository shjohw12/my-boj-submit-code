#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


const int sq = sqrt(100100);

struct Query {
    int le, ri, idx;
    bool operator<(const Query &O) {
        int ls = le / sq, rs = O.le / sq;
        return ls != rs ? ls < rs : ri < O.ri;
    }
};

int A[100100];
int res[100100];

int cnt[100100];

int bucket_cnt[sq + 100][100100];
// cnt[i][j] = bucket i 에서 j번 나온 거의 개수

int mx[sq + 100];
// mx[i] = bucket i 에서 최댓값

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n, Q; cin >> n >> Q;
    vector<int> zip(n);
    for (int i = 1; i <= n; i++) {
        cin >> A[i];
        zip[i - 1] = A[i];
    }

    sort(all(zip));
    zip.erase(unique(all(zip)), zip.end());

    for (int i = 1; i <= n; i++) {
        A[i] = lower_bound(all(zip), A[i]) - zip.begin();
    }


    vector<Query> query(Q);
    for (int i = 0; i < Q; i++) {
        cin >> query[i].le >> query[i].ri;
        query[i].idx = i;
    }

    sort(all(query));

    for (int i = 0; i < sz(zip) - 1; i++) {
        ++bucket_cnt[i / sq][0];
    }

    for (int lp = 1, rp = 0, q = 0; q < Q; q++) {
        auto [le, ri, idx] = query[q];

        // 늘어나는 거
        while (rp < ri) {
            int a = A[rp + 1];

            int num = a / sq;

            --bucket_cnt[num][cnt[a]];

            ++cnt[a];

            ++bucket_cnt[num][cnt[a]];

            mx[num] = max(mx[num], cnt[a]);

            ++rp;
        }

        while (lp > le) {
            int a = A[lp - 1];

            int num = a / sq;

            --bucket_cnt[num][cnt[a]];

            ++cnt[a];

            ++bucket_cnt[num][cnt[a]];

            mx[num] = max(mx[num], cnt[a]);

            --lp;
        }

        // 줄어드는 거
        while (rp > ri) {
            int a = A[rp];

            int num = a / sq;

            if (bucket_cnt[num][cnt[a]] == 1 && mx[num] == cnt[a]) {
                --mx[num];
            }

            --bucket_cnt[num][cnt[a]];

            --cnt[a];

            ++bucket_cnt[num][cnt[a]];


            --rp;
        }

        while (lp < le) {
            int a = A[lp];

            int num = a / sq;

            if (bucket_cnt[num][cnt[a]] == 1 && mx[num] == cnt[a]) {
                --mx[num];
            }

            --bucket_cnt[num][cnt[a]];

            --cnt[a];

            ++bucket_cnt[num][cnt[a]];

            ++lp;
        }


        int curmax = 0;

        for (int i = (sz(zip) - 1) / sq; i >= 0; i--) {
            curmax = max(curmax, mx[i]);
        }

        int ans = -1;

        for (int i = (sz(zip) - 1) / sq; i >= 0; i--) {
            if (mx[i] == curmax) {

                for (int j = min(sz(zip) - 1, (i + 1) * sq - 1); j >= i * sq; j--) {
                    if (cnt[j] == curmax) {
                        ans = j;
                        break;
                    }
                }


                break;
            }
        }

        assert(~ans);

        res[idx] = zip[ans];
    }


    for (int i = 0; i < Q; i++) {
        cout << res[i] << '\n';
    }



    return 0;
}