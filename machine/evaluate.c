/*
 * 评估函数: 评估当前局面, 对黑棋有利的棋型为正, 对白棋有利的棋型为负
 * (以下为绝对值)
 * 连五: 10000~20000
 * 活四: 1000
 * 活三/冲四: 100
 * 活二/冲三: 10
 * 活一/冲二: 1
 */
#include <stdint.h>
#include "evaluate.h"

// 状态(state) 应用于 eval_refresh()
#define NEW_LINE 1  // 新增连子
#define STRETCH 2  // 延申

const int direct[4][2][2] = {{{-1, 0}, {1, 0}},\
                             {{0, -1}, {0, 1}},\
                             {{-1, -1}, {1, 1}},\
                             {{-1, 1}, {1, -1}}};

int settle(int color, int length, int block) {

    if (length >= 5) return color == 1 ? 10000 : -10000;

    switch (block) {
        case 1:
            switch(length) {
                case 1:
                    return 0;
                    break;
                case 2:
                    return color == 1 ? 1 : -1;
                    break;
                case 3:
                    return color == 1 ? 10 : -10;
                    break;
                case 4:
                    return color == 1 ? 100 : -100;
                    break;
            }
            break;
        case 0:
            switch(length) {
                case 1:
                    return color == 1 ? 1 : -1;
                    break;
                case 2:
                    return color == 1 ? 10 : -10;
                    break;
                case 3:
                    return color == 1 ? 100 : -100;
                    break;
                case 4:
                    return color == 1 ? 1000 : -1000;
                    break;
            }
            break;
        case 2:
            return 0;
            break;
    }
}

void judge(_Bool is_edge,int new_color, int * color, int * length, int * block, int16_t * score) {

    switch (*color) {
        case 0:
            switch (new_color) {
                case 0:
                    break;
                case 1:
                    *color = 1;
                    *length = 1;
                    *block = is_edge ? 1 : 0;
                    break;
                case 2:
                    *color = 2;
                    *length = 1;
                    *block = is_edge ? 1 : 0;
                    break;
            }
            break;
        case 1:
            switch (new_color) {
                case 0:
                    *score += settle(*color, *length, *block);
                    *color = 0;
                    *length = 0;
                    *block = 0;
                    break;
                case 1:
                    (*length)++;
                    break;
                case 2:
                    (*block)++;
                    *score += settle(*color, *length, *block);
                    *color = 2;
                    *length = 1;
                    *block = 1;
                    break;
            }
            break;
        case 2:
            switch (new_color) {
                case 0:
                    *score += settle(*color, *length, *block);
                    *color = 0;
                    *length = 0;
                    *block = 0;
                    break;
                case 1:
                    (*block)++;
                    *score += settle(*color, *length, *block);;
                    *color = 1;
                    *length = 1;
                    *block = 1;
                    break;
                case 2:
                    (*length)++;
                    break;
            }
            break;
    }
}

int16_t evaluate(int board[15][15]) {
    int i, j;
    int color = 0;
    int length = 0;
    int block = 0;
    int16_t score = 0;
    int debug;

    for (i = 0; i < 15; i++) {
        for (j = 0; j < 15; j++) {
            judge(j == 0, board[i][j], &color, &length, &block, &score);
        }
        if (color) {
            block++;
            score += settle(color, length, block);
        }
        color = 0;
        length = 0;
        block = 0;
    }

    for (j = 0; j < 15; j++) {
        for (i = 0; i < 15; i++) {
            judge(i == 0, board[i][j], &color, &length, &block, &score);
        }
        if (color) {
            block++;
            score += settle(color, length, block);
        }
        color = 0;
        length = 0;
        block = 0;
    }

    for (i = 0; i < 11; i++) {
        for (j = 0; j < 15-i; j++) {
            judge(j == 0, board[i+j][j], &color, &length, &block, &score);
        }
        if (color) {
            block++;
            score += settle(color, length, block);
        }
        color = 0;
        length = 0;
        block = 0;
    }

    for (j = 1; j < 11; j++) {
        for (i = 0; i < 15-j; i++) {
            judge(i == 0, board[i][i+j], &color, &length, &block, &score);
        }
        if (color) {
            block++;
            score += settle(color, length, block);
        }
        color = 0;
        length = 0;
        block = 0;
    }

    for (i = 4; i < 15; i++) {
        for (j = 0; j < i+1; j++) {
            judge(j == 0, board[i-j][j], &color, &length, &block, &score);
        }
        if (color) {
            block++;
            debug = settle(color, length, block);
            score += debug;
        }
        color = 0;
        length = 0;
        block = 0;
    }

    for (j = 1; j < 11; j++) {
        for (i = 0; i < 15-j; i++) {
            judge(i == 0, board[14-i][i+j], &color, &length, &block, &score);
        }
        if (color) {
            block++;
            debug = settle(color, length, block);
            score += debug;
        }
        color = 0;
        length = 0;
        block = 0;
    }

    return score;
}

// 返回值为增量
int16_t eval_refresh(int board[15][15], int x, int y) {
    int color = board[x][y];
    int16_t addend = 0;
    int l_len = 0, r_len = 0;
    int l_color = 0, r_color = 0;
    int l_block = 0, r_block = 0;

    for (int i = 0; i < 4; i++) {
        int new_x = x + direct[i][0][0];
        int new_y = y + direct[i][0][1];
        if (new_x >= 0 && new_x <= 14 && new_y >= 0 && new_y <= 14) {
            
        }
    }
}
