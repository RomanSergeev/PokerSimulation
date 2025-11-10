#pragma once
#include "Bitwise.h"
#include <random>

extern ull allDeck;
extern ull board, hand2, hand3;
extern int i;
const int NONE = -1;

inline ull randomMask() {
    static thread_local std::minstd_rand gen(std::random_device{}());
    static thread_local std::uniform_int_distribution<int> dist(0, 51);
    return 1ll << dist(gen); // (rand() % 52);
}

inline void resetTest() { board = hand2 = hand3 = allDeck = 0; }
inline ull dealNewCard() {
    static ull mask;
    do { mask = randomMask(); } while (allDeck & mask);
    allDeck |= mask;
    return mask;
}

inline void dealBoard() { board |= dealNewCard(); }
inline void deal2() { hand2 |= dealNewCard(); }
inline void deal3() { hand3 |= dealNewCard(); }

inline int testStraight(const us& mask) {
    static int cycleMask;
    for (i = 8, cycleMask = straightStartMask; i >= 0; --i, cycleMask >>= 1)
        if ((mask & cycleMask) == cycleMask) return i+5;
    if ((mask & straightLastMask) == straightLastMask) return 4;
    return NONE;
}
inline int retainNHighestBits(int mask, int N) {
    static int toRemove;
    toRemove = __builtin_popcount(mask) - N;
    while (toRemove-- > 0) mask &= mask - 1;
    return mask;
}

enum Combination {
    HighCard,
    Pair,
    TwoPair,
    Set,
    Straight,
    Flush,
    FullHouse,
    Quads,
    StraightFlush
};

struct MadeHand {
    Combination combo;
    us main;
    us kicker;

    MadeHand(Combination _combo, us _main, us _kicker) : combo(_combo), main(_main), kicker(_kicker) {}
    MadeHand(Combination _combo, us _main) : combo(_combo), main(_main), kicker(0) {}

    bool operator == (const MadeHand& other) const { return combo == other.combo && main == other.main && kicker == other.kicker; }
    bool operator >  (const MadeHand& other) const { return combo > other.combo || (combo == other.combo && main > other.main) || (combo == other.combo && main == other.main && kicker > other.kicker); }
    bool operator <  (const MadeHand& other) const { return combo < other.combo || (combo == other.combo && main < other.main) || (combo == other.combo && main == other.main && kicker < other.kicker); }
    bool operator <= (const MadeHand& other) const { return *this == other || *this < other; }
    bool operator >= (const MadeHand& other) const { return *this == other || *this > other; }
};

MadeHand evaluate(ull hand);