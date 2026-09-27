#include <algorithm>
#include <iostream>
#include <vector>
#include <tuple>
using namespace std;


int64_t n;
int64_t sum;
int64_t a, b, c;
int64_t fa1[100010];
int64_t cn1[100010];
int64_t fa2[100010];
int64_t cn2[100010];
vector<tuple<int64_t, int64_t, int64_t>> e;
vector<tuple<int64_t, int64_t, int64_t>> e2;
int64_t find(int64_t* fa, int64_t x) {
//	cout << x << endl;
	if (fa[x] == x) return x;
	return fa[x] = find(fa, fa[x]);
}
int main() {
	cin >> n;
	for (int64_t i = 1; i <= n; i++) {
		fa1[i] = fa2[i] = i;
		cn1[i] = cn2[i] = 1;
	}
	for (int64_t i = 1; i <= n - 1; i++) {
		cin >> a >> b >> c;
		e.emplace_back(c, a, b);
		e2.emplace_back(c, a, b);
	}
	sort(e.rbegin(), e.rend());
	sort(e2.begin(), e2.end());
	for (int64_t i = 0; i < n - 1; i++) {
		auto[w1, u1, v1] = e[i];
		u1 = find(fa1, u1);
//		cout << "###########\n";
		v1 = find(fa1, v1);
//		cout << "###########\n";
		if (u1 != v1) {
			sum -= w1 * cn1[v1] * cn1[u1];
			fa1[u1] = fa1[v1];
			cn1[v1] += cn1[u1];
		}
		auto[w2, u2, v2] = e2[i];
		u2 = find(fa2, u2);
//		cout << "###########\n";
		v2 = find(fa2, v2);
//		cout << "###########\n";
		if (u2 != v2) {
			sum += w2 * cn2[v2] * cn2[u2];
			fa2[u2] = fa2[v2];
			cn2[v2] += cn2[u2];
		}
	}
	cout << sum << endl;
	return 0;
}
