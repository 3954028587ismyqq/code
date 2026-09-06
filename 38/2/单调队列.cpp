#include <iostream>
using namespace std;


int n, k;
int a[1000010];

int b[1000010];
class deque {
private:
	int start = 500001;
	int end = 500000;
public:
	inline int back() {return b[end];}
	inline int front() {return b[start];}
	inline bool empty() {return start > end;}
	inline void pop_back() {end--;}
	inline void pop_front() {start++;}
	inline void push_back(int i) {b[++end] = i;}
	inline void push_front(int i) {b[--start] = i;}
	inline void clear() {start = 500001, end = 500000;}
} q;

int main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n >> k;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	for (int i = 1; i <= n; i++) {
		while (!q.empty() && i - k >= q.front()) q.pop_front();
		while (!q.empty() && a[q.back()] >= a[i]) q.pop_back();
		q.push_back(i);
		if (i >= k) cout << a[q.front()] << " ";
	}
	cout << endl;
	q.clear();
	for (int i = 1; i <= n; i++) {
		while (!q.empty() && i - k >= q.front()) q.pop_front();
		while (!q.empty() && a[q.back()] <= a[i]) q.pop_back();
		q.push_back(i);
		if (i >= k) cout << a[q.front()] << " ";
	}
	cout << endl;
	return 0;
}
