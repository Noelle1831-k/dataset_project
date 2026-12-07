#include "app.hpp"

static vector<string> handle_add(Store &st, const vector<string> &args) {
    require_args(args, 7);
    string rid = parse_id(args[0]);
    string name = parse_name(args[1]);
    string mode = parse_mode(args[2]);
    int start = parse_int(args[3], 0, START_MAX);
    int end = parse_int(args[4], 0, START_MAX);
    int dist = parse_int(args[5], 1, DIST_MAX);
    int cost = parse_int(args[6], 0, COST_MAX);
    return add_leg(st, rid, name, mode, start, end, dist, cost);
}

static vector<string> handle_update(Store &st, const vector<string> &args) {
    require_args(args, 3);
    string rid = parse_id(args[0]);
    string field = parse_field(args[1]);
    return update_leg(st, rid, field, args[2]);
}

static vector<string> handle_get(Store &st, const vector<string> &args) {
    require_args(args, 1);
    string rid = parse_id(args[0]);
    return get_route(st, rid);
}

static vector<string> handle_list(Store &st, const vector<string> &args) {
    require_args(args, 2);
    bool wild_mode = false;
    string mode = "";
    if (args[0] != "*") {
        mode = parse_mode(args[0]);
    } else {
        wild_mode = true;
    }
    bool wild_cost = false;
    int max_cost = parse_optional_int(args[1], 0, COST_MAX, wild_cost);
    return list_routes(st, mode, !wild_mode, max_cost, !wild_cost);
}

static vector<string> handle_rank(Store &st, const vector<string> &args) {
    require_args(args, 2);
    int k = parse_int(args[0], 1, K_MAX);
    string key = parse_key(args[1]);
    return rank_routes(st, k, key);
}

static vector<string> handle_plan(Store &st, const vector<string> &args) {
    require_args(args, 2);
    int win_start = parse_int(args[0], 0, START_MAX);
    int win_end = parse_int(args[1], 0, START_MAX);
    if (win_end < win_start) {
        throw AppError("ARG");
    }
    return plan_trip(st, win_start, win_end);
}

vector<string> dispatch(Store &st, const string &cmd, const vector<string> &args) {
    if (cmd == "ADD") {
        return handle_add(st, args);
    }
    if (cmd == "UPDATE") {
        return handle_update(st, args);
    }
    if (cmd == "DEL") {
        require_args(args, 1);
        string rid = parse_id(args[0]);
        return delete_leg(st, rid);
    }
    if (cmd == "UNDO") {
        require_args(args, 0);
        return undo_last(st);
    }
    if (cmd == "GET") {
        return handle_get(st, args);
    }
    if (cmd == "LIST") {
        return handle_list(st, args);
    }
    if (cmd == "RANK") {
        return handle_rank(st, args);
    }
    if (cmd == "PLAN") {
        return handle_plan(st, args);
    }
    if (cmd == "STATS") {
        require_args(args, 0);
        return stats(st);
    }
    throw AppError("SYNTAX");
}

static string upper_copy(const string &text) {
    string up = text;
    for (std::size_t i = 0; i < up.size(); i += 1) {
        if (up[i] >= 'a' && up[i] <= 'z') {
            up[i] = static_cast<char>(up[i] - 'a' + 'A');
        }
    }
    return up;
}

int main(void) {
    std::ios::sync_with_stdio(false);
    Store st;
    string raw;
    while (std::getline(std::cin, raw)) {
        vector<string> tokens = tokenize(raw);
        if (tokens.empty()) {
            continue;
        }
        string cmd = upper_copy(tokens[0]);
        if (cmd == "QUIT") {
            break;
        }
        vector<string> args(tokens.begin() + 1, tokens.end());
        vector<string> lines;
        try {
            lines = dispatch(st, cmd, args);
        } catch (const AppError &err) {
            lines.push_back("ERR " + err.code);
        }
        for (std::size_t i = 0; i < lines.size(); i += 1) {
            std::cout << lines[i] << "\n";
        }
    }
    std::cout.flush();
    return 0;
}
