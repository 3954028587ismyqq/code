#include <iostream>
#include <queue>
using namespace std;


int n;
queue<int> q;
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		q.push(i);
	}
	while (q.size()) {
		q.push(q.front());
		q.pop();
		cout << q.front() << endl;
		q.pop();
	}
	return 0;
}
