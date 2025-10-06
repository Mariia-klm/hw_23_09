#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>

#include "hw_23_09.h"

using namespace std;

struct Riddle {
    string word;
    string hint;
};

int answ() {
    cout << "\nVash vibir - Zagadka\n\n";

    ifstream file("riddle.txt");
    if (!file) {
        cout << "Error opening riddle.txt!" << endl;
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
        cout << "File is empty!" << endl;
        return 1;
    }

    srand(time(NULL));
    int randRow = rand() % riddles.size();
    Riddle current = riddles[randRow];

    cout << "\nZagadka: " << current.hint << endl;

    string answer;
    while (true) {
        cout << "Vasha vidpovid: ";
        cin >> answer;

        if (answer == current.word) {
            cout << "Pravilno! slovo: " << current.word << endl;
            break;
        }
        else {
            cout << "Nevirno!" << endl;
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