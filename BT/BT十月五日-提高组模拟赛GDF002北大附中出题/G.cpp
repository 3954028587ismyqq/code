#include <deque>
#include <iostream>
#include <unordered_map>
using namespace std;


int n, cnt = 0;
int a[1000010], b[1000010];
unordered_map<int, unordered_map<int, bool>> mp;
void dfs(int x, int y) {
	printf("(%d, %d)\n", x, y);
	if (mp[x + 1][y + 1]) {
		mp[x + 1][y + 1] = 0;
		dfs(x + 1, y + 1);
	} else if (mp[x + 1][y]) {
		mp[x + 1][y] = 0;
		dfs(x + 1, y);
	} else if (mp[x + 1][y - 1]) {
		mp[x + 1][y - 1] = 0;
		dfs(x + 1, y - 1);
	}
}
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[n - i + 1] >> b[n - i + 1];
		a[i] = 1000000 - a[i];
		b[i] = 1000000 - b[i];
		mp[a[i]][b[i]] = 1;
	}
	for (int i = 1, l = 1; i <= n; i++) {
		if (i != 1 && a[i] != a[i - 1]) {
			for (int j = i - 1; j >= l; j--) {
				printf("===>\t(%d, %d)\n", a[j], b[j]);
				if (!mp[a[j]][b[j]]) continue;
				printf("\n");
				cnt++;
				dfs(a[j], b[j]);
			}
			l = i;
		}
	}
	cout << cnt << endl;
	return 0;
}
