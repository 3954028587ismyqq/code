#include <cstdio>
#include <iostream>
using namespace std;
const int maxn = 1005;
int G[maxn][maxn];
int main () { 
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {  
            cin >> G[i][j];
        }
    }
    bool flag = true;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if ( G[i][j] == 0 && i != j ) {  
                flag = false;
            }  
        }
    }
    if ( flag ) {  
        cout << "Yes" << endl;
    } else {
        cout << "NO" << endl;
    }
    return 0;
}
