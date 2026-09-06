#include <iostream>
#include <deque>
using namespace std;


int ans;
int q, n;
int a[300010];
int b[300010];
bool use[300010];
deque<int> no_use;
deque<int> t1[300010];
deque<int> t2[300010];
int main() {
	cin >> q;
	while (q--) {
		ans = 0;
		no_use.clear();
		for (int i = 0; i <= 300000; i++) {
			use[i] = 0;
			t1[i].clear();
			t2[i].clear();
		}
		cin >> n;
		for (int i = 1; i <= n; i++) {
			cin >> a[i];
			t1[a[i]].push_back(i);
		}
		for (int i = 1; i <= n; i++) {
			cin >> b[i];
			t2[b[i]].push_back(i);
		}
		for (int i = 1; i <= n; i++) {
			if (t2[a[i]].size()) {
				use[i] = true;
			} else {
				no_use.push_back(i);
			}
		}
		for (int i = 1; i <= n - 1; i++) {
			if (t1[b[i]].size()) {
				// 如果当前箱子的钥匙存在
//				cout << "当前箱子的钥匙存在" << endl;
				if (t1[b[i]].size() > 1 || t1[b[i]].front() != i) {
					// 如果箱子的钥匙数大于1或者需要交换
//					if (t1[b[i]].front() != i) {
//						cout << "需要交换" << endl;
//					} else {
//						cout << "箱子的钥匙数大于1" << endl;
//					}
					swap(a[t1[a[i]].front()], a[i]);
					ans++;
				}
			} else if (no_use.size() && t2[a[i]].size()) {
				// 如果钥匙会用上且有用不上的占位符
//				cout << "钥匙会用上且有用不上的占位符" << endl;
				t1[a[i]].push_back(no_use.front());
				swap(a[i], a[no_use.front()]);
				no_use.pop_back();
			} else if (t2[a[i]].empty()) {
//				 如果钥匙用不上
//				cout << "钥匙用不上" << endl;
				while (t1[a[i]].size()) {
					no_use.push_back(t1[a[i]].front());
					t1[a[i]].pop_back();
				}
			}
			if (t1[a[i]].size()) t1[a[i]].pop_front();
			if (t1[a[i]].size()) t2[b[i]].pop_front();
//			for (int i = 1; i <= n; i++) {
//				cout << a[i] << " ";
//			}
//			cout << endl;
		}
		if (a[n] == b[n] >> 1) ans++;
		cout << ans << endl;
	}
	return 0;
}
/*
1
3
1 1 2
1 2 3
*/
