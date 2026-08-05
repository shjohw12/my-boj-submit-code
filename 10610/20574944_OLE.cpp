#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 2e5+5;

int A[10];
int main() {
    char ch;
    int a = 0, cnt = 0;
    while ((ch = getchar()) != '\n') {
        if (ch > '0') cnt++;
        A[ch - '0']++;
        a += ch - '0';
    }
    if (!A[0] || !cnt) {
        printf("-1");
        return 0;
    }
    if (a % 3 == 0) {
        for (int i = 9; i >= 0; i--) {
            while (A[i]--) printf("%d", i);
        }
    }
    else if (a % 3 == 1) {
        if (A[1] + A[4] + A[7] > 0) {
            if (A[1] > 0) A[1]--, cnt--;
            else if (A[4] > 0) A[4]--, cnt--;
            else A[7]--, cnt--;
        }
        else if (A[2] + A[5] + A[8] > 1) {
            if (A[2] > 0) {
                A[2]--, cnt--;
                if (A[2] > 0) A[2]--, cnt--;
                else if (A[5] > 0) A[5]--, cnt--;
                else A[8]--, cnt--;
            }
            else if (A[5] > 0) {
                A[5]--, cnt--;
                if (A[5] > 0) A[5]--, cnt--;
                else A[8]--, cnt--;
            }
            else A[8] -= 2, cnt -= 2;
        }
        else {
            printf("-1");
            return 0;
        }
        if (!cnt) {
            printf("-1");
            return 0;
        }
        for (int i = 9; i >= 0; i--) {
            while (A[i]--) printf("%d", i);
        }
    }
    else {
        if (A[2] + A[5] + A[8] > 0) {
            if (A[2] > 0) A[2]--, cnt--;
            else if (A[5] > 0) A[5]--, cnt--;
            else A[8]--, cnt--;
        }
        else if (A[1] + A[4] + A[7] > 1) {
            if (A[1] > 0) {
                A[1]--, cnt--;
                if (A[1] > 0) A[1]--, cnt--;
                else if (A[4] > 0) A[4]--, cnt--;
                else A[7]--, cnt--;
            }
            else if (A[4] > 0) {
                A[4]--, cnt--;
                if (A[4] > 0) A[4]--, cnt--;
                else A[7]--, cnt--;
            }
            else A[7] -= 2, cnt -= 2;
        }
        else {
            printf("-1");
            return 0;
        }
        if (!cnt) {
            printf("-1");
            return 0;
        }
        for (int i = 9; i >= 0; i--) {
            while (A[i]--) printf("%d", i);
        }
    }
    return 0;
}