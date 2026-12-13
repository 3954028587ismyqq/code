#include <iostream>
#include <windows.h>
#include <mmsystem.h>
#include <chrono>
#include <thread>
using namespace std;
using namespace chrono;

#pragma comment(lib, "winmm.lib")

#define C4 60
#define D4 62
#define E4 64
#define F4 65
#define G4 67
#define A4 69
#define B4 71
#define C5 72

enum Drums {
	STOP = 0,       // ÐÝÖ¹·û
	KICK = 36,      // µ×¹Ä
	SNARE = 38,     // ¾ü¹Ä
	HI_TOM = 48,    // ¸ßÒôàÌ¹Ä
	MID_TOM = 45,   // ÖÐÒôàÌ¹Ä
	LOW_TOM = 41,   // µÍÒôàÌ¹Ä
	CLOSED_HH = 42, // ±Õïï (Hi-Hat Closed)
	OPEN_HH = 46,   // ¿ªïï (Hi-Hat Open)
	CRASH = 49      // µõïï (Crash Cymbal)
};

double bpm = 120;
string music = 
R"(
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
)";

// ·¢ËÍµ¥¸öÒô·û
inline void PlayNote(HMIDIOUT hMidiOut, int note, int velocity) {
	midiOutShortMsg(hMidiOut, 0x99 | (note << 8) | (velocity << 16));
}

int main() {
	HMIDIOUT hMidiOut;
	MMRESULT result = midiOutOpen(&hMidiOut, MIDI_MAPPER, 0, 0, CALLBACK_NULL);
	for (int i = 0; i < 64; i++) {
		if (i % 4 == 0) {
			PlayNote(hMidiOut, CRASH, 100);
			this_thread::sleep_for(std::chrono::milliseconds(200));
		} else if (i % 2 == 0) {
			PlayNote(hMidiOut, OPEN_HH, 100);
			this_thread::sleep_for(std::chrono::milliseconds(200));
		} else {
			PlayNote(hMidiOut, CLOSED_HH, 80);
			PlayNote(hMidiOut, KICK, 100);
			this_thread::sleep_for(std::chrono::milliseconds(200));
		}
		PlayNote(hMidiOut, CLOSED_HH, 80);
		this_thread::sleep_for(std::chrono::milliseconds(200));
		PlayNote(hMidiOut, CLOSED_HH, 80);
		PlayNote(hMidiOut, SNARE, 100);
		this_thread::sleep_for(std::chrono::milliseconds(200));
		PlayNote(hMidiOut, CLOSED_HH, 80);
		PlayNote(hMidiOut, KICK, 100);
		this_thread::sleep_for(std::chrono::milliseconds(200));
		if (i % 4 == 1) {
			PlayNote(hMidiOut, CLOSED_HH, 80);
			PlayNote(hMidiOut, KICK, 100);
			this_thread::sleep_for(std::chrono::milliseconds(100));
			PlayNote(hMidiOut, SNARE, 100);
			this_thread::sleep_for(std::chrono::milliseconds(100));
			PlayNote(hMidiOut, CLOSED_HH, 80);
			PlayNote(hMidiOut, KICK, 100);
			this_thread::sleep_for(std::chrono::milliseconds(200));
		} else {
			PlayNote(hMidiOut, CLOSED_HH, 80);
			this_thread::sleep_for(std::chrono::milliseconds(200));
			PlayNote(hMidiOut, CLOSED_HH, 80);
			PlayNote(hMidiOut, KICK, 100);
			this_thread::sleep_for(std::chrono::milliseconds(200));
		}
		PlayNote(hMidiOut, CLOSED_HH, 80);
		PlayNote(hMidiOut, SNARE, 100);
		this_thread::sleep_for(std::chrono::milliseconds(200));
		if (i % 4 == 3) {
			PlayNote(hMidiOut, CLOSED_HH, 80);
			this_thread::sleep_for(std::chrono::milliseconds(100));
			PlayNote(hMidiOut, SNARE, 100);
			this_thread::sleep_for(std::chrono::milliseconds(100));
		} else {
			PlayNote(hMidiOut, CLOSED_HH, 80);
			this_thread::sleep_for(std::chrono::milliseconds(200));
		}
	}
	midiOutClose(hMidiOut);
	return 0;
}

