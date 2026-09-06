#include <iostream>
#include <string>
#include <queue>
using namespace std;


int main() {
	string s, t;
	cin >> s >> t;
	int l = s.size();
	int n = t.size();
	long long eq = 0;
	for (int i = 0; i < l; i++) {
		eq += static_cast<long long>(s[i]) * s[i] * s[i];
	}
	queue<char> q;
	long long sum = 0;
	int cnt = 0;
	for (int i = 0; i < n; i++) {
		q.push(t[i]);
		sum += static_cast<long long>(t[i]) * t[i] * t[i];
		if (q.size() > l) {
			sum -= static_cast<long long>(q.front()) * q.front() * q.front();
			q.pop();
		}
		if (sum == eq) {
			cnt++;
		}
	}
	cout << cnt;
	return 0;
}

