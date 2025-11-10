#include "Combination.h"

ull allDeck = 0;
ull board = 0, hand2 = 0, hand3 = 0;
int i = 0;

MadeHand evaluate(ull hand) {
    static int any4, any3, any2, anyOther2, anyMask;
    static int testValue;
    static ull allCards;
    static us suits[4], values[13];

    allCards = hand | board;

    suits[0] =  allCards        & suitMask0;
    suits[1] = (allCards >> 13) & suitMask0;
    suits[2] = (allCards >> 26) & suitMask0;
    suits[3] = (allCards >> 39) & suitMask0;

    if ((testValue = testStraight(suits[0])) != NONE) return MadeHand(Combination::StraightFlush, testValue);
    if ((testValue = testStraight(suits[1])) != NONE) return MadeHand(Combination::StraightFlush, testValue);
    if ((testValue = testStraight(suits[2])) != NONE) return MadeHand(Combination::StraightFlush, testValue);
    if ((testValue = testStraight(suits[3])) != NONE) return MadeHand(Combination::StraightFlush, testValue);

    values[ 0] = __builtin_popcountll(allCards & mask2);
    values[ 1] = __builtin_popcountll(allCards & mask3);
    values[ 2] = __builtin_popcountll(allCards & mask4);
    values[ 3] = __builtin_popcountll(allCards & mask5);
    values[ 4] = __builtin_popcountll(allCards & mask6);
    values[ 5] = __builtin_popcountll(allCards & mask7);
    values[ 6] = __builtin_popcountll(allCards & mask8);
    values[ 7] = __builtin_popcountll(allCards & mask9);
    values[ 8] = __builtin_popcountll(allCards & maskT);
    values[ 9] = __builtin_popcountll(allCards & maskJ);
    values[10] = __builtin_popcountll(allCards & maskQ);
    values[11] = __builtin_popcountll(allCards & maskK);
    values[12] = __builtin_popcountll(allCards & maskA);
    
    any4 = any3 = any2 = anyOther2 = NONE; // first appearance index, searching from above
    anyMask = 0;
    for (i = 12; i >= 0; --i) {
        if (values[i] != 0) anyMask |= (1 << i);
        if (any4 == NONE && values[i] == 4) any4 = i;
        if (any3 == NONE && values[i] == 3) any3 = i;
        if (any2 == NONE && values[i] == 2) any2 = i;
    }
    if (any4 != NONE) {
        anyMask ^= (1 << any4); // remove quad representative
        return MadeHand(Combination::Quads, any4, retainNHighestBits(anyMask, 1));
    }
    if (any3 != NONE && any2 != NONE) {
        return MadeHand(Combination::FullHouse, any3, any2);
    }
    if (__builtin_popcount(suits[0]) > 4) return MadeHand(Combination::Flush, retainNHighestBits(suits[0], 5));
    if (__builtin_popcount(suits[1]) > 4) return MadeHand(Combination::Flush, retainNHighestBits(suits[1], 5));
    if (__builtin_popcount(suits[2]) > 4) return MadeHand(Combination::Flush, retainNHighestBits(suits[2], 5));
    if (__builtin_popcount(suits[3]) > 4) return MadeHand(Combination::Flush, retainNHighestBits(suits[3], 5));
    if ((testValue = testStraight(anyMask)) != NONE) return MadeHand(Combination::Straight, testValue);
    if (any3 != NONE) {
        anyMask ^= (1 << any3);
        return MadeHand(Combination::Set, any3, retainNHighestBits(anyMask, 2));
    }
    if (any2 != NONE) {
        anyMask ^= (1 << any2);
        anyOther2 = NONE;
        for (i = any2 - 1; i >= 0; --i)
            if (values[i] == 2) { anyOther2 = i; break; }
        if (anyOther2 != NONE) {
            anyMask ^= (1 << anyOther2);
            return MadeHand(Combination::TwoPair, (1 << any2) | (1 << anyOther2), retainNHighestBits(anyMask, 1));
        } else return MadeHand(Combination::Pair, any2, retainNHighestBits(anyMask, 3));
    }
    return MadeHand(Combination::HighCard, retainNHighestBits(anyMask, 5), 0);
}