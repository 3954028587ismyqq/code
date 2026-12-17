#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, cnt = 0;
    string s;
    cin >> n >> s;
    unordered_set<string> a;
    for (int i = 0; i < n; i++) {
        char firstChar = s[i];
        int j = 0;
        while (i + j < n && s[i + j] == firstChar) {
            j++;
            string substring = string(1, firstChar) + to_string(j);
            if (a.insert(substring).second) {
                cnt++;
            }
        }
    }
    cout << cnt << endl;
    return 0;
}
