#include "app.hpp"

string cmd_place(Store &st, const vector<string> &args) {
    int count = static_cast<int>(args.size());
    if (count != 4 && count != 3) {
        return "ERR BAD_ARGS";
    }
    int pid = parse_pid(args[0]);
    if (!st.valid_pid(pid)) {
        return "ERR BAD_PID";
    }
    int r = -1;
    int c = -1;
    if (count == 4) {
        if (!parse_int(args[1], r) || !parse_int(args[2], c)) {
            return "ERR BAD_ARGS";
        }
        if (!st.in_range(r, c)) {
            return "ERR OUT_OF_RANGE";
        }
    } else {
        if (!parse_cell(args[1], r, c)) {
            return "ERR BAD_ARGS";
        }
    }
    char tile = '.';
    int value = 0;
    if (!parse_tile(args[count - 1], tile, value)) {
        return "ERR BAD_TILE";
    }
    if (st.cell(r, c) != '.') {
        return "ERR OCCUPIED";
    }
    int gain = place_gain(st, r, c, tile, value);
    st.set_cell(r, c, tile, pid);
    st.counts[pid] += 1;
    st.bump(pid, gain);
    st.played += 1;
    record_place(st, pid, r, c, tile, gain);
    return "OK " + to_string(gain);
}

string cmd_remove(Store &st, const vector<string> &args) {
    if (args.size() != 3) {
        return "ERR BAD_ARGS";
    }
    int pid = parse_pid(args[0]);
    if (!st.valid_pid(pid)) {
        return "ERR BAD_PID";
    }
    int r = 0;
    int c = 0;
    if (!parse_int(args[1], r) || !parse_int(args[2], c)) {
        return "ERR BAD_ARGS";
    }
    if (!st.in_range(r, c)) {
        return "ERR OUT_OF_RANGE";
    }
    char tile = st.cell(r, c);
    if (tile == '.') {
        return "ERR EMPTY";
    }
    if (st.owner(r, c) != pid) {
        return "ERR NOT_OWNER";
    }
    int penalty = -(tile - 'A' + 1);
    if (component_size(st, r, c) >= 3) {
        penalty -= 3;
    }
    st.clear_cell(r, c);
    st.counts[pid] -= 1;
    st.bump(pid, penalty);
    record_remove(st, pid, r, c, tile, penalty);
    return "OK " + to_string(penalty);
}
