#include <stdio.h>
#include <algorithm>
#include <vector>
using namespace std;

int n;
int half;
int A[51];
bool B[26][26];
int S[26][26];
int O[25];
int E[25];
bool n_prime[2000];

int power_2(int k)
{
    if (k == 0) return 1;
    if (k == 1) return 2;
    int khalf = k/2;
    return power_2(khalf) * power_2(k-khalf);
}

int f(int ost, int est, int cnt)
{
    if (cnt == half) return 2; // true
    if (S[ost][est]) return S[ost][est];
    bool sc = false;
    for (int i = 0; i < half; i++) {
        if (ost & power_2(i)) continue;
        for (int j = 0; j < half; j++) {
            if (est & power_2(j)) continue;
            if (B[i][j]) {
                if (f(ost|power_2(i), est|power_2(j), cnt+1) == 2)
                    sc = true;
            }
        }
    }
    if (sc) return S[ost][est] = 2;
    return S[ost][est] = 1;
}

int main()
{
    for (int i = 2; i < 2000; i++) {
        if (n_prime[i]) continue;
        for (int j = i*2; j < 2000; j += i) n_prime[j] = true;
    }
    scanf("%d", &n);
    int oi = 0, ei = 0;
    int t;
    scanf(" %d", &t);
    A[1] = t;
    bool even = false;
    if (t % 2 == 0) {
        E[ei++] = 1;
        even = true;
    }
    else O[oi++] = 1;
    for (int i = 2; i <= n; i++) {
        scanf(" %d", &t);
        A[i] = t;
        if (t % 2 == 0) E[ei++] = i;
        else O[oi++] = i;
    }
    if (oi != ei) {
        printf("-1");
        return 0;
    }
    half = oi;

    vector <int> vv;
    for (int i = 0; i < half; i++) {
        int left = A[O[i]];
        for (int j = 0; j < half; j++) {
            if (!n_prime[left+A[E[j]]]) {
                B[i][j] = true;
                if (O[i] == 1) vv.push_back(j);
                else if (E[j] == 1) vv.push_back(i);
            }
        }
    }

    vector <int>::iterator iter;
    vector <int> vvv;
    if (even) {
        for (iter = vv.begin(); iter != vv.end(); iter++) {
            if (f(power_2(*iter), 1, 1) == 2) vvv.push_back(A[O[*iter]]);
        }
    }
    else {
        for (iter = vv.begin(); iter != vv.end(); iter++) {
            if (f(1, power_2(*iter), 1) == 2) vvv.push_back(A[E[*iter]]);
        }
    }
    sort(vvv.begin(), vvv.end());
    for (iter = vvv.begin(); iter != vvv.end(); iter++) {
        printf("%d ", *iter);
    }
    return 0;
}