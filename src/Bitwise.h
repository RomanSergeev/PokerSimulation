#pragma once

typedef unsigned long long ull;
typedef unsigned short us;

const ull suitMask0 = 8191;

const ull mask2 = 1 + (1<<13) + (1<<26) + (1ll << 39);
const ull mask3 = mask2 <<  1;
const ull mask4 = mask2 <<  2;
const ull mask5 = mask2 <<  3;
const ull mask6 = mask2 <<  4;
const ull mask7 = mask2 <<  5;
const ull mask8 = mask2 <<  6;
const ull mask9 = mask2 <<  7;
const ull maskT = mask2 <<  8;
const ull maskJ = mask2 <<  9;
const ull maskQ = mask2 << 10;
const ull maskK = mask2 << 11;
const ull maskA = mask2 << 12;

const int straightStartMask = 31 << 8;
const int straightLastMask = 0b1000000001111;