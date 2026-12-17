#include <iostream>
#include <vector>
using namespace std;

bool dfs(int node, int col, vector<int>& color, const vector<vector<int>>& edges) {
    color[node] = col;
    for (int i = 0; i < edges[node].size(); ++i) {
        int neighbor = edges[node][i];
        if (color[neighbor] == -1) {
            if (!dfs(neighbor, 1 - col, color, edges)) {
                return false;
            }
        } else if (color[neighbor] == col) {
            return false;
        }
    }
    return true;
}

string is_good_sequence(int N, int M, const vector<int>& A, const vector<int>& B) {
    vector<int> color(N + 1, -1);
    vector<vector<int>> edges(N + 1);
    for (int i = 0; i < M; ++i) {
        edges[A[i]].push_back(B[i]);
        edges[B[i]].push_back(A[i]);
    }
    for (int i = 1; i <= N; ++i) {
        if (color[i] == -1) {
            if (!dfs(i, 0, color, edges)) {
                return "No";
            }
        }
    }
    return "Yes";
}

int main() {
    int N, M;
    cin >> N >> M;
    vector<int> A(M);
    vector<int> B(M);
    for (int i = 0; i < M; ++i) {
        cin >> A[i];
    }
    for (int i = 0; i < M; ++i) {
        cin >> B[i];
    }
    cout << is_good_sequence(N, M, A, B) << endl;
    return 0;
}
