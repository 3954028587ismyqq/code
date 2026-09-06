#include<iostream>
using namespace std;
const int maxl = 100100;


string S;
int n, ans;
int p[maxl * 2];
int main() {
	cin >> S;
	n = S.size();
	for (int i = n - 1; i >= 0; i--) { //插入相邻字符之间的#
		S.insert(i, 1, '#');
	}
	S = S + "#^"; //补充结尾
	S = "$#" + S; //补充开头
	int id = 0, mx = 0;
	for (int i = 1; S[i] != '^'; i++) {
		if (i <= mx) {
			p[i] = min(mx - i, p[2 * id - i]);
		} else {
			p[i] = 0;
		}
		while (S[i - p[i]] == S[i + p[i]]) {
			p[i]++;
		}
		p[i]--;
		if (i + p[i] > mx) {
			id = i;
			mx = i + p[i];
		}
	}
	for (int i = 0; i < n; i++) {
		ans += (p[i] + 1) / 2;
	}
	cout << ans;
	return 0;
}
