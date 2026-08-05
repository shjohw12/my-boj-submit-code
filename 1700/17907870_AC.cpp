#include <stdio.h>
#include <deque>
using namespace std;

int multiTabIdx[101];
int deviceIdx[101];
int seq[101];
int latest[101];
deque <int> time[101];
int n, k;
int main()
{
    scanf("%d %d", &n, &k);
    for (int i = 1; i <= k; i++) {
        int t;
        scanf(" %d", &t);
        seq[i] = t;
        time[t].push_back(i);
        if (!latest[t]) latest[t] = i;
    }

    int connum = 0;
    int res = 0;
    for (int i = 1; i <= k; i++) {
        int t = seq[i];
        if (!deviceIdx[t]) {
            if (connum == n) {
                int lastDevice = multiTabIdx[1];
                int lastDeviceTab = 1;
                for (int i = 2; i <= n; i++) {
                    if (latest[multiTabIdx[i]] > latest[lastDevice]) {
                        lastDevice = multiTabIdx[i];
                        lastDeviceTab = i;
                    }
                }
                deviceIdx[lastDevice] = 0;
                deviceIdx[t] = lastDeviceTab;
                multiTabIdx[lastDeviceTab] = t;
                res++;
            }
            else {
                multiTabIdx[++connum] = t;
                deviceIdx[t] = connum;
            }
        }
        time[t].pop_front();
        if (time[t].size() == 0) latest[t] = k+1;
        else latest[t] = time[t][0];
    }

    printf("%d", res);
    return 0;
}