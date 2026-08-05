#include <bits/stdc++.h>
using namespace std;

template <typename T>
struct Seg
{
	int st, en, le, ri, idx, k;
	T id, val;
	vector<T> node;

	T merge(T L, T R)
	{
		return L + R;
		// return min(L, R);
		// return max(L, R);
	}

	void init(int st, int en, T id)
	{
		this->st = st, this->en = en;
		this->id = id;
		int n = en - st + 1;
		n = 1 << (1 + __lg(n) + !!(n & (n - 1)));
		node.resize(n);
		fill(node.begin(), node.end(), id);
		_init(1, st, en);
	}

	void _init(int nidx, int st, int en)
	{
		if (st == en)
		{
			return;
		}
		int mid = (st + en) >> 1;
		_init(nidx << 1, st, mid);
		_init(nidx << 1 | 1, mid + 1, en);
		node[nidx] = merge(node[nidx << 1], node[nidx << 1 | 1]);
	}

	T solve(int le, int ri)
	{
		this->le = le, this->ri = ri;
		return solve(1, st, en);
	}

	T solve(int nidx, int st, int en)
	{
		if (st > ri || en < le || le > ri)
		{
			return 0;
		}
		if (le <= st && en <= ri)
		{
			return node[nidx];
		}
		int mid = (st + en) >> 1;
		return merge(solve(nidx << 1, st, mid), solve(nidx << 1 | 1, mid + 1, en));
	}

	void update(int idx, T val)
	{
		this->idx = idx, this->val = val;
		update(1, st, en);
	}

	void update(int nidx, int st, int en)
	{
		if (st == en)
		{
			node[nidx] = val;
			// node[nidx] = merge(node[nidx], val);
			return;
		}
		int mid = (st + en) >> 1;
		if (idx <= mid)
		{
			update(nidx << 1, st, mid);
		}
		else
		{
			update(nidx << 1 | 1, mid + 1, en);
		}
		node[nidx] = merge(node[nidx << 1], node[nidx << 1 | 1]);
	}

	int find_kth(int k)
	{
		this->k = k;
		return find_kth(1, st, en);
	}

	int find_kth(int nidx, int st, int en)
	{
		if (st == en)
		{
			return st;
		}
		int mid = (st + en) >> 1;
		if (node[nidx << 1] >= k)
		{
			return find_kth(nidx << 1, st, mid);
		}
		k -= node[nidx << 1];
		return find_kth(nidx << 1 | 1, mid + 1, en);
	}
};

signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);

	int n;
	cin >> n;

	vector<int> inv(n, -1);

	inv[0] = 0;

	Seg<int> seg;
	seg.init(0, n - 1, 1);
	seg.update(0, 0);

	for (int i = 1; i < n; i++)
	{
		int p, x;
		cin >> p >> x;
		--p;

		int idx = inv[p];

		assert(idx != -1);

		// 빈자리 n-i 개

		x = (x - 1) % (n - i) + 1;

		int rr = seg.solve(idx, n - 1);

		int ll = seg.solve(0, idx);

		int my = rr >= x ? seg.find_kth(ll + x) : seg.find_kth(x - rr);

		inv[i] = my;
		seg.update(my, 0);
	}

	vector<int> res(n);

	for (int i = 0; i < n; i++)
	{
		res[inv[i]] = i;
	}

	for (int i = 0; i < n; i++)
	{
		cout << res[i] + 1 << '\n';
	}
	return 0;
}