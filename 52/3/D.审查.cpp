#include<bits/stdc++.h>
using namespace std;


int cnt, s2[100010], s3[100010], n, wei, top;
string s1, s;
queue<int>q;
struct data {
	int b[26], fail, isword; 
} a[1000001];
void build(string t) {
	int root = 0;
	for (int i = 0; t[i]; i++) {
		int x = t[i] - 'a';
		if (!a[root].b[x])a[root].b[x] = ++cnt;
		root = a[root].b[x];
	}
	a[root].isword = t.size();
}
int main() {
	cin >> s;
	scanf("%d", &n);
	for (int i = 1; i <= n; i++) {
		cin >> s1;
		build(s1);
	}
	for (int i = 0; i < 26; i++) {
		if (a[0].b[i]) {
			q.push(a[0].b[i]);
		}
	}
	while (!q.empty()) {
		int k = q.front();
		q.pop();
		for (int i = 0; i < 26; i++) {
			if (a[k].b[i]) {
				a[a[k].b[i]].fail = a[a[k].fail].b[i];
				q.push(a[k].b[i]);
			} else {
				a[k].b[i] = a[a[k].fail].b[i];
			}
		}
	}
	int root = 0;
	while (wei < s.size()) {
		int x = s[wei] - 'a';
		root = a[root].b[x];
		s2[++top] = root;
		s3[top] = wei;
		if (a[root].isword) {
			top -= a[root].isword;
			if (top == 0) {
				root = top;
			} else {
				root = s2[top];
			}
		}
		wei++;
	}
	for (int i = 1; i <= top; i++) {
		cout << s[s3[i]];
	}
	putchar('\n');
	return 0;
}

