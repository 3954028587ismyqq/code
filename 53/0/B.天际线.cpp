#include <algorithm>
#include <iostream>
#include <vector>
#include <tuple>
#include <queue>
using namespace std;


int n, l, h, r;
vector<int> query;
vector<tuple<int, int, int>> a;
priority_queue<pair<int, int>> pq;
int main() {
	while (cin >> l >> h >> r) {
		query.emplace_back(l);
		query.emplace_back(r);
		a.emplace_back(l, h, r - 1);
	}
	int last_ans = 0;
	pq.push({0, 0x3fffffff});
	sort(a.rbegin(), a.rend());
	sort(query.begin(), query.end());
//	cout << "a:\n";
//	for (auto i = a.rbegin(); i != a.rend(); i++) {
//		auto[a, b, c] = *i;
//		cout << "\t" << a << " " << b << " " << c << endl;
//	}
//	cout << "query: ";
//	for (int i : query) cout << i << " ";
//	cout << endl;
	for (int ask : query) {
		while (a.size() && get<0>(*a.rbegin()) <= ask) {
			pq.push({get<1>(*a.rbegin()), get<2>(*a.rbegin())});
			a.pop_back();
		}
		while (pq.size() && pq.top().second < ask) pq.pop();
		if (pq.top().first == last_ans) continue;
		cout << ask << " " << pq.top().first << " ";
		last_ans = pq.top().first;
	}
	return 0;
}
