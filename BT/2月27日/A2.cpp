#include <iostream>
#include <vector>
#include <queue>
using namespace std;
using ull = unsigned long long;

using node = pair<ull, ull>;
struct Compare {
	bool operator()(const node& a, const node& b) {
		return a.first * a.second < b.first * b.second;
	}
};
ull n, m;
vector<node> lu;
vector<node> rd;
bool a[250][250];
ull sum[250][250];
priority_queue<node, vector<node>, Compare> q;
int main() {
	cin >> n >> m;
	cin.ignore();
	for (ull i = 1; i <= n; i++) {
		for (ull j = 1; j <= m; j++) {
			char t;
			cin >> t;
			a[i][j] = (t == '.' ? 1 : 0);
			sum[i][j] = sum[i - 1][j] + sum[i][j - 1] - sum[i - 1][j - 1] + a[i][j];
			q.push({i, j});
		}
	}
	while (!q.empty()) {
		auto[x, y] = q.top();
		q.pop();
//		cout << x << " " << y << endl;
		for (ull i = 1; i + x <= n; i++) {
			for (ull j = 1; j + y <= m; j++) {
				ull t1 = sum[i + x][j + y] - sum[i - 1][j] - sum[i][j - 1] + sum[i - 1][j - 1];
				ull t2 = sum[i + x - 1][j + y - 1] - sum[i][j + 1] - sum[i + 1][j] + sum[i][j];
				if (t1 - t2 == (x + y - 2) * 2) {
					cout << x * y << endl;
					return 0;
				}
			}
		}
	}
	return 0;
}
