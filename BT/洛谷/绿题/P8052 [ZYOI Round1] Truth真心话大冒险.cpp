#include <algorithm>
#include <iostream>
#include <queue>
using namespace std;


int n, t, maxn;
int a[20010];
bool vis[20010][20010];
bool f[20010][20010];
bool cmp(int a, int b) {
	if (vis[a][b]) return f[a][b];
	else if (vis[b][a]) return f[a][b] = !f[b][a];
	vis[a][b] = 1;
	int t;
	cout << "1 " << maxn << " " << a << " " << b << endl;
	cin >> t;
	if (t == a) return f[a][b] = 1;
	else return 0;
}
int main() {
	cin >> n;
	queue<int> s;
	for (int i = 1; i <= n; i++) {
		a[i] = i;
		s.push(i);
	}
	while (s.size() >= 3) {
		int a1 = s.front(); s.pop();
		int a2 = s.front(); s.pop();
		int a3 = s.front(); s.pop();
		cout << "1 " << a1 << " " << a2 << " " << a3 << endl;
		cin >> t;
		if (t != a1) s.push(a1);
		if (t != a2) s.push(a2);
		if (t != a3) s.push(a3);
	}
	int a1 = s.front(); s.pop();
	int a2 = s.front(); s.pop();
	cout << "2 " << a1 << " " << a2 << endl;
	cin >> maxn;
	sort(a + 1, a + n + 1, cmp);
	cout << 3 << " ";
	for (int i = 1; i <= n; i++) {
		cout << a[i] << " ";
	}
	cout << endl;
	return 0;
}
