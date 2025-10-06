#include <iostream>
#include <vector>
#include <chrono>
#include <CoreWindow.h>

#include "hw_23_09.h"

using namespace std;
using namespace chrono;

vector <string> words{ "speed", "animal", "apple", "banana", "menu" };

string rndWords() {
	return words[rand() % words.size()];
}

void modeW() {
	cout << "\nVam nadaetsa randomne slovo, vvedit yogo shvidshe.\nDla startu gri - ENTER";
	cin.ignore();
	string res = rndWords();
	cout << endl << "\033[33m" << res << "\033[0m" << endl;

	auto startPlayer = steady_clock::now();

	string user;
	cin >> user;
	while (res != user) {
		cin >> user;
		if (user == res) {
			break;
		}
		cout << "Error";
	}

	auto endPlayer = steady_clock::now();
	duration<double> elapsedPlayer = endPlayer - startPlayer;
	double timePlayer = elapsedPlayer.count();

	cout << timePlayer << endl;
	cout << "\nDrukue PC ";
	auto startComp = steady_clock::now();
	for (int i = 0; i < 3; i++) {
		cout << ".";
		Sleep(1000);
	}

	auto endComp = steady_clock::now();
	duration<double> elapsedComp = endComp - startComp;
	double timeComp = elapsedComp.count();
	cout << endl << timeComp << endl;

	if (timePlayer > timeComp) {
		cout << "PC Vigrav!\n";
	}
	else if (timeComp > timePlayer) {
		cout << "Ludina vigrala\n";
	}
	else {
		cout << "Nichiya!\n";
	}
}

void modeTwo() {
	cout << "\nVvedit maksimalnu kilkist sliv za 1 hvilinu dla startu nazmit - ENTER\n";
	cin.ignore();

	string user_words;
	int true_words = 0;

	auto start = steady_clock::now();

	while (true) {
		string res = rndWords();
		cout << endl << "\033[33m" << res << "\033[0m" << endl;
		cin >> user_words;

		if (res == user_words) {
			true_words++;
		}
		else {
			cout << "Slovo nevirne\n";
		}

		auto end = steady_clock::now();
		duration<double> elapsed = end - start;
		double timeComp = elapsed.count();
		if (timeComp >= 60) {
			break;
		}

	}
	cout << "Za odny hvilinu vi vstigli napisati - " << true_words << " sliv\n";
}

int speed()
{
	cout << "\nVash vibir - Shvidkist druku\n\n";

	cout << "Menu gri:\n[1] Rezim po slovy\n[2] Druk za 1 hv\n-> ";

	int game = 0;
	cin >> game;
	switch (game) {
	case 1: modeW(); break;
	case 2: modeTwo(); break;
	}

	cout << "\nMenu [1] | Vihid [2]";
	int choice2 = 0;
	cin >> choice2;
	int res = 0;
	switch (choice2) {
	case 1: res = main(); break;
	case 2: exit; break;
	}

	return 0;
}