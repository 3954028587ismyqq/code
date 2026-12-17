#include <unordered_map>
#include <unordered_set>
#include <iostream>
#include <vector>
using namespace std;


int t;
int pd[25], w[25];
unordered_set<int> ans;
void dfs(int step, int c) {
	if (step == 6) {
		ans.insert(c);
		return;
	}
	for (int i = 1; i <= 20; i++) {
		if (step % 2 == 0 && pd[i] == 1) {
			pd[i] = 2;
			dfs(step + 1, c - w[i]);
			pd[i] = 1;
		} else if (step % 2 == 1 && pd[i] == 2) {
			pd[i] = 1;
			dfs(step + 1, c + w[i]);
			pd[i] = 2;
		}
	}
}
int main() {
	for (int i = 1; i <= 20; i++) {
		cin >> w[i];
		pd[i] = (i <= 10 ? 1 : 2);
	}
	dfs(2, 1000);
	cout << ans.size() << endl;
//	for (int i : ans) {
//		cout << i << " ";
//	}
//	cout << endl;
	return 0;
}
