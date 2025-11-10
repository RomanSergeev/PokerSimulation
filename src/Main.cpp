#include <iostream>
#include <fstream>
#include <sstream>
#include "Combination.h"

int wins[9][9] = { {0} };
int sameWins2[9] = { 0 };
int sameWins3[9] = { 0 };
int totalWins2 = 0, totalWins3 = 0, totalDraws = 0;
const int TESTS = 1e8;
const int PERCENT = TESTS / 100;
const char tab = '\t';
// int results[9] = { 0 };

void performTest() {
    resetTest();
    dealBoard();
    dealBoard();
    dealBoard();
    dealBoard();
    dealBoard();
    deal2();
    deal2();
    //return evaluate(hand2).combo;
    deal3();
    deal3();
    deal3();
    MadeHand mh2 = evaluate(hand2);
    MadeHand mh3 = evaluate(hand3);
    int c2 = mh2.combo, c3 = mh3.combo;
    if (c2 != c3) {
        ++wins[c2][c3];
        totalWins2 += c2 > c3;
        totalWins3 += c2 < c3;
    } else {
        if (mh2 == mh3) { ++wins [c2][c2]; ++totalDraws; }
        if (mh2  > mh3) { ++sameWins2[c2]; ++totalWins2; }
        if (mh2  < mh3) { ++sameWins3[c2]; ++totalWins3; }
    }
}

int main() {
    using namespace std;
    for (int index = 0; index < TESTS; ++index) {
        if (index % PERCENT == 0) cout << index / PERCENT << endl;
        performTest();
        //++results[performTest()];
    }

    ostringstream oss;
    for (int index = 0; index < 9; ++index) {
        for (int j = 0; j < 9; ++j) {
            oss << wins[index][j] << tab;
        }
        oss << endl;
    }
    oss << endl;
    for (int index = 0; index < 9; ++index)
        oss << sameWins2[index] << tab;
    oss << endl;
    for (int index = 0; index < 9; ++index)
        oss << sameWins3[index] << tab;
    oss << endl;
    oss << "Total wins p2: " << totalWins2 << endl;
    oss << "Total wins p3: " << totalWins3 << endl;
    oss << "Total draws  : " << totalDraws << endl;

    std::ofstream file("Simulation.txt", std::ios::out | std::ios::trunc);
    if (!file) throw std::runtime_error("Could not open file for writing");
    file << oss.str();

    system("pause");
    return 0;
}