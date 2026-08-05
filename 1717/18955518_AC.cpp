#include <bits/stdc++.h>
using namespace std;
int s[1000001];

int f(int a) {
    if (s[a] == a) return a;
    return s[a] = f(s[a]);
}

void u(int a, int b) {
    a = f(a); b = f(b);
    if (a == b) return;
    s[a] = b;
}


int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    for (int i = 1; i <= n; i++) s[i] = i;
    while (m--) {
        int check, a, b;
        scanf(" %d %d %d", &check, &a, &b);
        if (check) {
            if (f(a) == f(b)) printf("yes\n");
            else printf("no\n");
        }
        else u(a, b);
    }
    return 0;
}