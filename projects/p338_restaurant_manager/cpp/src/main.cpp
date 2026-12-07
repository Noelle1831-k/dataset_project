#include "app.hpp"

#include <iostream>

struct Session {
    State state{};
    History hist;
    bool ready;
};

typedef std::string (*Handler)(State &, const std::vector<std::string> &);

std::string handle_init(Session &session, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return "ERR SYNTAX";
    }
    int cash = 0;
    int stock = 0;
    if (!parse_int(args[0], cash) || !parse_int(args[1], stock)) {
        return "ERR SYNTAX";
    }
    if (cash < 0 || cash > 1000000000 || stock < 0 || stock > 1000000) {
        return "ERR ARG";
    }
    session.state = new_state(cash, stock);
    session.hist.snaps.clear();
    session.ready = true;
    return "OK INIT " + std::to_string(cash) + " " + std::to_string(stock);
}

std::string apply(Session &session, Handler handler, const std::vector<std::string> &args) {
    record(session.state, session.hist);
    std::string result = handler(session.state, args);
    if (result.rfind("ERR", 0) == 0) {
        drop(session.hist);
    }
    return result;
}

std::string dispatch(Session &session, const std::vector<std::string> &tokens) {
    const std::string &cmd = tokens[0];
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (cmd == "INIT") {
        return handle_init(session, args);
    }
    if (!session.ready) {
        return "ERR NO_INIT";
    }
    if (cmd == "UNDO") {
        if (args.empty()) {
            return undo_steps(session.state, session.hist, 1);
        }
        if (args.size() != 1) {
            return "ERR SYNTAX";
        }
        int steps = 0;
        if (!parse_int(args[0], steps)) {
            return "ERR SYNTAX";
        }
        if (steps < 1 || steps > MAX_HISTORY) {
            return "ERR ARG";
        }
        return undo_steps(session.state, session.hist, steps);
    }
    if (cmd == "STEP") {
        record(session.state, session.hist);
        std::string result = close_tick(session.state);
        if (result.rfind("ERR", 0) == 0) {
            drop(session.hist);
        }
        return result;
    }
    if (cmd == "RANK") {
        if (args.size() != 1) {
            return "ERR SYNTAX";
        }
        int k = 0;
        if (!parse_int(args[0], k)) {
            return "ERR SYNTAX";
        }
        if (k < 1 || k > MAX_DISHES) {
            return "ERR ARG";
        }
        return rank_dishes(session.state, k);
    }
    if (cmd == "STATS") {
        if (!args.empty()) {
            return "ERR SYNTAX";
        }
        return build_stats(session.state, depth(session.hist));
    }
    if (cmd == "BUY") {
        return apply(session, buy, args);
    }
    if (cmd == "DISH") {
        return apply(session, add_dish, args);
    }
    if (cmd == "STAFF") {
        return apply(session, add_staff, args);
    }
    if (cmd == "SERVE") {
        return apply(session, serve, args);
    }
    if (cmd == "DROP") {
        return apply(session, drop_dish, args);
    }
    return "ERR SYNTAX";
}

int main(void) {
    Session session{};
    session.ready = false;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        std::cout << dispatch(session, tokens) << "\n";
    }
    return 0;
}
