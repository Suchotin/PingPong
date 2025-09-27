#include <stdio.h>

int digit_on(int d, int dx, int dy);
void draw_number_at_position(long n, int start_x, int start_y);

void draw_field(int first_pos, int second_pos, int ball_x, int ball_y, int FIELD_H, int FIELD_W,
                int first_score, int second_score) {
    printf("\033[H\033[J");
    for (int point_y = 0; point_y <= FIELD_H + 1; point_y++) {
        for (int point_x = 0; point_x <= FIELD_W + 1; point_x++) {
            if (point_y == 0 || point_y == FIELD_H + 1) {
                printf("\033[31m+\033[0m");
            } else if (point_x == ball_x && point_y == ball_y && ball_x > 0 && ball_y > 0 &&
                       second_score != 21 && first_score != 21) {
                printf("O");
            } else if (point_y >= first_pos && point_y <= first_pos + 2 && point_x == 1) {
                printf("|");
            } else if (point_y >= second_pos && point_y <= second_pos + 2 && point_x == FIELD_W) {
                printf("|");
            } else if (point_x == 0 || point_x == FIELD_W + 1) {
                printf("\033[31m+\033[0m");
            } else if (point_x == FIELD_W / 2) {
                printf("|");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    draw_number_at_position(first_score, 34, 5);
    draw_number_at_position(second_score, 44, 5);
}

int check_vertical_bounce(int ball_y, int ball_dy, int FIELD_H) {
    if (ball_y == 1 || ball_y == FIELD_H) {
        ball_dy *= -1;
    }
    return ball_dy;
}

int check_horizontal_bounce(int first_pos, int second_pos, int ball_x, int ball_y, int ball_dx, int FIELD_W) {
    if ((ball_x == 2 && ball_y >= first_pos && ball_y <= first_pos + 2) ||
        (ball_x == FIELD_W - 1 && ball_y >= second_pos && ball_y <= second_pos + 2)) {
        ball_dx *= -1;
    }
    return ball_dx;
}

int check_scorer(int ball_x, int FIELD_W) {
    int res = 0;
    if (ball_x == 1) {
        res = 2;
    } else if (ball_x == FIELD_W + 1) {
        res = 1;
    }
    return res;
}

int check_input() {
    char move, sym;
    int valid = 0;
    while (!valid) {
        if (scanf("%c%c", &move, &sym) == 2 && sym == '\n') {
            if (move == 'a' || move == 'z' || move == 'k' || move == 'm' || move == ' ') {
                valid = 1;
            }
        } else {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
        }
    }
    return move;
}

int play(int first_score, int second_score, int FIELD_H, int FIELD_W, int first_pos, int second_pos,
         int scorer, int ball_x, int ball_y, int ball_dx, int ball_dy) {
    while (first_score < 21 && second_score < 21) {
        scorer = check_scorer(ball_x, FIELD_W);
        if (scorer == 1) {
            first_score++;
            ball_x = FIELD_W / 2;
            ball_y = 13;
            ball_dx = 1;
            ball_dy = -1;
        } else if (scorer == 2) {
            second_score++;
            ball_x = FIELD_W / 2;
            ball_y = 13;
            ball_dx = -1;
            ball_dy = 1;
        }
        draw_field(first_pos, second_pos, ball_x, ball_y, FIELD_H, FIELD_W, first_score, second_score);
        char move = check_input();
        if (move == 'a' && first_pos > 1) {
            first_pos--;
        } else if (move == 'z' && first_pos < FIELD_H - 2) {
            first_pos++;
        } else if (move == 'k' && second_pos > 1) {
            second_pos--;
        } else if (move == 'm' && second_pos < FIELD_H - 2) {
            second_pos++;
        } else if (move == ' ') {
        }
        ball_dx = check_horizontal_bounce(first_pos, second_pos, ball_x, ball_y, ball_dx, FIELD_W);
        ball_dy = check_vertical_bounce(ball_y, ball_dy, FIELD_H);
        ball_x += ball_dx;
        ball_y += ball_dy;
    }
    return scorer;
}

int main() {
    int FIELD_H = 25, FIELD_W = 80;
    int first_pos = 14, second_pos = 14, first_score = 0, second_score = 0, scorer = 0;
    int ball_x = FIELD_W / 2, ball_y = 13, ball_dx = 1, ball_dy = 1;
    play(first_score, second_score, FIELD_H, FIELD_W, first_pos, second_pos, scorer, ball_x, ball_y, ball_dx,
         ball_dy);
    printf("PLAYER %d WINS\n", (first_score > second_score) ? 2 : 1);
    return 0;
}

int digit_on(int d, int dx, int dy) {
    int res = 0;
    if (d == 0) {
        if ((dy == 0 && dx == 1) || (dy == 2 && dx == 1) || (dy == 1 && dx == 0) || (dy == 1 && dx == 2) ||
            (dy == 2 && dx == 0) || (dy == 2 && dx == 2))
            res = 1;
    } else if (d == 1) {
        if ((dy == 1 && dx == 2) || (dy == 2 && dx == 2)) res = 1;
    } else if (d == 2) {
        if ((dy == 0 && dx == 1) || (dy == 1 && dx == 2) || (dy == 1 && dx == 1) || (dy == 2 && dx == 0) ||
            (dy == 2 && dx == 1))
            res = 1;
    } else if (d == 3) {
        if ((dy == 0 && dx == 1) || (dy == 1 && dx == 2) || (dy == 1 && dx == 1) || (dy == 2 && dx == 1) ||
            (dy == 2 && dx == 2))
            res = 1;
    } else if (d == 4) {
        if ((dy == 1 && dx == 0) || (dy == 1 && dx == 1) || (dy == 1 && dx == 2) || (dy == 2 && dx == 2))
            res = 1;
    } else if (d == 5) {
        if ((dy == 0 && dx == 1) || (dy == 1 && dx == 0) || (dy == 1 && dx == 1) || (dy == 2 && dx == 1) ||
            (dy == 2 && dx == 2))
            res = 1;
    } else if (d == 6) {
        if ((dy == 0 && dx == 1) || (dy == 1 && dx == 0) || (dy == 1 && dx == 1) || (dy == 2 && dx == 0) ||
            (dy == 2 && dx == 1) || (dy == 2 && dx == 2))
            res = 1;
    } else if (d == 7) {
        if ((dy == 0 && dx == 1) || (dy == 1 && dx == 2) || (dy == 2 && dx == 2)) res = 1;
    } else if (d == 8) {
        if ((dy == 0 && dx == 1) || (dy == 1 && dx == 0) || (dy == 1 && dx == 1) || (dy == 1 && dx == 2) ||
            (dy == 2 && dx == 0) || (dy == 2 && dx == 1) || (dy == 2 && dx == 2))
            res = 1;
    } else if (d == 9) {
        if ((dy == 0 && dx == 1) || (dy == 1 && dx == 0) || (dy == 1 && dx == 1) || (dy == 1 && dx == 2) ||
            (dy == 2 && dx == 1) || (dy == 2 && dx == 2))
            res = 1;
    }
    return res;
}

void draw_number_at_position(long n, int start_x, int start_y) {
    if (n < 0) n = -n;
    long temp = n;
    int len = 0;
    if (temp == 0) len = 1;
    while (temp > 0) {
        len++;
        temp /= 10;
    }
    for (int y = 0; y < 3; y++) {
        for (int x = 0; x < len * 4 - 1; x++) {
            char ch = ' ';
            int digit_index = x / 4;
            int dx = x % 4;

            if (dx == 3) {
                ch = ' ';
            } else {
                temp = n;
                for (int i = 0; i < len - digit_index - 1; i++) {
                    temp /= 10;
                }
                int d = temp % 10;
                if (digit_on(d, dx, y)) {
                    ch = (dx == 1) ? '_' : '|';
                }
            }
            printf("\033[%d;%dH%c", start_y + y, start_x + x, ch);
            printf("\033[%d;%dH", 27, 83);
        }
    }
}
