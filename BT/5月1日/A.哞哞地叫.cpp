#include <unordered_map>
#include <iostream>
#include <array>
using namespace std;


char op;
int64_t n, x, y, ans = 0;
unordered_map<char, array<int64_t, 7>> a;
int main() {
	cin >> n;
	for (int64_t i = 1; i <= n; i++) {
		cin >> op >> x;
		a[op][(x % 7 + 7) % 7]++;
	}
	// B, E, S, I, G, O, M
	for (int64_t B = 0; B <= 6; B++) {
		for (int64_t E = 0; E <= 6; E++) {
			for (int64_t S = 0; S <= 6; S++) {
				for (int64_t I = 0; I <= 6; I++) {
					for (int64_t G = 0; G <= 6; G++) {
						for (int64_t O = 0; O <= 6; O++) {
							for (int64_t M = 0; M <= 6; M++) {
								if ((B + E + S + S + I + E) * (G + O + E + S) * (M + O + O) % 7 == 0) {
									ans += a['B'][B] * a['E'][E] * a['S'][S] * a['I'][I] * a['G'][G] * a['O'][O] * a['M'][M];
								}
							}
						}
					}
				}
			}
		}
	}
	cout << ans << endl;
	return 0;
}
