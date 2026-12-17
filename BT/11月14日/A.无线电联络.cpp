#include <bits/stdc++.h>
using namespace std;
using pos = pair<int, int>;


int n, m;
pos a, b;
long long ans;
size_t atop, btop;
string apath, bpath;
pos GetMovePos(pos a, char op) {
	switch (op) {
		case 'E':
			a.first++;
		case 'W':
			a.first--;
		case 'N':
			a.second--;
		case 'S':
			a.second++;
	}
	return a;
}
int GetDistance(pos a, pos b) {
	return abs(a.first - b.first) + abs(a.second - b.second);
}
int main() {
	cin >> n >> m;
	cin >> a.first >> a.second;
	cin >> b.first >> b.second;
	cin >> apath >> bpath;
	atop = btop = 0;
	while (atop < apath.size() && btop < bpath.size()) {
		int amove = GetDistance(GetMovePos(a, apath[atop]), b);
		int bmove = GetDistance(a, GetMovePos(b, bpath[btop]));
		if (amove <= bmove) {
			ans += amove;
			a = GetMovePos(a, apath[atop++]);
		} else {
			ans += bmove;
			b = GetMovePos(b, bpath[btop++]);
		}
		cout << min(amove, bmove) << endl;
	}
	while (atop < apath.size()) {
		a = GetMovePos(a, apath[atop++]);
		ans += GetDistance(a, b);
	}
	while (btop < bpath.size()) {
		b = GetMovePos(b, bpath[btop++]);
		ans += GetDistance(a, b);
	}
	cout << ans << endl;
	return 0;
}
