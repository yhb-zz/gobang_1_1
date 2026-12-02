#include "linked_list.h"

#define DOUBLE_COLOR_FIVE -1
#define WHITE_FIVE -2
#define BLACK_FIVE -3
#define DOUBLE_COLOR_FOUR -4
#define WHITE_FOUR -5
#define BLACK_FOUR -6
#define WHITE_THREE_FOUR -7
#define BLACK_THREE_FOUR -8
#define WHITE_DOUBLE_THREE -9
#define BLACK_DOUBLE_THREE -10

#define FIVE_LINE 6
#define FOUR_ALIVE 5
#define FOUR_SLEEPING 4
#define THREE_ALIVE 3
#define THREE_SLEEPING 2
#define TWO_ALIVE 1
#define NONSENSE 0

const int direct[4][2][2] = {{{-1, 0}, {1, 0}},\
                             {{0, -1}, {0, 1}},\
                             {{-1, -1}, {1, 1}},\
                             {{-1, 1}, {1, -1}}};

typedef struct {
    int record[15][15];
    int double_color_five;
    int white_five;
    int black_five;
    int double_color_four;
    int white_four;
    int black_four;
    int white_three_four;
    int black_three_four;
    int white_double_three;
    int black_double_three;
    int others;
} PointsRecord;

// cycle 为嵌套层数, 默认值为 0
int line_eval(int board[15][15], int x, int y, int color, int direct[2][2], int cycle) {
    board[x][y] = color;  // 假装在 (x, y) 落子
    int length = 1;
    int block = 0;  // 值为 0 表示连子两侧都是空位 1 表示被堵一头 2 表示全部被堵
    int empty1_x = -1, empty1_y = -1;
    int empty2_x = -1, empty2_y = -1;

    for (int j = 0; j <= 1; j++) {
        int i = 1;
        int x_pos = x + i * direct[j][0];
        int y_pos = y + i * direct[j][1];
        while (1) {
            if (x_pos >= 0 && x_pos <= 14 && y_pos >= 0 && y_pos <= 14) {
                if (board[x_pos][y_pos] == color) length++;
                else if (board[x_pos][y_pos] == 0) {
                    if (j == 0) {
                        empty1_x = x_pos;
                        empty1_y = y_pos;
                    } else {
                        empty2_x = x_pos;
                        empty2_y = y_pos;
                    }
                    break;
                }
                else {
                    block++;
                    break;
                }
            } else {
                block++;
                break;
            }
            i++;
            x_pos = x + i * direct[j][0];
            y_pos = y + i * direct[j][1];
        }
    }

    board[x][y] = 0;
    if (length >= 5) return FIVE_LINE;
    if (block == 2) return NONSENSE;
    if (length == 4 && block == 0) return FOUR_ALIVE;
    if (length == 4 && block == 1) return FOUR_SLEEPING;

    board[x][y] = color;
    int empty1 = NONSENSE, empty2 = NONSENSE;
    if (empty1_x != -1) empty1 = line_eval(board, empty1_x, empty1_y, color, direct, cycle + 1);
    if (empty2_x != -1) empty2 = line_eval(board, empty2_x, empty2_y, color, direct, cycle + 1);
    if (empty1 == FIVE_LINE || empty2 == FIVE_LINE) return FOUR_SLEEPING;
    if (empty1 == FOUR_ALIVE || empty2 == FOUR_ALIVE) return THREE_ALIVE;

    board[x][y] = 0;
}

int point_eval(int board[15][15], int x, int y) {
    for (int color = 1; color <= 2; color++) {
        for (int i = 0; i < 4; i++) {

        }
    }
}

Node * gen_init(int board[15][15], PointsRecord * record) {
    ;
}

Node * gen_fresh(int board[15][15], PointsRecord * record) {
    ;
}