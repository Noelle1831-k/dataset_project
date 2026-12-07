#include "app.h"

void build_mask(const Store *st, int pid, char letter, bool use_letter,
                bool mask[BOARD_SIZE][BOARD_SIZE]) {
    for (int r = 0; r < BOARD_SIZE; r += 1) {
        for (int c = 0; c < BOARD_SIZE; c += 1) {
            if (store_owner(st, r, c) != pid) {
                mask[r][c] = true;
            } else if (use_letter && store_cell(st, r, c) != letter) {
                mask[r][c] = true;
            } else {
                mask[r][c] = false;
            }
        }
    }
}

int component_size(const Store *st, int r, int c) {
    char letter = store_cell(st, r, c);
    int owner = store_owner(st, r, c);
    bool mask[BOARD_SIZE][BOARD_SIZE];
    int fr[BOARD_SIZE * BOARD_SIZE];
    int fc[BOARD_SIZE * BOARD_SIZE];
    int count = 0;
    build_mask(st, owner, letter, true, mask);
    scan_component(st, r, c, mask, fr, fc, &count);
    return count;
}

int pattern_points(int size, int value) {
    int points = size * value;
    if (size >= 3) {
        points += size * 2;
    }
    return points;
}

const char *pattern_name(int size) {
    if (size >= 5) {
        return "CLUSTER";
    }
    if (size == 1) {
        return "SINGLE";
    } else if (size == 2) {
        return "PAIR";
    } else if (size == 3) {
        return "TRIO";
    } else if (size == 4) {
        return "QUAD";
    }
    return "SINGLE";
}

void cmd_pattern(Store *st, char **args, int argc, char *out) {
    if (argc != 1) {
        strcpy(out, "ERR BAD_ARGS");
        return;
    }
    int pid = parse_pid(args[0]);
    if (!store_valid_pid(st, pid)) {
        strcpy(out, "ERR BAD_PID");
        return;
    }
    bool mask[BOARD_SIZE][BOARD_SIZE];
    build_mask(st, pid, '.', false, mask);
    int fr[BOARD_SIZE * BOARD_SIZE];
    int fc[BOARD_SIZE * BOARD_SIZE];
    char best_name[16] = "NONE";
    int best_points = 0;
    int best_size = 0;
    bool has_best = false;
    for (int r = 0; r < BOARD_SIZE; r += 1) {
        for (int c = 0; c < BOARD_SIZE; c += 1) {
            if (mask[r][c]) {
                continue;
            }
            int count = 0;
            scan_component(st, r, c, mask, fr, fc, &count);
            char letter = store_cell(st, fr[0], fc[0]);
            int value = letter - 'A' + 1;
            int points = pattern_points(count, value);
            const char *name = pattern_name(count);
            if (!has_best) {
                strcpy(best_name, name);
                best_points = points;
                best_size = count;
                has_best = true;
                continue;
            }
            if (points > best_points) {
                strcpy(best_name, name);
                best_points = points;
                best_size = count;
            } else if (points == best_points && count < best_size) {
                strcpy(best_name, name);
                best_points = points;
                best_size = count;
            } else if (points == best_points && count == best_size
                       && strcmp(name, best_name) < 0) {
                strcpy(best_name, name);
            }
        }
    }
    snprintf(out, OUT_SIZE, "PATTERN P%d %s %d", pid, best_name, best_points);
}

void cmd_rank(Store *st, char **args, int argc, char *out) {
    (void)args;
    if (argc != 0) {
        strcpy(out, "ERR BAD_ARGS");
        return;
    }
    if (st->n_players == 0) {
        strcpy(out, "ERR NO_INIT");
        return;
    }
    int pid_row[MAX_PLAYERS];
    int score_row[MAX_PLAYERS];
    for (int pid = 1; pid <= st->n_players; pid += 1) {
        pid_row[pid - 1] = pid;
        score_row[pid - 1] = st->scores[pid];
    }
    for (int i = 0; i < st->n_players; i += 1) {
        for (int j = i + 1; j < st->n_players; j += 1) {
            bool swap = false;
            if (score_row[j] > score_row[i]) {
                swap = true;
            } else if (score_row[j] == score_row[i] && pid_row[j] < pid_row[i]) {
                swap = true;
            }
            if (swap) {
                int tmp_score = score_row[i];
                int tmp_pid = pid_row[i];
                score_row[i] = score_row[j];
                pid_row[i] = pid_row[j];
                score_row[j] = tmp_score;
                pid_row[j] = tmp_pid;
            }
        }
    }
    int off = snprintf(out, OUT_SIZE, "RANK ");
    for (int i = 0; i < st->n_players; i += 1) {
        if (i > 0) {
            off += snprintf(out + off, OUT_SIZE - off, ",");
        }
        off += snprintf(out + off, OUT_SIZE - off, "P%d:%d",
                        pid_row[i], score_row[i]);
    }
}
