#include <stdio.h>
#include <memory.h>
#include <algorithm>
#include <vector>
#include <map>
using namespace std;

map <int, vector <int> > M;
int A[2000];
int B[2000];

int main()
{
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) scanf(" %d", B+i);
    sort(B, B+n);
    int prev = B[0];
    A[0] = prev;
    int nn = 1;
    int maxseq = 1, curseq = 1;
    for (int i = 1; i < n; i++) {
        int cur = B[i];
        if (cur > prev) {
            if (curseq > maxseq) maxseq = curseq;
            curseq = 1;
            A[nn++] = cur;
            prev = cur;
        }
        else curseq++;
    }
    if (curseq > maxseq) maxseq = curseq;
    if (nn == 1) {
        printf("%d", maxseq);
        return 0;
    }
    if (nn == 2) {
        printf("%d", (maxseq > 2) ? maxseq : 2);
        return 0;
    }
    n = nn;
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            int left = A[i];
            int dif = A[j] - left;
            if (M.find(dif) == M.end()) {
                vector <int> v;
                v.push_back(left);
                M.insert(make_pair(dif, v));
            }
            else M[dif].push_back(left);
        }
    }
    map < int, vector <int> >::iterator mit;
    for (mit = M.begin(); mit != M.end(); mit++) {
        int dif = mit -> first;
        vector <int> v = mit -> second;
        sort(v.begin(), v.end());
        int vsize = v.size();
        bool selected[2000];
        memset(selected, false, sizeof(selected));
        for (int i = 0; i < vsize - 1; i++) {
            if (selected[i]) continue;
            selected[i] = true;
            int prev = v[i];
            int curseq = 2;
            for (int j = i + 1; j < vsize; j++) {
                if (selected[j]) continue;
                int cur = v[j];
                int curdif = cur - prev;
                if (curdif > dif) break;
                else if (curdif == dif) {
                    selected[j] = true;
                    prev = cur;
                    curseq++;
                }
            }
            if (curseq > maxseq) maxseq = curseq;
        }
        if ( (maxseq < 2) && (vsize == 1) ) maxseq = 2;
    }
    printf("%d", maxseq);
    return 0;
}