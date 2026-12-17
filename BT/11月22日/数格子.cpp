#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    cin >> N;
    vector<string> grid(N);
    for (int i = 0; i < N; ++i) {
        cin >> grid[i];
    }
	//           每行0数          每列0数
    vector<int> rowCount(N, 0), colCount(N, 0);
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            if (grid[i][j] == 'o') {
                rowCount[i]++;
                colCount[j]++;
            }
        }
    }
//	cout << "行: ";
//	for (int count : rowCount) {
//		cout << count << " ";
//	}
//	cout << endl;
//	cout << "列: ";
//	for (int count : colCount) {
//		cout << count << " ";
//	}
//	cout << endl;
    long long totalCombinations = 0;
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            if (grid[i][j] == 'o') {
                long long combinationsInRow = rowCount[i] - 1;
                long long combinationsInCol = colCount[j] - 1;
                totalCombinations += combinationsInRow * combinationsInCol > 0? combinationsInRow * combinationsInCol : 0;
            }
        }
    }
    cout << totalCombinations << endl; // 输出总组合数量
    return 0;
}
