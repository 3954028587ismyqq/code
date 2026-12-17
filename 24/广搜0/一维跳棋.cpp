#include <unordered_map>
#include <algorithm>
#include <iostream>
#include <queue>
using namespace std;


int n;
int k;
string str_t;
struct p;
queue<p> q;
unordered_map<string, bool> mp;
bool in(int x) {
	return 1 <= x && x <= n * 2 + 1;
}
struct p {
	int k;
	string maze;
	vector<int> ks;
//	vector<string> ms;
	inline void move(int x) {
		p t = *this;
		swap(t.maze[t.k], t.maze[x]);
		t.k = x;
		t.ks.push_back(t.k);
//		t.ms.push_back(t.maze);
		if (!mp[t.maze]) {
			q.push(t);
		}
	}
};
int main() {
	cin >> n;
	str_t = " ";
	for (int j = 0; j < n; j++) {
		str_t += '1';
	}
	str_t += '0';
	for (int j = 0; j < n; j++) {
		str_t += '2';
	}
	p t;
	swap(str_t[n], str_t[n+1]);
	t.maze = str_t;
	t.ks = vector<int>();
//	t.ms = vector<string> {str_t};
	t.k = n;
	q.push(t);
	swap(str_t[n], str_t[n+1]);
	reverse(str_t.begin()+1, str_t.end());
//	printf("\n%s\n\n", str_t.c_str());
//	printf("cin end\n");
	while (!q.empty()) {
		t = q.front();
//		printf("%d %s\n", t.k, t.maze.c_str());
		q.pop();
//		printf("->>mp[%s] = %s\n", t.maze.c_str(), (mp[t.maze] ? "true" : "false"));
		if (t.maze == str_t) {
//			printf("break\n");
			break;
		}
		if (!mp[t.maze]) {
			if (in(t.k + 1)) {
				mp[t.maze] = true;
				t.move(t.k + 1);
			}
			if (in(t.k - 1)) {
				mp[t.maze] = true;
				t.move(t.k - 1);
			}
			if (in(t.k - 2) && t.maze[t.k - 1] != t.maze[t.k - 2]) {
				mp[t.maze] = true;
				t.move(t.k - 2);
			}
			if (in(t.k + 2) && t.maze[t.k + 1] != t.maze[t.k + 2]) {
				mp[t.maze] = true;
				t.move(t.k + 2);
			}
		}
//		printf("\t->q(szie:%d) : ",q.size());
//		for (auto it : q) {
//			printf("%s ", it.maze.c_str());
//		}
//		printf("\n");
	}
	cout << n << " ";
	int i = 1;
	for (auto it : t.ks) {
		i = (i + 1) % 5;
		cout << it << " ";
		if (!i) {
			cout << endl;
		}
	}
//	cout << endl;
//	for (int i = 0; i < t.ms.size(); i++) {
//		printf("%d %s\n", i + 1, t.ms[i].c_str());
//	}
	return 0;
}
