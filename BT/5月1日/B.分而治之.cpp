#include <unordered_map>
#include <iostream>
#include <cmath>
using namespace std;
using ull = uint64_t;


ull n;
unordered_map<ull, ull> f;
inline ull dfs(ull x) {
	if (x < 2) return 0;
	if (f[x]) return f[x];
	return f[x] = dfs(x / 2) + dfs((x + 1) / 2) + x;
}
int main() {
	cin >> n;
	cout << dfs(n) << endl;
	return 0;
}
