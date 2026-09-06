#include <queue>
#include <iostream>
#include <unordered_map>
#include <map>
using namespace std;


int n, k;
string s;
int id[50010];
int sp[50010];
int cnt[50010];
template<typename T>
struct cmp : public binary_function<T, T, bool>{
	constexpr bool operator()
	(const T& x, const T& y) const {
		if (cnt[x] * sp[x] != cnt[y] * sp[y]) {
			return cnt[x] * sp[x] > cnt[y] * sp[y];
		}
		return id[x] > id[y];
	}
};
priority_queue<int, vector<int>, cmp<int>> pq;
int main() {
	cin >> n >> k;
	for (int i = 1; i <= n; i++) {
		cin >> s >> id[i] >> sp[i];
		cnt[i]++;
		pq.push(i);
	}
	for (int i = 1; i <= k; i++) {
		int t = pq.top();
		cout << id[t] << endl;
		cnt[t]++;
		pq.pop(); // 刷新
		pq.push(t);
	}
	return 0;
}
