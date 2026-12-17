#include <unordered_map>
#include <algorithm>
#include <iostream>
#include <queue>
using std::cin;
using std::cout;
using std::endl;
using std::find;
using std::queue;
using std::string;
using std::unordered_map;


int n;
long long cnt = 0;
int a[40], b[40];
unordered_map<int, int> left;
unordered_map<int, int> right;
int dfs(int x, int y, int p, int q) {
	++cnt;
	if (x > y || p > q) return ' ';
	int i = 0;
	while (b[i] != a[x]) i++;
	left[a[x]] = dfs(x + 1, x + i - p, p, i - 1);
	right[a[x]]  = dfs(x + i - p + 1, y, i + 1, q);
	return a[x];
}
queue<int> q;
int main() {
	cin >> n;
	for (int i = 0; i < n; i++) {
		cin >> b[i];
	}
	for (int i = 0; i < n; i++) {
		cin >> a[i];
	}
	int root = dfs(0, n - 1, 0, n - 1);
	q.push(root);
	while (q.size()) {
//		cout <<
		root = q.front();
		q.pop();
		cout << root << " ";
		// µßµ¹×óÓÒ×ÓÊ÷Ë³Ðò
		if (right[root] != ' ') q.push(right[root]);
		if (left[root] != ' ') q.push(left[root]);
	}
	return 0;
}
