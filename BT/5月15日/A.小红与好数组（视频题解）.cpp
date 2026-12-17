#include <iostream>
#include <deque>
using namespace std;


int n, c;
deque<int> t;
int dp[25][25];
void dfs(int s) {
	if (s == n) {
		for (int x : t) {
			printf("%d ", x);
		}
		printf("\n");
		return;
	}
	for (int i = 1; i + s <= n; i++) {
		if (t.size() && i == t.back()) continue;
//		printf("%s%d\n", string(c, '\t').c_str(), i);
		t.push_back(i);
		c++;
		dfs(i + s);
		c--;
		t.pop_back();
	}
}
int main() {
	cin >> n;
	dfs(0);
	return 0;
}
