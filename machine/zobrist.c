#include "zobrist.h"

// 随机数生成, 用于 zobrist (返回值为生成的随机数, 函数会同步更新 state)
unsigned long long xorshift64star(unsigned long long *state) {
    unsigned long long x = *state;
    x ^= x >> 12;
    x ^= x << 25;
    x ^= x >> 27;
    *state = x;
    return x * 2685821657736338717ULL; // 即 0x2545F4914F6CDD1D
}
