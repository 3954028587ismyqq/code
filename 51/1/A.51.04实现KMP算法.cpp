#include <iostream>
#include <cstring>
using namespace std;


char T[100010];
char P[100010];
int fail[100010];
void getFail(char* P) {
	int m = strlen(P);
	fail[0] = -1;
	for (int i = 1; i < m; i++) {
		int j = fail[i - 1];
		while (j >= 0 && P[j + 1] != P[i]) {
			j = fail[j];
		}
		if (P[j + 1] == P[i]) {
			j++;
		}
		fail[i] = j;
	}
}
int KMP(char* T, char* P) {
	int n = strlen(T);
	int m = strlen(P);
	int j = -1;
	for (int i = 0; i < n; i++) {
		while (j >= 0 && P[j + 1] != T[i]) {
			j = fail[j];
		}
		if (P[j + 1] == T[i]) {
			j++;
			if (j + 1 == m) {
				return i - m + 1;
			}
		}
	}
	return -1;
}
int main() {
	cin >> T >> P;
	getFail(P);
	cout << KMP(T, P) << endl;
	return 0;
}
