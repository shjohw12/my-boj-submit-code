#include <bits/stdc++.h>
using namespace std;
#define pb push_back
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 1e5+5;

int group[nsize];
char s[nsize];
int sufarr[nsize];
int t = 1;

bool cmp(int i, int j) {
    if (group[i] != group[j]) return group[i] < group[j];
    return group[i+t] < group[j+t];
}

int main() {
    scanf("%s", s);
    int l = strlen(s);
    group[l] = -1;
    for (int i = 0; i < l; i++) {
        group[i] = s[i];
    }
    for (int i = 0; i < l; i++) {
        sufarr[i] = i;
    }
    while (t <= l) {
        sort(sufarr, sufarr+l, cmp);
        vector <int> newgroup(l+1);
        newgroup[l] = -1;
        newgroup[sufarr[0]] = 0;
        for (int i = 1; i < l; i++) {
            if (cmp(sufarr[i-1], sufarr[i])) {
                newgroup[sufarr[i]] = newgroup[sufarr[i-1]] + 1;
            }
            else newgroup[sufarr[i]] = newgroup[sufarr[i-1]];
            // t만큼뒤의 부분접미사도 아직 같은 그룹
        }
        for (int i = 0; i < l; i++) group[i] = newgroup[i];
        t *= 2;
    }
    for (int i = 0; i < l; i++) {
        printf("%d\n", sufarr[i]);
    }
    return 0;
}