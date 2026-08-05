#include <stdio.h>
#include <vector>
#include <set>
using namespace std;

vector <int> A[100001];
set < pair <int, int> > G;
vector <int> v1;
vector <int> v2;
bool B[100001];
int n;
int main()
{
    int edgeNum = 0;
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        int k;
        scanf(" %d", &k);
        while (k--) {
            int enemy;
            scanf(" %d", &enemy);
            G.insert(make_pair(i, enemy));
            if (enemy < i) continue;
            A[i].push_back(enemy);
        }
    }

    for (int i = 1; i <= n; i++) {
        if (B[i]) continue;
        v1.push_back(i);
        B[i] = true;
        vector <int> v = A[i];
        vector <int>::iterator vi;
        for (vi = v.begin(); vi != v.end(); vi++) {
            int j = *vi;
            set <int> s;
            vector <int>::iterator ivi;
            for (ivi = v.begin(); ivi != v.end(); ivi++) {
                int in = *ivi;
                if (*ivi == j) continue;
                s.insert(in);
            }
            vector <int> rv = A[j];
            for (ivi = rv.begin(); ivi != rv.end(); ivi++) {
                int in = *ivi;
                s.insert(in);
            }
            set <int>::iterator si;
            bool cut = false;
            for (si = s.begin(); si != s.end(); si++) {
                int ll = *si;
                int con = 0;
                set <int>::iterator isi;
                for (isi = s.begin(); isi != s.end(); isi++) {
                    int rr = *isi;
                    if (ll == rr) continue;
                    if (G.find(make_pair(ll, rr)) != G.end()) con++;
                    if (con >= 2) {
                        cut = true;
                        break;
                    }
                }
                if (cut) break;
            }
            if (cut) {
                if (!B[j]) {
                    v2.push_back(j);
                    B[j] = true;
                }
            }
            else {
                if (!B[j]) {
                    v1.push_back(j);
                    B[j] = true;
                }
                set <int>::iterator si;
                for (si = s.begin(); si != s.end(); si++) {
                    int vv = *si;
                    if (!B[vv]) {
                        v2.push_back(vv);
                        B[vv] = true;
                    }
                }
            }
        }
    }
    if (v2.size() == 0) {
        v2.push_back(v1.back());
        v1.pop_back();
    }
    printf("%d", v1.size());
    vector <int>::iterator iter;
    for (iter = v1.begin(); iter != v1.end(); iter++) printf(" %d", *iter);
    printf("\n%d", v2.size());
    for (iter = v2.begin(); iter != v2.end(); iter++) printf(" %d", *iter);
    return 0;
}