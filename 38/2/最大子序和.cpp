#include <iostream>
#include <deque>
using namespace std;


int n, m;
int a[1000010];

int b[1000010];
//class deque {
//private:
//	int start = 500001;
//	int end = 500000;
//public:
//	inline int back() {return b[end];}
//	inline int front() {return b[start];}
//	inline bool empty() {return start > end;}
//	inline void pop_back() {end--;}
//	inline void pop_front() {start++;}
//	inline void push_back(int i) {b[++end] = i;}
//	inline void push_front(int i) {b[--start] = i;}
//	inline void clear() {start = 500001, end = 500000;}
//};

deque<int> q;
int ans = 0;
int main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		a[i] += a[i - 1];
	}
	q.push_back(0);
	for (int i = 1; i <= n; i++) {
		while (!q.empty() && i - m >= q.front()) q.pop_front();
		while (!q.empty() && a[q.back()] >= a[i]) q.pop_back();
		if (!q.empty()) {
			ans = max(ans, a[i] - a[q.front()]);
		}
		q.push_back(i);
	}
	cout << ans + 1 << endl;
	return 0;
}
