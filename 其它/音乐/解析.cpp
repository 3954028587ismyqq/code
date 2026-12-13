#include <unordered_map>
#include <windows.h>
#include <iostream>
#include <vector>
#include <chrono>
#include <thread>
using namespace std;
using namespace chrono;

#pragma comment(lib, "winmm.lib")


unordered_map<string, int> Drums {
	{"KICK", 36},      // µ×¹Ä
	{"SNARE", 38},     // ¾ü¹Ä
	{"HI_TOM", 48},    // ¸ßÒôàÌ¹Ä
	{"MID_TOM", 45},   // ÖÐÒôàÌ¹Ä
	{"LOW_TOM", 41},   // µÍÒôàÌ¹Ä
	{"CLOSED_HH", 42}, // ±Õïï (Hi-Hat Closed)
	{"OPEN_HH", 46},   // ¿ªïï (Hi-Hat Open)
	{"CRASH", 49},      // µõïï (Crash Cymbal)
};
struct node {
	vector<int> command;
	vector<pair<int, node>> queue;
	node() = default;
	node(const node&) = default;
	node(const vector<int>& s): command(s) {}
};
int bpm;
node root;
string com;
HMIDIOUT hMidiOut;
node input() {
	int num;
	node res;
	while (cin >> com) {
		while (com == "/*") {
			cin >> com;
			while (com != "*/") cin >> com;
			cin >> com;
		}
		if (com == "}") break;
		if (com == "{") {
			cin >> num;
			res.queue.emplace_back(num, input());
		} else {
			vector<int> s;
			do {
				if (isdigit(com[0])) {
					num = stoi(com);
					break;
				}
				s.push_back(Drums[com]);
			} while (cin >> com);
			res.queue.emplace_back(num, s);
		}
	}
	return res;
}
void play(const node& x, const int& a) {
	if (x.queue.empty()) {
		for (const int& note : x.command) {
			midiOutShortMsg(hMidiOut, 0x99 | (note << 8) | (100 << 16));
		}
		this_thread::sleep_for(duration<double>(240.0 / bpm / a));
	} else {
		for (int i = 1; i <= a; i++) {
			for (const auto&[c, que] : x.queue) {
				play(que, c);
			}
		}
	}
}
int main() {
	freopen("test.mud", "r", stdin);
	MMRESULT result = midiOutOpen(&hMidiOut, MIDI_MAPPER, 0, 0, CALLBACK_NULL);
	cin >> com;
	while (com == "/*") {
		cin >> com;
		while (com != "*/") cin >> com;
		cin >> com;
	}
	cin >> bpm;
	root = input();
	play(root, 1);
	this_thread::sleep_for(chrono::seconds(3));
	return 0;
}
/*
bpm 120
{ 10
CLOSED_HH KICK 8
CLOSED_HH 8
CLOSED_HH SNARE 8
CLOSED_HH 8
}
SNARE 16
SNARE 16
SNARE 16
SNARE 16
SNARE 16
HI_TOM 16
MID_TOM 16
LOW_TOM 16
 */
