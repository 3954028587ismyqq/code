#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MAXN = 305;
const int MAXM = 305;

int N, M;
int a[MAXN][MAXM];
int min_vals[MAXM];     
int L[MAXM], R[MAXM];   
int stk[MAXM];          
int ans[MAXN * MAXM];   

int main() {
	
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);

	if (!(cin >> N >> M)) return 0;

	for (int i = 1; i <= N; i++) {
		for (int j = 1; j <= M; j++) {
			cin >> a[i][j];
		}
	}

	
	for (int r1 = 1; r1 <= N; r1++) {
		for (int j = 1; j <= M; j++) {
			min_vals[j] = 1e9;
		}
		for (int r2 = r1; r2 <= N; r2++) {
			
			for (int j = 1; j <= M; j++) {
				min_vals[j] = min(min_vals[j], a[r2][j]);
			}
			int top = 0;
			for (int j = 1; j <= M; j++) {
				while (top > 0 && min_vals[stk[top]] >= min_vals[j]) {
					top--;
				}
				L[j] = (top == 0) ? 0 : stk[top]; 
				stk[++top] = j;
			}
			top = 0;
			for (int j = M; j >= 1; j--) {
				while (top > 0 && min_vals[stk[top]] >= min_vals[j]) {
					top--;
				}
				R[j] = (top == 0) ? (M + 1) : stk[top]; 
				stk[++top] = j;
			}
			for (int j = 1; j <= M; j++) {
				int val = min_vals[j]; 
				
				int count = (j - L[j]) * (R[j] - j);
				ans[val] += count;
			}
		}
	}
	for (int i = 1; i <= N * M; i++) {
		cout << ans[i] << "\n";
	}

	return 0;
}
