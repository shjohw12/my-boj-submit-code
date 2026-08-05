#include <stdio.h>
#include <iostream>
#include <string>
#include <map>
using namespace std;

map <string, int> M;
int set[200001];
int elem[200001];
int ran[200001];

int find(int node)
{
    if (set[node] == node) return node;
    return set[node] = find(set[node]);
}

void unite(int n1, int n2)
{
    n1 = find(n1);
    n2 = find(n2);
    if (n1 != n2) {
        if (ran[n1] < ran[n2]) {
            set[n1] = n2;
            elem[n2] += elem[n1];
            cout << elem[n2] << '\n';
        }
        else {
            set[n2] = n1;
            if (ran[n1] == ran[n2]) ran[n1]++;
            elem[n1] += elem[n2];
            cout << elem[n1] << '\n';
        }
    }
    else cout << elem[n1] << '\n';
}

int main()
{
    ios::sync_with_stdio(false);
    int TC;
    cin >> TC;
    while (TC--) {
        int F;
        cin >> F;
        for (int i = 1; i <= 2*F; i++) {
            set[i] = i;
            elem[i] = 1;
            ran[i] = 0;
        }
        M.clear();
        int idx = 0;
        while (F--) {
            string s1, s2;
            cin >> s1;
            cin >> s2;
            int n1, n2;
            map <string, int>::iterator iter;
            if ( (iter = M.find(s1)) == M.end() ) M.insert(make_pair(s1, n1=(++idx)));
            else n1 = (*iter).second;
            if ( (iter = M.find(s2)) == M.end() ) M.insert(make_pair(s2, n2=(++idx)));
            else n2 = (*iter).second;
            unite(n1, n2);
        }
    }
    return 0;
}