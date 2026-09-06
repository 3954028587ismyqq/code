#include <iostream>
#include <cstring>
using namespace std;


int n, m, k;
int dist[510];

struct Edge {
	int a, b, w;
} edges[10010];
int back[510];
int main() {
	memset(dist, 0x3f, sizeof dist);
	dist[1] = 0;
	cin >> n >> m >> k;
	for (int i = 1; i <= m; i++) {
		cin >> edges[i].a >> edges[i].b >> edges[i].w;
	}
	for (int i = 1; i <= k; i ++ ) {
		memcpy(back, dist, sizeof(dist));
		for (int j = 1; j <= m; j ++ ) {
			int a = edges[j].a, b = edges[j].b, w = edges[j].w;
			if (dist[b] > back[a] + w)
				dist[b] = back[a] + w;
		}
	}
	if (dist[n] > 0x3f3f3f3f / 2) cout << "impossible";
	else cout << dist[n];
	return 0;
}


