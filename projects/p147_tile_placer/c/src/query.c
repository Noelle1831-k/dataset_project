#include "app.h"

void cmd_query(Store *st, char **args, int argc, char *out) {
    if (argc < 1 || argc > 2) {
        strcpy(out, "ERR BAD_ARGS");
        return;
    }
    int pid = parse_pid(args[0]);
    if (!store_valid_pid(st, pid)) {
        strcpy(out, "ERR BAD_PID");
        return;
    }
    if (st->n_players == 0) {
        strcpy(out, "ERR NO_INIT");
        return;
    }
    char wanted = '.';
    bool use_filter = false;
    if (argc == 2) {
        int value = 0;
        if (!parse_tile(args[1], &wanted, &value)) {
            strcpy(out, "ERR BAD_TILE");
            return;
        }
        use_filter = true;
    }
    Cell cells[BOARD_SIZE * BOARD_SIZE];
    int count = store_cells_of(st, pid, cells);
    int out_count = 0;
    for (int i = 0; i < count; i += 1) {
        if (!use_filter || cells[i].tile == wanted) {
            out_count += 1;
        }
    }
    int off = snprintf(out, OUT_SIZE, "QUERY P%d %d %d ",
                       pid, st->counts[pid], st->scores[pid]);
    if (out_count == 0) {
        snprintf(out + off, OUT_SIZE - off, "-");
        return;
    }
    bool first = true;
    for (int i = 0; i < count; i += 1) {
        if (use_filter && cells[i].tile != wanted) {
            continue;
        }
        if (!first) {
            off += snprintf(out + off, OUT_SIZE - off, ";");
        }
        off += snprintf(out + off, OUT_SIZE - off, "%d,%d:%c",
                        cells[i].r, cells[i].c, cells[i].tile);
        first = false;
    }
}

void cmd_state(Store *st, char **args, int argc, char *out) {
    (void)args;
    if (argc != 0) {
        strcpy(out, "ERR BAD_ARGS");
        return;
    }
    if (st->n_players == 0) {
        strcpy(out, "ERR NO_INIT");
        return;
    }
    int off = 0;
    for (int r = 0; r < BOARD_SIZE; r += 1) {
        if (r > 0) {
            off += snprintf(out + off, OUT_SIZE - off, "\n");
        }
        off += snprintf(out + off, OUT_SIZE - off, "ROW %d ", r);
        for (int c = 0; c < BOARD_SIZE; c += 1) {
            off += snprintf(out + off, OUT_SIZE - off, "%c", st->grid[r][c]);
        }
    }
}

int scan_component(const Store *st, int r, int c,
                   bool visited[BOARD_SIZE][BOARD_SIZE],
                   int *fr, int *fc, int *count) {
    char letter = store_cell(st, r, c);
    int stack_r[BOARD_SIZE * BOARD_SIZE];
    int stack_c[BOARD_SIZE * BOARD_SIZE];
    int top = 0;
    int found = 0;
    stack_r[top] = r;
    stack_c[top] = c;
    top += 1;
    visited[r][c] = true;
    while (top > 0) {
        top -= 1;
        int cr = stack_r[top];
        int cc = stack_c[top];
        fr[found] = cr;
        fc[found] = cc;
        found += 1;
        int dr[4] = {1, -1, 0, 0};
        int dc[4] = {0, 0, 1, -1};
        for (int d = 0; d < 4; d += 1) {
            int nr = cr + dr[d];
            int nc = cc + dc[d];
            if (!store_in_range(st, nr, nc)) {
                continue;
            }
            if (visited[nr][nc]) {
                continue;
            }
            if (store_cell(st, nr, nc) != letter) {
                continue;
            }
            visited[nr][nc] = true;
            stack_r[top] = nr;
            stack_c[top] = nc;
            top += 1;
        }
    }
    *count = found;
    return found;
}
