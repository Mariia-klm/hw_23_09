#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
#include <ctime>
#include <cstdlib>
#include <chrono>

#include "hw_23_09.h"

using namespace std;
using namespace chrono;

struct Riddle {
    string word;
    string hint;
};

string shuffleWord(const string& word) {
    string shuffled = word;
    if (word.size() > 1) {
        do {
            random_shuffle(shuffled.begin(), shuffled.end());
        } while (shuffled == word);
    }
    return shuffled;
}

int quest() {

    cout << "\nVash vibir - Vgadai slovo\n\n";

    ifstream file("riddle.txt");
    if (!file) {
        cout << "Pomilka vidkrita failu!";
        return 1;
    }

    vector<Riddle> riddles;
    string line;

    while (getline(file, line)) {
        size_t pos = line.find('|');
        if (pos != string::npos) {
            Riddle r;
            r.word = line.substr(0, pos);
            r.hint = line.substr(pos + 1);
            riddles.push_back(r);
        }
    }
    file.close();

    if (riddles.empty()) {
        cout << "File porozhniy!" << endl;
        return 1;
    }

    srand(time(NULL));

    while (!riddles.empty()) {
        int randRow = rand() % riddles.size();
        Riddle current = riddles[randRow];
        riddles.erase(riddles.begin() + randRow);

        string shuffled = shuffleWord(current.word);

        cout << "\nVgadai slovo: " << shuffled << endl;

        bool guessed = false;
        bool usedHint = false;

        auto start = steady_clock::now();

        while (!guessed) {
            cout << "\nVvedit vidpovid (abo 'hint' dla pidkazki, 'exit' dlaa vihodu): ";
            string answer;
            cin >> answer;

            if (answer == "exit") {
                cout << "Gru zaversheno!" << endl;
                return 0;
            }
            else if (answer == "hint") {
                cout << "Pidkazka: " << current.hint << endl;
                usedHint = true;
            }
            else if (answer == current.word) {
                auto end = steady_clock::now();
                auto elapsed = duration_cast<seconds>(end - start).count();

                if (usedHint) elapsed += 30;

                cout << "Pravilno! Slovo: " << current.word << endl;
                cout << "Chas: " << elapsed << " sekund\n";
                guessed = true;
            }
            else {
                cout << "Nepravilno, sprobuyte she raz!" << endl;
            }
        }

        if (riddles.empty()) {
            cout << "\nSlova zakinchilisya! Gru zaversheno!" << endl;
        }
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