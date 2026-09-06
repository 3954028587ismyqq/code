#include <iostream>
#include <numeric>
#include <climits>
#include <stack>
#include <queue>
#include <set>
using namespace std;


int n;
string s;
stack<char> k;
deque<char> q;
char minn[100010];
multiset<char> ms;
int main() {
	cin >> n >> s;
	minn[0] = CHAR_MAX;
	q = {s.begin(), s.end()};
	ms.insert(s.begin(), s.end());
	for (const char& c : q) {
		minn[ms.size()] = *ms.begin();
		ms.erase(ms.find(c));
	}
//  for (int i = 1; i <= n; i++) cout << minn[i];
//  return 0;
	for (int i = 1; i <= n; i++) {
		if (k.empty() || minn[q.size()] < k.top()) {
//          printf("\033[32m%d %c\t", q.size(), q.front());
			while (q.front() != minn[q.size()]) {
				k.push(q.front());
				q.pop_front();
			}
//          printf("%d %c\033[0m\n", q.size(), q.front());
			cout << q.front();
			q.pop_front();
		} else {
			cout << k.top();
			k.pop();
		}
	}
	return 0;
}
