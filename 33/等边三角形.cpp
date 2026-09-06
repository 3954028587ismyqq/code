#include <iostream>
using namespace std;


int n;
int v[40];
bool dfs(int dep = 1, int a = 0, int b = 0, int c = 0) {
	if (dep - 1 == n) return a == b && b == c;
	return  dfs(dep + 1, a + v[dep], b, c) || dfs(dep + 1, a, b + v[dep], c) || dfs(dep + 1, a, b, c + v[dep]);
}
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> v[i];
	}
	cout <<(dfs() ? "yes" : "no") << endl;
	return 0;
}
