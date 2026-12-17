#include <bits/stdc++.h>
using namespace std;

int main() {
    int k, g, m;
    cin >> k >> g >> m;
    int s = 0, t = 0;
    for (int i = 0; i < k; i++) {
        if (s == g) {
            s = 0;
        } else if (t == 0) {
            t = m;
        } else {
            int x = min((g - s), t);
            s += x;
            t -= x;
        }
    }
    cout << s << " " << t << endl;
    return 0;
}
