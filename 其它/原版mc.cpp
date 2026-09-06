#include <windows.h>
#include <iostream>
#include <cstdlib>
#include <iomanip>
#include <cstdio>
#include <random>
#include <ctime>
using namespace std;
const int ti0 = BACKGROUND_INTENSITY | BACKGROUND_RED | BACKGROUND_GREEN | BACKGROUND_BLUE;

mt19937 rng(static_cast<unsigned int>(time(0)));
uniform_int_distribution<> uni(1, 100);
void print(int, int);
void update(int a, int b) {
	system("");
	print(a, b);
}
struct IDname {
	int number;
	string name;
};
IDname role[100];
struct ID {
	int num;
	bool life;
	string name;
	int know;
	int how;
};
ID player[21];
int n, game_player, temp1, temp2;
char a;
bool antidote = 1, poison = 1;
int lieren, mubiao = 0;
void init1() {
	role[1].name = "";
	role[2].name = "";
	role[3].name = "";
	role[4].name = "";
	role[5].name = "";
	role[6].name = "";
}
void init2(int nn) {
	switch (nn) {
	case 6:
		role[1].number = 3;
		role[2].number = 2;
		role[3].number = 1;
		role[4].number = 0;
		role[5].number = 0;
		role[6].number = 0;
		break;
	case 7:
		role[1].number = 3;
		role[2].number = 2;
		role[3].number = 1;
		role[4].number = 1;
		role[5].number = 0;
		role[6].number = 0;
		break;
	case 8:
		role[1].number = 3;
		role[2].number = 3;
		role[3].number = 1;
		role[4].number = 1;
		role[5].number = 0;
		role[6].number = 0;
		break;
	case 9:
		role[1].number = 3;
		role[2].number = 3;
		role[3].number = 1;
		role[4].number = 1;
		role[5].number = 1;
		role[6].number = 0;
		break;
	case 10:
		role[1].number = 4;
		role[2].number = 3;
		role[3].number = 1;
		role[4].number = 1;
		role[5].number = 1;
		role[6].number = 0;
		break;
	case 11:
		role[1].number = 4;
		role[2].number = 4;
		role[3].number = 1;
		role[4].number = 1;
		role[5].number = 1;
		role[6].number = 0;
		break;
	case 12:
		role[1].number = 4;
		role[2].number = 4;
		role[3].number = 1;
		role[4].number = 1;
		role[5].number = 1;
		role[6].number = 1;
		break;
		default:
			cout << "" << endl;
			exit(0);
			break;
	}
}
int van[10] = { 7, 4, 6, 43, 35, 1, 2, 8, 20, 19 };
void init3(int nn) {
	int x = 10000;
	int t = uni(rng);
	srand(time(NULL));
	int y = van[(uni(rng) % 100 * van[uni(rng) % 10] + t) % 10];
	if (nn <= 6)
		x = abs(x * 6 / y) % 3 + 1;
	else if (nn <= 8)
		x = abs(x * 7 / y) % 4 + 1;
	else if (nn <= 11)
		x = abs(x * 8 / y) % 5 + 1;
	else if (nn <= 14)
		x = abs(x * 9 / y) % 6 + 1;
	do {
		if (nn <= 6)
			x = x % 3 + 1;
		else if (nn <= 8)
			x = x % 4 + 1;
		else if (nn <= 11)
			x = x % 5 + 1;
		else if (nn <= 14)
			x = x % 6 + 1;
		if (role[x].number > 0) {
			player[nn].name = role[x].name;
			if (player[nn].name == "")
				lieren = nn;
			if (player[nn].name == "")
				mubiao = nn;
			player[nn].life = 1;
			player[nn].num = nn;
			player[nn].know = 0;
			role[x].number--;
			player[nn].how = 0;
			break;
		}
	} while (role[x].number == 0);
}
void printhhh();
void print(int day, int ti) {
	HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
	if (ti == 0)
		SetConsoleTextAttribute(handle, ti0 | FOREGROUND_INTENSITY);
	else
		SetConsoleTextAttribute(handle, FOREGROUND_INTENSITY | FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
	cout << "";
	if (ti == 0)
		cout << "" << endl;
	else
		cout << "" << endl;
	cout << "" << endl;
	for (int i = 1; i <= n; i++) {
		cout << player[i].num << "";
	}
	cout << endl;
	for (int i = 1; i <= n; i++) {
		if (player[i].life == 1) {
			if (ti == 0)
				SetConsoleTextAttribute(handle, ti0 | FOREGROUND_INTENSITY | FOREGROUND_GREEN);
			else
				SetConsoleTextAttribute(handle, FOREGROUND_INTENSITY | FOREGROUND_GREEN);
			cout << "";
		} else {
			if (ti == 0)
				SetConsoleTextAttribute(handle, ti0 | FOREGROUND_INTENSITY | FOREGROUND_RED);
			else
				SetConsoleTextAttribute(handle, FOREGROUND_INTENSITY | FOREGROUND_RED);
			cout << "";
		}
	}
	cout << endl;
	for (int i = 1; i <= n; i++) {
		if (i == game_player) {
			if (ti == 0)
				SetConsoleTextAttribute(handle, ti0 | FOREGROUND_INTENSITY | FOREGROUND_BLUE);
			else
				SetConsoleTextAttribute(handle, FOREGROUND_INTENSITY | FOREGROUND_BLUE);
			cout << player[i].name << "";
		} else if (player[i].name == "") {
			if (ti == 0)
				SetConsoleTextAttribute(handle, ti0 | FOREGROUND_INTENSITY | FOREGROUND_RED);
			else
				SetConsoleTextAttribute(handle, FOREGROUND_INTENSITY | FOREGROUND_RED);
			cout << "";
		} else if (player[i].name == "") {
			if (ti == 0)
				SetConsoleTextAttribute(handle, ti0 | FOREGROUND_INTENSITY | FOREGROUND_GREEN | FOREGROUND_RED);
			else
				SetConsoleTextAttribute(handle, FOREGROUND_INTENSITY | FOREGROUND_GREEN | FOREGROUND_RED);
			cout << "";
		} else if (player[i].name == "") {
			if (ti == 0) {
				SetConsoleTextAttribute(handle, ti0 | FOREGROUND_INTENSITY | FOREGROUND_RED | FOREGROUND_GREEN);
				cout << "";
				SetConsoleTextAttribute(handle, ti0 | FOREGROUND_GREEN);
				cout << "";
			} else {
				SetConsoleTextAttribute(handle, FOREGROUND_RED | FOREGROUND_GREEN);
				cout << "";
				SetConsoleTextAttribute(handle, FOREGROUND_GREEN);
				cout << "";
			}
		} else if (player[i].name == "") {
			if (ti == 0)
				SetConsoleTextAttribute(handle, ti0 | FOREGROUND_INTENSITY | FOREGROUND_GREEN | FOREGROUND_BLUE);
			else
				SetConsoleTextAttribute(handle, FOREGROUND_INTENSITY | FOREGROUND_GREEN | FOREGROUND_BLUE);
			cout << "";
		} else if (player[i].name == "") {
			if (ti == 0)
				SetConsoleTextAttribute(handle, ti0 |  FOREGROUND_RED | FOREGROUND_GREEN);
			else
				SetConsoleTextAttribute(handle,  FOREGROUND_RED | FOREGROUND_GREEN);
			cout << "";
		} else {
			if (ti == 0)
				SetConsoleTextAttribute(handle, ti0 | FOREGROUND_INTENSITY);
			else
				SetConsoleTextAttribute(handle, FOREGROUND_INTENSITY | FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
			cout << "";
		}
	}
	if (ti == 0)
		SetConsoleTextAttribute(handle, ti0 | FOREGROUND_INTENSITY);
	else
		SetConsoleTextAttribute(handle, FOREGROUND_INTENSITY | FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
	cout << endl;
	cout << endl << endl;
}
int shou = 0;
void shoushui(int hhh, int hhhh) {
	int x;
	if (game_player == mubiao && player[game_player].life == 1) {
		cout << "" << endl;
		cout << "";
		cin >> x;
		while (x == shou || x < 1 || x > n || player[x].life == 0) {
			cout << "";
			cin >> x;
		}
		shou = x;
		cout << "" << endl;
		update(hhh, hhhh);
	} else if (player[mubiao].life == 1) {

		x = uni(rng) % n + 1;
		while (x == shou || player[x].life == 0) {
			x = uni(rng) % n + 1;
		}
		shou = x;
	} else {

		shou = -1;
	}
}

struct tou {
	int xxx;
	int num;
	int toupiaoquan;
};
tou TOU[13];
bool cmp(tou x, tou y) {
	if (x.xxx == y.xxx)
		return x.num < y.num;
	return x.xxx > y.xxx;
}
bool cmp1(tou x, tou y) {
	return x.num < y.num;
}
void toupiao(int ddd, int nnn) {

	int x;
	system("");
	print(ddd, nnn);
	cout << "";
	for (int i = 1; i <= 3; i++) {
		cout << "";
	}
	cout << endl;
	for (int i = 1; i <= n; i++) {
		TOU[i].num = i;
		TOU[i].toupiaoquan = 1;
		TOU[i].xxx = 0;
	}
	for (int i = 1; i <= n; i++) {
		if (player[i].life == 1) {
			if (i == game_player) {
				cout << "" << endl;
				cin >> x;
				while (player[x].life == 0 && x != 0) {
					cin >> x;
				}
				if (x == 0)
					cout << game_player << "" << endl;
				else
					cout << game_player << "" << endl;
			} else {

				if (player[i].name == "") {
					x = uni(rng) % (n + 1);
					while (x != 0 && (player[x].life == 0 || player[x].name == "" || x == i)) {
						x = uni(rng) % (n + 1);
					}
					if (x == 0)
						cout << i << "" << endl;
					else
						cout << i << "" << endl;
				} else if (player[i].name == "") {
					x = uni(rng) % (n + 1);
					while (x != 0 && (player[x].life == 0 || player[x].name != "" || x == i)) {
						x = uni(rng) % (n + 1);
					}
					if (x == 0)
						cout << i << "" << endl;
					else
						cout << i << "" << endl;
				} else {
					x = uni(rng) % (n + 1);
					while (x != 0 && (player[x].life == 0 || x == i)) {
						x = uni(rng) % (n + 1);
					}
					if (x == 0)
						cout << i << "" << endl;
					else
						cout << i << "" << endl;
				}
			}
			if (x != 0)
				TOU[x].xxx++;
		}
	}
	sort(TOU + 1, TOU + n + 1, cmp);
	if (TOU[2].xxx != TOU[1].xxx) {
		cout << "" << endl;
		player[TOU[1].num].life = 0;
		player[TOU[1].num].how = 2;
		Sleep(100);
		return;
	} else {
		TOU[1].toupiaoquan = 0;
		TOU[2].toupiaoquan = 0;
		update(ddd, nnn);
		cout << TOU[1].num << "";
		int i;
		for (i = 3; i <= n; i++) {
			if (TOU[i].xxx == TOU[1].xxx) {
				TOU[i].toupiaoquan = 0;
				cout << "";
			} else
				break;
		}
		if (i == n + 1) {
			for (int i = 1; i <= n; i++)
				TOU[i].toupiaoquan = 1;
		}
		cout << "" << endl;
		Sleep(100);
	}

	sort(TOU + 1, TOU + n + 1, cmp1);
	cout << "";
	for (int i = 1; i <= 3; i++) {
		cout << "";
	}
	cout << endl;
	for (int i = 1; i <= n; i++) {
		if (player[i].life == 1 && TOU[i].toupiaoquan == 1) {
			if (i == game_player) {
				cout << "" << endl;
				cin >> x;
				while ((player[x].life == 0 || TOU[x].toupiaoquan == 1) && x != 0) {
					cin >> x;
				}
				if (x == 0)
					cout << game_player << "" << endl;
				else
					cout << game_player << "" << endl;
			} else {
				if (player[i].name == "") {
					x = uni(rng) % (n + 1);
					while (x != 0 && (player[x].life == 0 || player[x].name == "" || x == i || TOU[x].toupiaoquan == 1)) {
						x = uni(rng) % (n + 1);
					}
					if (x == 0)
						cout << i << "" << endl;
					else
						cout << i << "" << endl;
				} else if (player[i].name == "") {
					x = uni(rng) % (n + 1);
					while (x != 0 && (player[x].life == 0 || player[x].name != "" || x == i || TOU[x].toupiaoquan == 1)) {
						x = uni(rng) % (n + 1);
					}
					if (x == 0)
						cout << i << "" << endl;
					else
						cout << i << "" << endl;
				} else {
					x = uni(rng) % (n + 1);
					while (x != 0 && (player[x].life == 0 || x == i || TOU[x].toupiaoquan == 1)) {
						x = uni(rng) % (n + 1);
					}
					if (x == 0)
						cout << i << "" << endl;
					else
						cout << i << "" << endl;
				}
			}
			if (x != 0 && TOU[i].toupiaoquan == 1)
				TOU[x].xxx++;
		}
	}
	sort(TOU + 1, TOU + n + 1, cmp);
	if (TOU[2].xxx != TOU[1].xxx) {
		cout << "" << endl;
		player[TOU[1].num].life = 0;
		player[TOU[1].num].how = 2;
		Sleep(1000);
		return;
	} else {
		TOU[1].toupiaoquan = 0;
		TOU[2].toupiaoquan = 0;
		system("");
		print(ddd, nnn);
		cout << TOU[1].num << "";
		int i;
		for (i = 3; i <= n; i++) {
			if (TOU[i].xxx == TOU[1].xxx) {
				TOU[i].toupiaoquan = 0;
				cout << "";
			} else
				break;
		}
		if (i == n + 1) {
			for (int i = 1; i <= n; i++)
				TOU[i].toupiaoquan = 1;
		}
		cout << "" << endl;
		Sleep(1000);
	}

	sort(TOU + 1, TOU + n + 1, cmp1);
	cout << "";
	for (int i = 1; i <= 3; i++) {
		cout << "";
	}
	cout << endl;
	for (int i = 1; i <= n; i++) {
		if (player[i].life == 1 && TOU[i].toupiaoquan == 1) {
			if (i == game_player) {
				cout << "" << endl;
				cin >> x;
				while ((player[x].life == 0 || TOU[x].toupiaoquan == 1) && x != 0) {
					cin >> x;
				}
				if (x == 0)
					cout << game_player << "" << endl;
				else
					cout << game_player << "" << endl;
			} else {

				if (player[i].name == "") {
					x = uni(rng) % (n + 1);
					while (x != 0 && (player[x].life == 0 || player[x].name == "" || x == i || TOU[x].toupiaoquan == 1)) {
						x = uni(rng) % (n + 1);
					}
					if (x == 0)
						cout << i << "" << endl;
					else
						cout << i << "" << endl;
				} else if (player[i].name == "") {
					x = uni(rng) % (n + 1);
					while (x != 0 && (player[x].life == 0 || player[x].name != "" || x == i || TOU[x].toupiaoquan == 1)) {
						x = uni(rng) % (n + 1);
					}
					if (x == 0)
						cout << i << "" << endl;
					else
						cout << i << "" << endl;
				} else {
					x = uni(rng) % (n + 1);
					while (x != 0 && (player[x].life == 0 || x == i || TOU[x].toupiaoquan == 1)) {
						x = uni(rng) % (n + 1);
					}
					if (x == 0)
						cout << i << "" << endl;
					else
						cout << i << "" << endl;
				}
			}
			if (x != 0 && TOU[i].toupiaoquan == 1)
				TOU[x].xxx++;
		}
	}
	sort(TOU + 1, TOU + n + 1, cmp);
	if (TOU[2].xxx != TOU[1].xxx) {
		cout << "" << endl;
		player[TOU[1].num].life = 0;
		player[TOU[1].num].how = 2;
	} else {
		cout << "" << endl;
	}
	Sleep(1000);
}

bool game_over() {
	int pingmin = 0;
	int langren = 0;
	int shenzhi = 0;
	for (int i = 1; i <= n; i++) {
		if (player[i].life == 0)
			continue;
		if (player[i].name == "")
			langren++;
		else if (player[i].name == "")
			pingmin++;
		else if (player[i].name == "")
			shenzhi++;
	}
	if (shenzhi == 0 || langren == 0 || pingmin == 0)
		return 1;
	return 0;
}

void night() {
	update(1, 1);
	system("");
	cout << "" << endl;
	Sleep(1000);
	update(1, 1);
	if (n >= 12)
		shoushui(1, 1);
	if (player[game_player].name == "") {
		cout << "" << endl;
		cout << "";
		for (int i = 1; i <= n; i++) {
			if (i == game_player)
				continue;
			if (player[i].name == "") {
				cout << player[i].num << "";
				player[i].know = 2;
			}
		}
		cout << endl << "";
		cin >> temp1;
		cout << "" << endl;
		cout << "" << endl;
		Sleep(1000);
		update(1, 1);
	} else {
		do {
			int x = uni(rng) % n + 1;
			if (player[x].name != "" && player[x].life == 1) {
				temp1 = x;
				break;
			}
		} while (1);
	}
	if (player[game_player].name == "" && player[game_player].life == 1) {
		cout << "" << endl;
		if (antidote == 1) {
			cout << "" << endl;
			cout << "";
			cin >> a;
			if (a == 'A') {
				cout << "" << endl;
				antidote = 0;
				if (shou != temp1)
					temp1 = 0;
			} else {
				if (shou == temp1)
					temp1 = 0;
				cout << "";
				cin >> a;
				if (a == 'A') {
					cout << "";
					cin >> temp2;
					while (player[temp2].life != 1) {
						cout << "" << endl;
						cin >> temp2;
					}
					poison = 0;
				}
			}
		} else {
			if (shou == temp1)
				temp1 = 0;
			cout << "";
			cin >> a;
			if (a == 'A') {
				cout << "";
				cin >> temp2;
				while (player[temp2].life != 1) {
					cout << "" << endl;
					cin >> temp2;
				}
				poison = 0;
			}
		}
		cout << "" << endl;
		Sleep(1000);
		update(1, 1);
	} else {
		bool b = 0;

		int FFF = 0, kkkk;
		for (int i = 1; i <= n; i++) {
			if (player[i].life == 1 && player[i].name == "")
				FFF++;
			if (player[i].name == "")
				kkkk = i;
		}
		if (antidote == 1 && player[kkkk].life == 1) {
			if (FFF == 1) {
				if (shou == temp1)
					antidote = 1;
				else
					antidote = 0;
				temp1 = 0;
				b = 1;
			} else
				for (int i = 1; i <= n; i++) {
				if (player[i].name == "" && temp1 == i) {
					temp1 = 0;
					if (shou == temp1)
						antidote = 1;
					else
						antidote = 0;
					b = 1;
					break;
				} else if (player[i].name == "" && temp1 == i) {
					temp1 = 0;
					if (shou == temp1)
						antidote = 1;
					else
						antidote = 0;
					b = 1;
					break;
				}
			}
		}
		if (b == 0 && poison == 1 && player[kkkk].life == 1) {
			int x = uni(rng) % 2;
			if (x == 1) {
				poison = 0;
				int y = uni(rng) % n + 1;
				while ((player[y].name == "" || y == temp1) || player[y].life == 0)
					y = uni(rng) % n + 1;
				temp2 = y;
			}
		}
	}
	if (n > 6) {
		if (player[game_player].name == "") {
			cout << "" << endl;
			cout << "";
			int x;
			cin >> x;
			player[x].know = 1;

			cout << "";
			if (player[x].name == "")
				cout << "" << endl;
			else
				cout << "" << endl;
			cout << "" << endl;
			Sleep(1000);
			update(1, 1);
		}
	}
	if (temp1 != 0)
		player[temp1].life = 0;
	if (temp2 != 0)
		player[temp2].life = 0;
	player[temp1].how = 1;
	player[temp2].how = 3;
	system("");
	update(2, 0);
}
void night2(int hhh, int hhhh) {
	system("");
	cout << "" << endl;
	if (n >= 12)
		shoushui(hhh, hhhh);
	if (player[game_player].name == "" && player[game_player].life == 1) {
		cout << "" << endl;
		cout << endl << "";
		cin >> temp1;
		cout << "" << endl;
		cout << "" << endl;
		Sleep(1000);
		update(hhh, hhhh);
	} else {
		do {
			int x = uni(rng) % n + 1;
			if (player[x].name != "" && player[x].life == 1) {
				temp1 = x;
				break;
			}
		} while (1);
	}
	if (player[game_player].name == "" && player[game_player].life == 1) {
		cout << "" << endl;
		if (antidote == 1) {
			cout << "" << endl;
			cout << "";
			cin >> a;
			if (a == 'A') {
				cout << "" << endl;
				cout << "" << endl;
				antidote = 0;
				if (shou != temp1)
					temp1 = 0;
			} else {
				if (shou == temp1)
					temp1 = 0;
				cout << "";
				cin >> a;
				if (a == 'A') {
					cout << "";
					cin >> temp2;
					while (player[temp2].life != 1) {
						cout << "" << endl;
						cin >> temp2;
					}
					poison = 0;
				}
			}
		} else if (poison == 1) {
			if (shou == temp1)
				temp1 = 0;
			cout << "";
			cin >> a;
			if (a == 'A') {
				cout << "";
				cin >> temp2;
				while (player[temp2].life != 1) {
					cout << "" << endl;
					cin >> temp2;
				}
				poison = 0;
			}
		}
		cout << "" << endl;
		Sleep(1000);
		update(hhh, hhhh);
	} else {
		bool b = 0;
		int FFF = 0, kkkk;
		for (int i = 1; i <= n; i++) {
			if (player[i].life == 1 && player[i].name == "")
				FFF++;
			if (player[i].name == "")
				kkkk = i;
		}
		if (antidote == 1 && player[kkkk].life == 1) {
			if (FFF == 1) {
				if (shou == temp1)
					antidote = 1;
				else
					antidote = 0;
				temp1 = 0;
				b = 1;
			} else
				for (int i = 1; i <= n; i++) {
				if (player[i].name == "" && temp1 == i) {
					temp1 = 0;
					if (shou == temp1)
						antidote = 1;
					else
						antidote = 0;
					b = 1;
					break;
				} else if (player[i].name == "" && temp1 == i) {
					temp1 = 0;
					if (shou == temp1)
						antidote = 1;
					else
						antidote = 0;
					b = 1;
					break;
				}
			}
		}
		if (b == 0 && poison == 1 && player[kkkk].life == 1) {
			int x = uni(rng) % 2;
			if (x == 1) {
				poison = 0;
				int y = uni(rng) % n + 1;
				while ((player[y].name == "" || y == temp1) || player[y].life == 0)
					y = uni(rng) % n + 1;
				temp2 = y;
			}
		}
	}
	if (n > 6) {
		if (player[game_player].name == "" && player[game_player].life == 1) {
			cout << "" << endl;
			cout << "";
			int x;
			cin >> x;
			player[x].know = 1;
			cout << "";
			if (player[x].name == "")
				cout << "" << endl;
			else
				cout << "" << endl;
			cout << "" << endl;
			Sleep(1000);
			update(hhh, hhhh);
		}
	}
	if (temp1 != 0)
		player[temp1].life = 0;
	if (temp2 != 0)
		player[temp2].life = 0;
	player[temp1].how = 1;
	player[temp2].how = 3;
	system("");
	update(hhh + 1, 0);
}
bool lr = 0;
void panduanlieren() {
	if (lr == 1)
		return;
	if (game_player == lieren) {
		cout << "" << endl;
		int x;
		cin >> x;
		while (player[x].life != 1) {
			cout << "" << endl;
			cin >> x;
		}
		cout << lieren << "" << endl;
		player[x].life = 0;
		player[x].how = 4;
	} else if (n >= 9) {
		int x = uni(rng) % n + 1;
		while (player[x].life != 1) {
			x = uni(rng) % n + 1;
		}
		cout << lieren << "" << endl;
		player[x].life = 0;
		player[x].how = 4;
	}
	Sleep(1000);
	lr = 1;
}

void print1() {
	cout << "";
	if (temp1 != 0 || temp2 != 0) {
		cout << temp1 << "";
		if (temp2 != 0) {
			cout << "";
			temp2 = 0;
		}
		cout << "" << endl;
	} else
		cout << "" << endl;
}
int main() {
//	start:
//		system("");
//		system("");
//		cout << "" << endl;
//		cout << "" << endl;
//		scanf("", &n);
//		cout << "";
//		init1();
//		init2(n);
//		int k = 1;
//		do {
//			init3(k);
//			cout << "";
//			k++;
//		} while (k <= n);
//		system("");
//		system("");
//		cout << "";
//		for (int i = 1; i <= 6; i++) {
//			cout << "";
//		}
//		cout << endl << endl << "" << endl;
//		game_player = uni(rng) % n + 1;
//		cout << "" << player[game_player].name << endl;
//		cout << "" << endl;
//		system("");
//		system("");
//		player[game_player].know = 2;
//		print(1, 0);
//		cout << "";
//		for (int i = 1; i <= 6; i++) {
//			cout << "";
//		}
//		cout << endl;
//		night();
//		print1();
//		if (game_over()) {
//			system("");
//			cout << "" << endl;
//			printhhh();
//			goto start;
//			return 0;
//		}
//		if (player[lieren].life == 0 && lr == 0) {
//			panduanlieren();
//		}
//		if (game_over()) {
//			system("");
//			cout << "" << endl;
//			printhhh();
//			goto start;
//			return 0;
//		}
//		toupiao(2, 0);
//		system("");
//		print(2, 0);
//		if (game_over()) {
//
//			system("");
//			cout << "" << endl;
//			printhhh();
//			goto start;
//			return 0;
//		} else if (player[lieren].life == 0 && lr == 0) {
//			panduanlieren();
//		}
//		cout << "";
//		for (int i = 1; i <= 6; i++) {
//			cout << "";
//		}
//		night2(2, 1);
//		print1();
//		if (game_over()) {
//			system("");
//			cout << "" << endl;
//			printhhh();
//			goto start;
//			return 0;
//		}
//		if (player[lieren].life == 0 && lr == 0) {
//			panduanlieren();
//		}
//		if (game_over()) {
//			system("");
//			cout << "" << endl;
//			printhhh();
//			goto start;
//			return 0;
//		}
//		toupiao(3, 0);
//		system("");
//		print(3, 0);
//		if (game_over()) {
//			system("");
//			cout << "" << endl;
//			printhhh();
//			goto start;
//			return 0;
//		} else if (player[lieren].life == 0 && lr == 0) {
//			panduanlieren();
//		}
//		cout << "";
//		for (int i = 1; i <= 6; i++) {
//			cout << "";
//
//		}
//		night2(3, 1);
//		print1();
//		if (game_over()) {
//			system("");
//			cout << "" << endl;
//			printhhh();
//			goto start;
//			return 0;
//		}
//		if (player[lieren].life == 0) {
//			panduanlieren();
//		}
//		if (game_over()) {
//			system("");
//			cout << "" << endl;
//			printhhh();
//			goto start;
//			return 0;
//		}
//		toupiao(4, 0);
//		system("");
//		print(4, 0);
//		if (game_over()) {
//			system("");
//			cout << "" << endl;
//			printhhh();
//			goto start;
//			return 0;
//		} else if (player[lieren].life == 0 && lr == 0) {
//			panduanlieren();
//		}
//		if (game_over()) {
//
//			system("");
//			cout << "" << endl;
//			printhhh();
//			goto start;
//			return 0;
//		}
//		cout << "";
//		for (int i = 1; i <= 6; i++) {
//			cout << "";
//
//		}
//		night2(4, 1);
//		print1();
//		if (game_over()) {
//
//			system("");
//			cout << "" << endl;
//			printhhh();
//			goto start;
//			return 0;
//		}
//		if (player[lieren].life == 0) {
//			panduanlieren();
//		}
//		if (game_over()) {
//
//			system("");
//			cout << "" << endl;
//			printhhh();
//			goto start;
//			return 0;
//		}
//		toupiao(5, 0);
//		system("");
//		print(5, 0);
//		if (game_over())
//
//		{
//
//			system("");
//			cout << "" << endl;
//			printhhh();
//			goto start;
//			return 0;
//		} else if (player[lieren].life == 0 && lr == 0) {
//			panduanlieren();
//		}
//		if (game_over()) {
//
//			system("");
//			cout << "" << endl;
//			printhhh();
//			goto start;
//			return 0;
//		}
//		cout << "";
//		for (int i = 1; i <= 6; i++) {
//			cout << "";
//
//		}
//		night2(5, 1);
//		print1();
//		if (game_over()) {
//
//			system("");
//			cout << "" << endl;
//			printhhh();
//			goto start;
//			return 0;
//		}
//		if (player[lieren].life == 0) {
//			panduanlieren();
//		}
//		if (game_over()) {
//
//			system("");
//			cout << "" << endl;
//			printhhh();
//			goto start;
//			return 0;
//		}
//		toupiao(6, 0);
//		system("");
//		print(6, 0);
//		if (game_over()) {
//
//			system("");
//			cout << "" << endl;
//			printhhh();
//			goto start;
//			return 0;
//		}
//
//		else if (player[lieren].life == 0 && lr == 0) {
//			panduanlieren();
//		}
//		if (game_over()) {
//
//			system("");
//			cout << "" << endl;
//			printhhh();
//			goto start;
//			return 0;
//		}
//		cout << "";
//		for (int i = 1; i <= 6; i++) {
//			cout << "";
//
//		}
//		night2(6, 1);
//		print1();
//		if (game_over()) {
//
//			system("");
//			cout << "" << endl;
//			printhhh();
//			goto start;
//			return 0;
//		}
//		if (player[lieren].life == 0) {
//			panduanlieren();
//		}
//		if (game_over()) {
//
//			system("");
//			cout << "" << endl;
//			printhhh();
//			goto start;
//			return 0;
//		}
//		toupiao(7, 0);
//		system("");
//		print(7, 0);
//		if (game_over()) {
//
//			system("");
//			cout << "" << endl;
//			printhhh();
//			goto start;
//			return 0;
//		} else if (player[lieren].life == 0 && lr == 0) {
//			panduanlieren();
//		}
//		if (game_over()) {
//
//			system("");
//			cout << "" << endl;
//			printhhh();
//			goto start;
//			return 0;
//		}
//		system("");
//		system("");
//		system("");
	system("start 启动游戏.bat");
	return 0;
}
inline void printhhh() {
	int cm = 0;
	int sz = 0;
	for (int i = 1; i <= n; i++) {
		if (player[i].life == 0)
			continue;
		else if (player[i].name == "")
			cm++;
		else if (player[i].name == "")
			sz++;
	}
	if (sz == 0 || cm == 0)
		cout << "" << endl;
	else
		cout << "" << endl;
	for (int i = 1; i <= n; i++) {
		cout << left << setw(3) << player[i].num << "";
		if (player[i].life == 0)
			cout << "";
		else
			cout << "";
		if (player[i].how == 0)
			cout << "" << endl;
		else if (player[i].how == 1)
			cout << "" << endl;
		else if (player[i].how == 2)
			cout << "" << endl;
		else if (player[i].how == 3)
			cout << "" << endl;
		else if (player[i].how == 4)
			cout << "" << endl;
	}
	system("");
	system("");
	system("");
}
