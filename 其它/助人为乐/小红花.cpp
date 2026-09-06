#include <iostream>
#include <vector>
using namespace std;


int n, m, t;
vector<int> a, b;
vector<int> ans;
int main() {
	scanf("%d%d", &n, &m);
	for (int i = 0; i < n; i++) {
		scanf("%d", &t);
		a.push_back(t);
	}
	for (int i = 0; i < m; i++) {
		scanf("%d", &t);
		b.push_back(t);
	}
	sort(b.begin(), b.end());
	ans.resize(n + m);
	// stl自带交集函数
	auto itEnd = std::set_intersection(a.begin(), a.end(), b.begin(), b.end(), ans.begin());
	ans.resize(std::distance(ans.begin(), itEnd)); // 调整结果大小
	for (auto&& it : ans) {
		cout << it << " ";
	}
	return 0;
}
