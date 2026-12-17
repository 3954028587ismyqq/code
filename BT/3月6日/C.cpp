#include <unordered_set>
#include <iostream>
#include <queue>
using namespace std;


int n;
string s, ts;
priority_queue<int, vector<int>, greater<int>> q;
int main() {
	cin >> n;
	q.push(1);
	while ((int)s.size() < n) {
		int i = q.top();
		q.pop();
		ts = to_string(i);
		if ((int)ts.size() > n) {
			cout << ts.substr(0, n);
			return 0;
		}
		cout << ts;
		n -= ts.size();
		ts = to_string(2 * i + 1);
		q.push(2 * i + 1);
		ts = to_string(4 * i + 5);
		q.push(4 * i + 5);
	}
	while (n) {
		int i = q.top();
		q.pop();
		ts = to_string(i);
		if ((int)ts.size() > n) {
			cout << ts.substr(0, n);
			return 0;
		}
		cout << ts;
		n -= ts.size();
	}
	return 0;
}
