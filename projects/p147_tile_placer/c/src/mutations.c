#include "app.h"

void cmd_place(Store *st, char **args, int argc, char *out) {
    if (argc != 4 && argc != 3) {
        strcpy(out, "ERR BAD_ARGS");
        return;
    }
    int pid = parse_pid(args[0]);
    if (!store_valid_pid(st, pid)) {
        strcpy(out, "ERR BAD_PID");
        return;
    }
    int r = -1;
    int c = -1;
    if (argc == 4) {
        if (!parse_int(args[1], &r) || !parse_int(args[2], &c)) {
            strcpy(out, "ERR BAD_ARGS");
            return;
        }
        if (!store_in_range(st, r, c)) {
            strcpy(out, "ERR OUT_OF_RANGE");
            return;
        }
    } else if (!parse_cell(args[1], &r, &c)) {
        strcpy(out, "ERR BAD_ARGS");
        return;
    }
    char tile = '.';
    int value = 0;
    if (!parse_tile(args[argc - 1], &tile, &value)) {
        strcpy(out, "ERR BAD_TILE");
        return;
    }
    if (store_cell(st, r, c) != '.') {
        strcpy(out, "ERR OCCUPIED");
        return;
    }
    int gain = place_gain(st, r, c, tile, value);
    store_set_cell(st, r, c, tile, pid);
    st->counts[pid] += 1;
    store_bump(st, pid, gain);
    st->played += 1;
    record_place(st, pid, r, c, tile, gain);
    snprintf(out, OUT_SIZE, "OK %d", gain);
}

void cmd_remove(Store *st, char **args, int argc, char *out) {
    if (argc != 3) {
        strcpy(out, "ERR BAD_ARGS");
        return;
    }
    int pid = parse_pid(args[0]);
    if (!store_valid_pid(st, pid)) {
        strcpy(out, "ERR BAD_PID");
        return;
    }
    int r = 0;
    int c = 0;
    if (!parse_int(args[1], &r) || !parse_int(args[2], &c)) {
        strcpy(out, "ERR BAD_ARGS");
        return;
    }
    if (!store_in_range(st, r, c)) {
        strcpy(out, "ERR OUT_OF_RANGE");
        return;
    }
    char tile = store_cell(st, r, c);
    if (tile == '.') {
        strcpy(out, "ERR EMPTY");
        return;
    }
    if (store_owner(st, r, c) != pid) {
        strcpy(out, "ERR NOT_OWNER");
        return;
    }
    int penalty = -(tile - 'A' + 1);
    if (component_size(st, r, c) >= 3) {
        penalty -= 3;
    }
    store_clear_cell(st, r, c);
    st->counts[pid] -= 1;
    store_bump(st, pid, penalty);
    record_remove(st, pid, r, c, tile, penalty);
    snprintf(out, OUT_SIZE, "OK %d", penalty);
}
