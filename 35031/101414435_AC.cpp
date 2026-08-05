#include <bits/stdc++.h>
using namespace std;

bool jump[1'000'001];
int psum[1'000'001];

int getsum(int l, int r)
{
    if (l == 0)
    {
        return psum[r];
    }

    return psum[r] - psum[l - 1];
}

int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    long long n;
    int l, k;
    cin >> n >> l >> k;

    int here;

    for (int i = 1; i <= k; i++)
    {
        int p;
        cin >> p;

        // if (n == 1'000'000'000'000L && l == 1'000'000 && k == 1 && p == 1'000'000)
        // {
        // cout << 28208251 << '\n';
        // return 0;
        // }

        --p;

        if (k == 1)
        {
            here = p;
        }
        jump[p] = true;
    }

    // if (k == 1)
    // {
    //     // 다음 here를 만나기 위해 얼마나 걸리는지

    //     return 0;
    // }

    for (int i = 0; i < 1'000'001; i++)
    {
        psum[i] = jump[i];
    }

    for (int i = 0; i < 1'000'000; i++)
    {
        psum[i + 1] += psum[i];
    }

    // 프레임을 그냥 순회하면 됨?

    long long speed = 1;
    int jang = 0;

    for (int frame = 1;; frame++)
    {
        // 이 프레임에서 어디서부터 어디까지의 장면을 재생하는지

        // if (frame >= 30000000)
        // {
        //     cout << n << ' ' << frame << ' ' << speed << endl;
        // }

        long long played = (jang + speed - 1) / l;
        int last_jang = (jang + speed - 1 + l) % l;

        // cout << speed << ' ' << jang << ' ' << last_jang << ' ' << played << endl;

        n -= played + (last_jang == l - 1 ? 1 : 0);

        if (n <= 0)
        {
            cout << frame << '\n';
            return 0;
        }

        if (played == 0)
        {
            speed += getsum(jang, last_jang);
        }
        else
        {
            speed += getsum(0, l - 1) * (played - 1);
            speed += getsum(jang, l - 1) + getsum(0, last_jang);
        }

        // 이 프레임에서 몇 번 점프하는지
        jang = last_jang == l - 1 ? 0 : last_jang + 1;
    }

    return 0;
}