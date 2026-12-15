#include <stdlib.h>
#include "tools.h"

// 快速计算非负整数的非负整数次幂
int rec_pow(int base,int exp) {
    if (base < 0 || exp < 0) {
        perror("base or exp can't bellow zero.");
    }
    if (exp == 0) {
        if (base == 0) {
            perror("base is zero while exp is zero.");
        } else {
            return 1;
        }
    }
    int half = rec_pow(base, exp / 2);
    if (exp % 2) {
        return half * half * base;
    } else {
        return half * half;
    }
}

// 随机数生成, 用于 zobrist (返回值为生成的随机数, 函数会同步更新 state)
unsigned long long xorshift64star(unsigned long long *state) {
    unsigned long long x = *state;
    x ^= x >> 12;
    x ^= x << 25;
    x ^= x >> 27;
    *state = x;
    return x * 2685821657736338717ULL; // 即 0x2545F4914F6CDD1D
}
