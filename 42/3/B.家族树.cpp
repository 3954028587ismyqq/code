
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

int main() {
	int N;
	cin >> N;
	vector<vector<int>> children(N + 1);
	vector<int> inDegree(N + 1, 0);

	for (int i = 1; i <= N; ++i) {
		int child;
		while (cin >> child && child != 0) {
			children[i].push_back(child);
			inDegree[child]++;
		}
	}

	priority_queue<int> pq;
	for (int i = 1; i <= N; ++i) {
		if (inDegree[i] == 0) {
			pq.push(i);
		}
	}

	vector<int> result;
	while (!pq.empty()) {
		int current = pq.top();
		pq.pop();
		result.push_back(current);
		for (int child : children[current]) {
			if (--inDegree[child] == 0) {
				pq.push(child);
			}
		}
	}

	for (int i = 0; i < result.size(); ++i) {
		cout << result[i];
		if (i < result.size() - 1) {
			cout << " ";
		}
	}
	cout << endl;

	return 0;
}

