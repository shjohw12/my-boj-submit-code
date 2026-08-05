#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



using ld = long double;
#define double ld
#define x first
#define y second
const double eps = 1e-12;
const double PI = M_PI;


template<typename T>
using point = pair<T, T>;

template<typename T>
point<T> operator+(point<T> l, point<T> r) { return pair(l.x + r.x, l.y + r.y); }

template<typename T>
point<T> operator-(point<T> l, point<T> r) { return pair(l.x - r.x, l.y - r.y); }

template<typename T>
point<T> operator*(point<T> l, T r) { return pair(l.x * r, l.y * r); }

template<typename T>
T operator*(point<T> l, point<T> r) { return l.x * r.y - l.y * r.x; }

template<typename T>
T dot(point<T> l, point<T> r) { return l.x * r.x + l.y * r.y; }

template<typename T>
int ccw(point<T> a, point<T> b, point<T> c) {
    T d = (b - a) * (c - a);
    return d < 0 ? -1 : d > 0;
    // return d < -eps ? -1 : d > eps;
}

template<typename T>
int ang(point<T> a, point<T> b, point<T> c) {
    T d = dot(a - b, c - b);
    return d < 0 ? -1 : d > 0;
    // return d < -eps ? -1 : d > eps;
}

template<typename T>
T dist2(point<T> a, point<T> b) {
    return dot(a - b, a - b);
}

template<typename T>
ld dist(point<T> a, point<T> b) {
    return sqrtl(dist2(a, b));
}

// 점 A, 선분 BC 최단거리
template<typename T>
ld line_dist(point<T> a, point<T> b, point<T> c) {
    if (ang(a, b, c) == -1) {
        return dist(a, b);
    }
    if (ang(a, c, b) == -1) {
        return dist(a, c);
    }
    return abs((b - a) * (c - a)) / dist(b, c);
}

template<typename T>
bool intersect(point<T> a, point<T> b, point<T> c, point<T> d) {
    // AB를 기준으로 C의 위치
    int c1 = ccw(a, b, c);
    // AB를 기준으로 D의 위치
    int c2 = ccw(a, b, d);

    // 네 점이 일직선 위에 있는 경우
    if (c1 == 0 && c2 == 0) {
        if (a > b) {
            swap(a, b);
        }
        if (c > d) {
            swap(c, d);
        }
        // A C B D 또는 C A D B 또는 A C D B 또는 C A B D 순서이면 교차
        // B == C 또는 A == D 이면 한 점에서 만난다
        return c <= b && a <= d;
    }

    // CD를 기준으로 A의 위치
    int c3 = ccw(c, d, a);
    // CD를 기준으로 B의 위치
    int c4 = ccw(c, d, b);

    // C,D가 AB를 기준으로 반대쪽에, A,B가 CD를 기준으로 반대쪽에 있으면 교차
    return c1 != c2 && c3 != c4;
}


// 2차원 점 (a, b)
// -> (a, b, 1)
// 2차원 직선 ax + by + c = 0
// -> (a, b, c)

// 두 점을 지나는 직선
// l = p1 * p2

// 두 직선의 교점
// p = l1 * l2

template<typename T>
using point3 = pair<pair<T, T>, T>;

template<typename T>
point3<T> operator+(point3<T> l, point3<T> r) { return pair(pair(l.x.x + r.x.x, l.x.y + r.x.y), l.y + r.y); }

template<typename T>
point3<T> operator-(point3<T> l, point3<T> r) { return pair(pair(l.x.x - r.x.x, l.x.y - r.x.y), l.y - r.y); }

template<typename T>
point3<T> operator*(point3<T> l, T r) { return pair(pair(l.x.x * r, l.x.y * r), l.y * r); }

template<typename T>
point3<T> operator*(point3<T> l, point3<T> r) {
    return pair(pair(l.x.y * r.y - l.y * r.x.y, -l.x.x * r.y + l.y * r.x.x), l.x.x * r.x.y - l.x.y * r.x.x);
}

template<typename T>
T dot(point3<T> l, point3<T> r) { return l.x.x * r.x.x + l.x.y * r.x.y + l.y * r.y; }

template<typename T>
T dist2(point3<T> a, point3<T> b) {
    return dot(a - b, a - b);
}

template<typename T>
ld dist(point3<T> a, point3<T> b) {
    return sqrtl(dist2(a, b));
}

// 점 A, 선분 BC 최단거리
template<typename T>
ld line_dist(point3<T> a, point3<T> b, point3<T> c) {
    if (ang(a, b, c) == -1) {
        return dist(a, b);
    }
    if (ang(a, c, b) == -1) {
        return dist(a, c);
    }
    return abs((b - a) * (c - a)) / dist(b, c);
}

template<typename T>
point<T> project(point3<T> p) {
    return pair(p.x.x / p.y, p.x.y / p.y);
}



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n; cin >> n;
    vector<pi> B(n);
    for (auto &i : B) {
        cin >> i.x >> i.y;
    }


    int res = 0;

    for (int i = 0; i < n; i++) {
        pi O = B[i];

        vector<pi> A;

        for (auto j : B) {
            if (j > O) {
                A.push_back(j);
            }
        }

        sort(all(A), [&](pi l, pi r) {
            int d = ccw(O, l, r);
            return d ? d > 0 : l < r;
        });


        for (int j = 0; j < sz(A); j++) {
            pi mn = pi(minf, minf);
            for (int k = j + 1; k < sz(A);) {

                if (ccw(O, A[j], A[k]) == 0) {
                    ++k;
                    continue;
                }

                int kk = k;

                while (kk < sz(A) - 1 && ccw(O, A[k], A[kk]) == 0) {
                    ++kk;
                }

                if (mn == pi(minf, minf)) {
                    mn = A[k];
                }

                for (int it = k; it <= kk; it++) {
                    if (ccw(A[j], A[it], mn) == 1 && ccw(O, mn, A[it]) != 0) {
                        ++res;
                    }
                }

                if (ccw(A[j], mn, A[k]) == 1) {
                    mn = A[k];
                }


                k = kk + 1;
            }

        }

    }




    cout << res << '\n';





    return 0;
}