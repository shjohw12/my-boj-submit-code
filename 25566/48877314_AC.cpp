#pragma GCC optimize("Ofast")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,avx,avx2")
#include<bits/stdc++.h>
#include<sys/stat.h>
#include<sys/mman.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
const int minf = 0xc0c0c0c0;


char* INPUT;

// mmap
inline void get(int& n) {
    n = 0;
    bool flag = false;
    if (*INPUT == '-') {
        flag = true;
        ++INPUT;
    }
    for (char i = *INPUT++; i & 16; n = (n << 1) + (n << 3) + (i & 15), i = *INPUT++);
    if (flag) {
        n = -n;
    }
}

signed main() {
    struct stat stt; fstat(0, &stt);
    INPUT = (char*)mmap(0, stt.st_size, PROT_READ, MAP_SHARED, 0, 0);

    int n; get(n);
    vector<array<int, 3>> arr(n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < 3; j++) {
            get(arr[i][j]);
        }
        arr[i][1] = -arr[i][1];
    }

    sort(all(arr));

    vector<int> v;
    vector<long long> imos(n + 1);

    int prv = minf;

    for (int i = 0; i < n; i++) {
        arr[i][1] = -arr[i][1];
        if (arr[i][1] > prv) {
            prv = arr[i][1];
            imos[sz(v)] += arr[i][2];
            v.push_back(arr[i][1]);
            imos[sz(v)] -= arr[i][2];
        }
        else {
            int idx = lower_bound(all(v), arr[i][1]) - v.begin();
            imos[idx] += arr[i][2];
            imos[sz(v)] -= arr[i][2];
        }
    }

    for (int i = 0; i < n; i++) {
        imos[i + 1] += imos[i];
    }

    printf("%lld\n", *max_element(all(imos)));

    return 0;
}