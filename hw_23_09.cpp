#include <iostream>

#include "speed.h"
#include "answers.h"
#include "quest.h"

using namespace std;

int main()
{
    cout << "\n-----Kolecia igor-----\n[1] Shvidkist druku\n[2] Vgadai slovo\n[3] Rozgadai zagadku\n";
    int choice = 0;
    cout << "Vash vibir: ";
    cin >> choice;
    switch (choice) {
    case 1: choice = speed(); break;
    case 2: choice = quest(); break;
    case 3: choice = answ(); break;
    }
    return 0;
}