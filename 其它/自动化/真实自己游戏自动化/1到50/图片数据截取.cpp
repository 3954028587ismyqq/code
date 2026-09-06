// DEL 75% (526, 426)   (582, 482)
// 75% mid (526, 293)   (582, 349)
#include <queue>
#include <array>
#include <atomic>
#include <fstream>
#include <iostream>
#include <windows.h>
#include <unordered_map>
using namespace std;


COLORREF pixel;
int x1, x2, y1, y2;
HDC hdc = GetDC(NULL);
unordered_map<int, string> a;
int main() {
	getchar();
	Sleep(3000);
	for (int y = 0; y <= 4; y++) {
		for (int x = 0; x <= 4; x++) {
			x1 = 526 + x * 60;
			y1 = 293 + y * 60;
			x2 = x1 + 56;
			y2 = y1 + 56;
			getchar();
			system("cls");
			for (int j = y1 + 22; j <= y2 - 17; j++) {
				a[j] = "";
				for (int i = x1 + 16; i <= x2 - 14; i++) {
					pixel = GetPixel(hdc, i, j);
					if (pixel == RGB(102, 153, 51)) {
						a[j] += '\'';
					} else if (pixel == RGB(255, 255, 255)) {
						a[j] += '#';
					} else {
						a[j] += '-';
					}
//					if (pixel == RGB(51, 102, 153)) {
//						a[j] += '\'';
//					} else if (pixel == RGB(255, 255, 255)) {
//						a[j] += '#';
//					} else {
//						a[j] += '-';
//					}
				}
				printf("%s\n", a[j].c_str());
			}
			int id;
			cout << "id:";
			cin >> id;
			FILE* fp = fopen("temp.txt", "a");
			fprintf(fp, "%d ", id);
			for (int j = y1 + 22; j <= y2 - 17; j += 2) {
				fprintf(fp, "%s", a[j].c_str());
			};
			putc('\n', fp);
			fclose(fp);
		}
	}
	return 0;
}
/*

2 25 7 16 4
1 6 10 15 9
19 5 12 17 22
18 14 23 21 11
8 24 13 3 20

*/
