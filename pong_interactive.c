#include <ncurses.h>
#include <stdio.h>

int digit_on(int d, int dx, int dy);
void draw_number_at_position(long n, int start_x, int start_y);

void draw_field(int first_pos, int second_pos, int ball_x, int ball_y, int FIELD_H, int FIELD_W,
                int first_score, int second_score) {
    clear();
    start_color();
    init_pair(1, COLOR_RED, COLOR_BLACK);
    init_pair(2, COLOR_WHITE, COLOR_BLACK);

    for (int point_y = 0; point_y <= FIELD_H + 1; point_y++) {
        for (int point_x = 0; point_x <= FIELD_W + 1; point_x++) {
            if (point_y == 0 || point_y == FIELD_H + 1) {
                attron(COLOR_PAIR(1));
                mvprintw(point_y, point_x, "+");
                attroff(COLOR_PAIR(1));
            } else if (point_x == ball_x && point_y == ball_y && second_score != 21 && first_score != 21) {
                mvprintw(point_y, point_x, "O");
            } else if (point_y >= first_pos && point_y <= first_pos + 2 && point_x == 1) {
                mvprintw(point_y, point_x, "|");
            } else if (point_y >= second_pos && point_y <= second_pos + 2 && point_x == FIELD_W) {
                mvprintw(point_y, point_x, "|");
            } else if (point_x == 0 || point_x == FIELD_W + 1) {
                attron(COLOR_PAIR(1));
                mvprintw(point_y, point_x, "+");
                attroff(COLOR_PAIR(1));
            } else if (point_x == FIELD_W / 2) {
                mvprintw(point_y, point_x, "|");
            } else {
                mvprintw(point_y, point_x, " ");
            }
        }
    }
    draw_number_at_position(first_score, (first_score > 9 ? 24 : 27), 5);
    draw_number_at_position(second_score, 50, 5);

    refresh();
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
        int ch = getch();
        char move = ' ';
        if (ch != ERR) {
            if (ch == 'a' || ch == 'z' || ch == 'k' || ch == 'm' || ch == ' ') {
                move = (char)ch;
            }
        }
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
        refresh();
        napms(160);
    }
    return scorer;
}

int main() {
    int FIELD_H = 25, FIELD_W = 80;
    int first_pos = 14, second_pos = 14, first_score = 0, second_score = 0, scorer = 0;
    int ball_x = FIELD_W / 2, ball_y = 13, ball_dx = 1, ball_dy = 1;
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    curs_set(0);
    play(first_score, second_score, FIELD_H, FIELD_W, first_pos, second_pos, scorer, ball_x, ball_y, ball_dx,
         ball_dy);
    attron(COLOR_PAIR(2));
    mvprintw(FIELD_H / 2, FIELD_W / 2 - 6, "PLAYER %d WINS", (first_score > second_score) ? 2 : 1);
    attroff(COLOR_PAIR(2));
    ball_x = -1;
    refresh();
    getchar();
    napms(1000);
    endwin();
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
            mvprintw(start_y + y, start_x + x, "%c", ch);
        }
    }
}
