#include <stdio.h>
#include <algorithm>
using namespace std;

char A[15];
char comb[15];
int l, c;

void combination(int seq, int idx)
{
    if (seq == l) {
        int aeiou = 0;
        for (int i = 0; i < l - 1; i++) {
            char q = comb[i];
            for (int j = i + 1; j < l; j++) {
                char p = comb[j];
                if (q == p) return;
            }
        }
        for (int i = 0; i < l; i++) {
            char q = comb[i];
            if ((q=='a')||(q=='e')||(q=='i')||(q=='o')||(q=='u')) aeiou++;
        }
        if ((aeiou > 0) && (c-aeiou > 1)) {
            for (int i = 0; i < l; i++) printf("%c", comb[i]);
            printf("\n");
        }
        return;
    }
    for (int i = idx; i <= c - l + seq; i++) {
        comb[seq] = A[i];
        combination(seq + 1, i + 1);
    }
}

int main()
{
    scanf("%d %d", &l, &c);
    for (int i = 0; i < c; i++) {
        scanf(" %c", A+i);
    }
    sort(A, A+c);
    combination(0, 0);
    return 0;
}