#include <bits/stdc++.h>
#define int ll
using namespace std;
using ll = long long;
const int INF = 0x3f3f3f3f3f3f3f3f;
const int MINF = 0xc0c0c0c0c0c0c0c0;

#ifdef LOCAL
template <typename T1, typename T2>
ostream &operator<<(ostream &os, pair<T1, T2> p)
{
	return os << '(' << p.first << ' ' << p.second << ')';
}
template <typename T, size_t N>
struct tuplePrinter
{
	static ostream &print(ostream &os, T t) { return tuplePrinter<T, N - 1>::print(os, t) << ' ' << get<N - 1>(t); }
};
template <typename T>
struct tuplePrinter<T, 1>
{
	static ostream &print(ostream &os, T t) { return os << get<0>(t); }
};
template <typename... args>
ostream &print_tuple(ostream &os, tuple<args...> t)
{
	return tuplePrinter<decltype(t), sizeof...(args)>::print(os << '(', t) << ')';
}
template <typename... args>
ostream &operator<<(ostream &os, const tuple<args...> t)
{
	return print_tuple(os, t);
}
template <typename T1, typename T2, typename T3>
ostream &operator<<(ostream &os, priority_queue<T1, T2, T3> v)
{
	bool flag = false;
	os << '[';
	while (sz(v))
	{
		if (flag)
		{
			os << ' ';
		}
		flag = true;
		os << v.top();
		v.pop();
	}
	os << ']';
	return os;
}
template <typename C, typename T = typename enable_if<!is_same<C, string>::value, typename C::value_type>::type>
ostream &operator<<(ostream &os, C container)
{
	bool flag = false;
	os << '[';
	for (auto x : container)
	{
		if (flag)
		{
			os << ' ';
		}
		flag = true;
		os << x;
	}
	return os << ']';
}
void debug_out() { cerr << endl; }
template <typename Head, typename... Tail>
void debug_out(Head H, Tail... T)
{
	cerr << H;
	if (sizeof...(T))
	{
		cerr << ", ";
	}
	debug_out(T...);
}
#define debug(...) cerr << #__VA_ARGS__ << " = ", debug_out(__VA_ARGS__)
#else
#define debug(...) 0xF
#endif

int N, M, K;
vector<vector<int>> adj;
vector<pair<int, int>> edges;
vector<int> dist;
vector<int> par;
vector<bool> erased;

int Find(int x) {
	if (par[x] == -1) {
		return x;
	}
	par[x] = Find(par[x]);
	return par[x];
}

bool Union(int x, int y) {
	x = Find(x), y = Find(y);
	if (x == y) {
		return false;
	}
	par[x] = y;
	return true;
}

void Main(int testCase) {
	cin >> N >> M >> K;
	adj.resize(N);
	edges.resize(N);
	dist.resize(N, INF);
	par.resize(N);
	erased.resize(N);
	for (int i = 0; i < M; i++)
	{
		int a, b;
		cin >> a >> b;
		--a, --b;
		adj[a].push_back(b);
		adj[b].push_back(a);
		edges[i] = {a, b};
	}

	queue<int> que;
	for (int i = 0; i < K; i++) {
		int st;
		cin >> st;
		--st;
		que.push(st);
		dist[st] = 0;
	}

	while (!que.empty()) {
		int cur = que.front();
		que.pop();
		for (auto nxt : adj[cur]) {
			if (dist[nxt] > dist[cur] + 1) {
				dist[nxt] = dist[cur] + 1;
				que.push(nxt);
			}
		}
	}

	int res = 0;
	for (int le = 1, ri = N - 1; le <= ri;)
	{
		int mid = (le + ri) / 2;

		fill((erased).begin(), (erased).end(), false);

		for (int i = 0; i < N; i++)
		{
			if (dist[i] <= mid - 1) {
				erased[i] = true;
			}
		}

		fill((par).begin(), (par).end(), -1);

		bool ok = true;

		for (auto [x,y] : edges) {
			if (erased[x] || erased[y]) {
				continue;
			}
			bool r = Union(x, y);
			if (!r) {
				ok = false;
				break;
			}
		}


		if (ok) {
			res = mid;
			ri = mid - 1;
		} else {
			le = mid + 1;
		}
	}

	assert(res != 0);

	cout << res << '\n';
}

signed main() {
#ifdef LOCAL
	freopen("input.in", "r", stdin);
	freopen("debug.out", "w", stderr);
#endif

	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout << fixed << setprecision(20);

	int TestCase = 1;
	//    cin >> TestCase;
	for (int testCase = 0; testCase < TestCase; testCase++)
	{
		Main(testCase);
	}

	return 0;
}