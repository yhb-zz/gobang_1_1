#ifndef TOOLS_H
#define TOOLS_H

#define INITIAL_SEED 11376585873831986980

int rec_pow(int base,int exp);

unsigned long long xorshift64star(unsigned long long *state);

#endif //TOOLS_H
