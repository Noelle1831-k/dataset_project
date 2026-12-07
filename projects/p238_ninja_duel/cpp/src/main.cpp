#include "app.hpp"
#include <iostream>

namespace duel {

std::string handle_init(Store &st, History &hist, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARGS";
    }
    long long count = 0;
    if (!parse_int(args[0], &count)) {
        return "ERR ARGS";
    }
    if (count < 1 || count > MAX_DUELS) {
        return "ERR RANGE";
    }
    init_duels(st, (int)count);
    history_clear(hist);
    return "OK INIT " + std::to_string(count);
}

std::string dispatch(Store &st, History &hist, const std::string &cmd,
                     const std::vector<std::string> &args) {
    if (cmd == "INIT") {
        return handle_init(st, hist, args);
    }
    if (cmd == "SPAWN") {
        return do_spawn(st, hist, args);
    }
    if (cmd == "MOVE") {
        return do_move(st, hist, args);
    }
    if (cmd == "STRIKE") {
        return do_strike(st, hist, args);
    }
    if (cmd == "UNDO") {
        if (!args.empty()) {
            return "ERR ARGS";
        }
        return handle_undo(st, hist);
    }
    if (cmd == "STATE") {
        return handle_state(st, args);
    }
    if (cmd == "TOP") {
        return handle_top(st, args);
    }
    if (cmd == "STATS") {
        if (!args.empty()) {
            return "ERR ARGS";
        }
        return handle_stats(st, hist);
    }
    if (cmd == "RESET") {
        if (!args.empty()) {
            return "ERR ARGS";
        }
        return do_reset(st, hist);
    }
    return "ERR CMD";
}

static void run_stream() {
    Store st;
    st.duels = 0;
    st.seq = 1;
    st.strikes = 0;
    st.dmg_sum = 0;
    History hist;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> toks = tokenize(line);
        if (toks.empty()) {
            continue;
        }
        std::string cmd = upper_cmd(toks[0]);
        if (cmd == "QUIT") {
            break;
        }
        std::vector<std::string> args(toks.begin() + 1, toks.end());
        std::string out = dispatch(st, hist, cmd, args);
        std::cout << out << "\n";
    }
}

}

int main(void) {
    duel::run_stream();
    return 0;
}
