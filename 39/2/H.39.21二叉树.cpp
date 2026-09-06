#include <iostream>
#include <queue>
using namespace std;


int n;
string a, b;
struct node {
	node* left;
	node* right;
	char val;
};
node* dfs(int x, int y, int p, int q) {
	if (x > y || p > q) return nullptr;
	int i = b.find(a[x]);
	node* ret = new node();
	ret->left = dfs(x + 1, x + i - p, p, i - 1);
	ret->right = dfs(x + i - p + 1, y, i + 1, q);
	ret->val = a[x];
	return ret;
}
queue<node*> q;
int main() {
	cin >> n;
	a = b = "";
	for (int i = 1; i <= n; i++) {
		char ch;
		cin >> ch;
		b += ch;
	}
	for (int i = 1; i <= n; i++) {
		char ch;
		cin >> ch;
		a += ch;
	}
	node* root = dfs(0, a.size() - 1, 0, b.size() - 1);
	q.push(root);
	while (q.size()) {
		node* now = q.front();
		q.pop();
		cout << now->val << " ";
		// 颠倒左右子树顺序
		if (now->right != nullptr) q.push(now->right);
		if (now->left != nullptr) q.push(now->left);
		delete now;
	}
	return 0;
}
