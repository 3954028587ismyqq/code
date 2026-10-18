#include <iostream>

using namespace std;

void solve() {
	int T;
	cin >> T;
	while (T--) {
		int n;
		cin >> n;
		int x;
		// 读取并忽略数组 a 的输入
		for (int i = 0; i < n; ++i) {
			cin >> x;
		}
		// 读取并忽略数组 b 的输入
		for (int i = 0; i < n; ++i) {
			cin >> x;
		}
		// 根据推导，答案永远是偶数
		cout << "0!" << "\n";
	}
}

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	solve();
	return 0;
}
