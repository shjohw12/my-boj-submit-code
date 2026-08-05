#include<bits/stdc++.h>
#define int ll
using namespace std;
using ll = long long;

mt19937 rng(0x971111);
uniform_int_distribution<int> dist(0, 1'000'000'000);
int randint() {
	return dist(rng);
}

template<typename T>
struct Node {
	Node* left, * right, * par;
	int key, size;
	T val, mn, mx, sum;
	bool flip;
	
	Node(T val = T()) : left(nullptr), right(nullptr), par(nullptr), key(randint()), size(1), val(val), mn(val), mx(val), sum(val), flip(false) {}
	
	void flip_push() {
		if (flip) {
			swap(left, right);
			if (left != nullptr) {
				left->flip ^= true;
			}
			if (right != nullptr) {
				right->flip ^= true;
			}
			flip = false;
		}
	}

	Node* update() {
		flip_push();
		mn = mx = sum = val;
		size = 1;
		if (left != nullptr) {
			left->par = this;
			size += left->size;
			mn = min(mn, left->mn);
			mx = max(mx, left->mx);
			sum += left->sum;
		}
		if (right != nullptr) {
			right->par = this;
			size += right->size;
			mn = min(mn, right->mn);
			mx = max(mx, right->mx);
			sum += right->sum;
		}
		return this;
	}
};

template<typename T>
int getsize(Node<T> *node) {
	if (node == nullptr) {
		return 0;
	}
	return node->size;
}

template<typename T>
Node<T>* merge(Node<T>* left, Node<T>* right) {
	if (left == nullptr) {
		return right;
	}
	if (right == nullptr) {
		return left;
	}
	left->flip_push();
	right->flip_push();
	if (left->key < right->key) {
		left->right = merge(left->right, right);
		return left->update();
	}
	right->left = merge(left, right->left);
	return right->update();
}

template<typename T>
pair<Node<T>*, Node<T>*> split(Node<T>* node, int k) {
	if (node == nullptr) {
		return pair(nullptr, nullptr);
	}
	node->flip_push();
	if (getsize(node->left) + 1 == k) {
		auto right = node->right;
		node->right = nullptr;
		if (right != nullptr) {
			right->par = nullptr;
		}
		return pair(node->update(), right);
	}

	if (getsize(node->left) >= k) {
		auto [left, right] = split(node->left, k);
		node->left = right;
		if (left != nullptr) {
			left->par = nullptr;
		}
		return pair(left, node->update());
	}

	auto [left, right] = split(node->right, k - (getsize(node->left) + 1));
	node->right = left;
	if (right) {
		right->par = nullptr;
	}
	return pair(node->update(), right);
}

template<typename T>
T find_kth(Node<T>* node, int k) {
	node->flip_push();
	if (getsize(node->left) + 1 == k) {
		return node->val;
	}
	if (getsize(node->left) >= k) {
		return find_kth(node->left, k);
	}
	return find_kth(node->right, k - (getsize(node->left) + 1));
}

template<typename T>
int find_idx(Node<T>* node, Node<T>* chd = nullptr) {
	if (node == nullptr) {
		return 0;
	}
	int ret = find_idx(node->par, node);
	node->flip_push();
	ret += node->right == chd || chd == nullptr ? getsize(node->left) + 1 : 0;
	return ret;
}

template<typename T>
void dfs(Node<T>* node) {
	if (node == nullptr) {
		return;
	}
	dfs(node->left);
	cout << node->val << ' ';
	dfs(node->right);
}

Node<int>* ptr[300300];


signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0);


	int n, Q; cin >> n >> Q;

	Node<int>* root = nullptr;

	for (int i = 1; i <= n; i++) {
		ptr[i] = new Node<int>(i);
		root = merge(root, ptr[i]);
	}

	while (Q--) {
		int t; cin >> t;
		if (t == 1) {
			int l, r; cin >> l >> r;
			auto [L, T] = split(root, l - 1);
			auto [M, R] = split(T, r - l + 1);
			cout << M->mn << ' ' << M->mx << ' ' << M->sum << '\n';
			M->flip ^= true;
			M->flip_push();
			root = merge(L, M);
			root = merge(root, R);
		}
		else if (t == 2) {
			int l, r, x; cin >> l >> r >> x;
			auto [L, T] = split(root, l - 1);
			auto [M, R] = split(T, r - l + 1);
			cout << M->mn << ' ' << M->mx << ' ' << M->sum << '\n';
			if (x == 0) {
				root = merge(L, M);
				root = merge(root, R);
			}
			else {
				Node<int>* M1, * M2;
				if (x > 0) {
					tie(M2, M1) = split(M, r - l + 1 - x);
				}
				else {
					tie(M2, M1) = split(M, -x);
				}
				root = merge(L, M1);
				root = merge(root, M2);
				root = merge(root, R);
			}
		}
		else if (t == 3) {
			int x; cin >> x;
			cout << find_kth(root, x) << '\n';
		}
		else {
			int x; cin >> x;
			cout << find_idx(ptr[x]) << '\n';
		}
	}

	dfs(root);
	cout << '\n';



	return 0;
}