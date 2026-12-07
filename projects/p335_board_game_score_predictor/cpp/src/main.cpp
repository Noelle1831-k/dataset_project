#include "app.hpp"

static DispatchResult one_line(const std::string &line) {
    DispatchResult result;
    result.lines.push_back(line);
    result.stop = false;
    return result;
}

static DispatchResult do_init(const std::vector<std::string> &tokens, Store &store,
                              History &history) {
    if (tokens.size() != 2) {
        return one_line("ERR BAD_ARGS");
    }
    int capacity = 0;
    if (!parse_int(tokens[1], 1, 1000, capacity)) {
        return one_line("ERR BAD_NUM");
    }
    reset_store(store, capacity);
    clear_history(history);
    return one_line("OK INIT " + std::to_string(capacity));
}

static DispatchResult do_add(const std::vector<std::string> &tokens, Store &store,
                             History &history) {
    if (tokens.size() != 7) {
        return one_line("ERR BAD_ARGS");
    }
    int pid = 0;
    int skill = 0;
    int form = 0;
    int exp = 0;
    if (!parse_id(tokens[1], pid)) {
        return one_line("ERR BAD_NUM");
    }
    if (!parse_int(tokens[3], 0, 1000, skill)) {
        return one_line("ERR BAD_NUM");
    }
    if (!parse_int(tokens[4], 0, 1000, form)) {
        return one_line("ERR BAD_NUM");
    }
    if (!parse_int(tokens[5], 0, 1000, exp)) {
        return one_line("ERR BAD_NUM");
    }
    std::string name;
    if (!parse_name(tokens[2], name)) {
        return one_line("ERR BAD_NAME");
    }
    if (!is_strategy(tokens[6])) {
        return one_line("ERR BAD_TYPE");
    }
    MutationResult added = add_player(store, pid, name, skill, form, exp, tokens[6]);
    if (!added.ok) {
        return one_line("ERR " + added.code);
    }
    push_add(history, pid);
    return one_line("OK ADD " + std::to_string(pid) + " " + added.player.name);
}

static DispatchResult do_record(const std::vector<std::string> &tokens, Store &store,
                                History &history) {
    if (tokens.size() != 4) {
        return one_line("ERR BAD_ARGS");
    }
    int pid = 0;
    int actual = 0;
    if (!parse_id(tokens[1], pid)) {
        return one_line("ERR BAD_NUM");
    }
    if (!parse_int(tokens[3], 0, 1000, actual)) {
        return one_line("ERR BAD_NUM");
    }
    if (!is_game_type(tokens[2])) {
        return one_line("ERR BAD_TYPE");
    }
    Player *current = find_player(store, pid);
    Player before = make_player(0, "", 0, 0, 0, "");
    if (current != nullptr) {
        before = snapshot_player(*current);
    }
    RecordResult result = record_result(store, pid, tokens[2], actual);
    if (!result.ok) {
        return one_line("ERR " + result.code);
    }
    push_record(history, pid, before);
    std::string line = "OK RECORD " + std::to_string(pid);
    line += " " + std::to_string(actual);
    line += " " + std::to_string(result.games);
    line += " bias=" + std::to_string(result.bias);
    return one_line(line);
}

static DispatchResult do_predict(const std::vector<std::string> &tokens, Store &store) {
    if (tokens.size() < 4) {
        return one_line("ERR BAD_ARGS");
    }
    if (!is_game_type(tokens[1])) {
        return one_line("ERR BAD_TYPE");
    }
    int count = 0;
    if (!parse_int(tokens[2], 1, 1000, count)) {
        return one_line("ERR BAD_NUM");
    }
    if (static_cast<int>(tokens.size()) - 3 != count) {
        return one_line("ERR BAD_ARGS");
    }
    std::vector<int> ids;
    for (size_t index = 3; index < tokens.size(); ++index) {
        int pid = 0;
        if (!parse_id(tokens[index], pid)) {
            return one_line("ERR BAD_NUM");
        }
        ids.push_back(pid);
    }
    if (duplicate_selection(ids)) {
        return one_line("ERR BAD_ARGS");
    }
    std::vector<Player> players;
    for (size_t index = 0; index < ids.size(); ++index) {
        Player *player = find_player(store, ids[index]);
        if (player == nullptr) {
            return one_line("ERR NO_PLAYER");
        }
        players.push_back(*player);
    }
    DispatchResult result;
    result.lines = render_ranking(rank_players(players, tokens[1], count), tokens[1]);
    result.stop = false;
    return result;
}

static DispatchResult do_find(const std::vector<std::string> &tokens, Store &store) {
    if (tokens.size() != 3) {
        return one_line("ERR BAD_ARGS");
    }
    int low = 0;
    int high = 0;
    if (!parse_int(tokens[1], 0, 1000, low)) {
        return one_line("ERR BAD_NUM");
    }
    if (!parse_int(tokens[2], 0, 1000, high)) {
        return one_line("ERR BAD_NUM");
    }
    if (low > high) {
        return one_line("ERR BAD_NUM");
    }
    DispatchResult result;
    result.lines = render_matches(find_players(store, low, high));
    result.stop = false;
    return result;
}

DispatchResult dispatch_command(const std::vector<std::string> &tokens, Store &store,
                                History &history) {
    const std::string &cmd = tokens[0];
    if (cmd == "QUIT") {
        DispatchResult result;
        result.stop = true;
        return result;
    }
    if (cmd == "INIT") {
        return do_init(tokens, store, history);
    }
    if (!store.initialized) {
        return one_line("ERR NO_INIT");
    }
    if (cmd == "ADD") {
        return do_add(tokens, store, history);
    } else if (cmd == "RECORD") {
        return do_record(tokens, store, history);
    } else if (cmd == "PREDICT") {
        return do_predict(tokens, store);
    } else if (cmd == "FIND") {
        return do_find(tokens, store);
    } else if (cmd == "STATS") {
        if (tokens.size() != 1) {
            return one_line("ERR BAD_ARGS");
        }
        return one_line(stats_line(store));
    } else if (cmd == "UNDO") {
        if (tokens.size() != 1) {
            return one_line("ERR BAD_ARGS");
        }
        UndoResult result = perform_undo(store, history);
        if (!result.ok) {
            return one_line("ERR " + result.kind);
        }
        return one_line("OK UNDO " + result.kind + " " + std::to_string(result.pid));
    }
    return one_line("ERR UNKNOWN_CMD");
}

int run(std::istream &stream) {
    Store store = new_store();
    History history = new_history();
    std::string line;
    while (std::getline(stream, line)) {
        std::vector<std::string> tokens = split_tokens(line);
        if (tokens.empty()) {
            continue;
        }
        DispatchResult result = dispatch_command(tokens, store, history);
        for (size_t index = 0; index < result.lines.size(); ++index) {
            std::cout << result.lines[index] << "\n";
        }
        if (result.stop) {
            break;
        }
    }
    return 0;
}

int main() {
    return run(std::cin);
}
