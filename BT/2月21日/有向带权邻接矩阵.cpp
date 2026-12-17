#include <iostream>
#include <cstring>
using namespace std;


const int maxn = 105;
int G[maxn][maxn];
int main() {
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        G[u][v]=w;
    }
    for (int i = 1; i <= n; i++) {
		int sum{0};
		for(int j=1;j<=n;j++){
			sum += G[i][j];
		}
		cout<<sum<<" ";
    }
    cout<<endl;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cout << G[i][j] << " ";
        }
        cout << endl;
    }
    return 0;
}
