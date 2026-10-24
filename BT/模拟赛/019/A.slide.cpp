#include <algorithm>
#include <iostream>
using namespace std;


int n;
long long ans, x, y;
long long a[200010];
long long b[200010];
int main() {
    cin >> n >> x >> y;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= n; i++) cin >> b[i];
    sort(a + 1, a + n + 1);
    sort(b + 1, b + n + 1);
    for (int i = 1; i <= x && a[i] < y; i++) {
        a[i] = y;
    }
    sort(a + 1, a + n + 1);
    for (int i = 1; i <= n; i++) {
        ans = max(ans, b[i] - a[i]);
    }
    cout << ans << endl;
    return 0;
}
