#include "app.hpp"

std::string handle_range(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return "ERR ARGS";
    }
    long long lo = 0;
    IntCheck check = classify_int(args[0], 0, SCORE_MAX, &lo);
    if (check == IntCheck::Bad) {
        return "ERR ARGS";
    }
    if (check == IntCheck::Range) {
        return "ERR RANGE";
    }
    long long hi = 0;
    check = classify_int(args[1], 0, SCORE_MAX, &hi);
    if (check == IntCheck::Bad) {
        return "ERR ARGS";
    }
    if (check == IntCheck::Range) {
        return "ERR RANGE";
    }
    if (lo > hi) {
        return "ERR RANGE";
    }
    std::vector<Item *> rows = range_scan(store, lo, hi);
    std::string out = "RANGE " + std::to_string(match_count(rows));
    for (std::size_t idx = 0; idx < rows.size(); idx += 1) {
        out += "\nITEM " + rows[idx]->id + " " + std::to_string(rows[idx]->score);
    }
    out += "\nEND";
    return out;
}

std::string handle_topn(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARGS";
    }
    long long k = 0;
    IntCheck check = parse_topk(args[0], &k);
    if (check == IntCheck::Bad) {
        return "ERR ARGS";
    }
    if (check == IntCheck::Range) {
        return "ERR RANGE";
    }
    std::vector<Item *> rows = top_rows(store, k);
    std::vector<long long> ranks = dense_rank(rows, trend_of);
    std::string out = "";
    for (std::size_t idx = 0; idx < rows.size(); idx += 1) {
        if (idx > 0) {
            out += "\n";
        }
        Item *item = rows[idx];
        out += "TOP " + std::to_string(ranks[idx]) + " " + item->id;
        out += " " + std::to_string(trend_of(item));
    }
    if (!out.empty()) {
        out += "\n";
    }
    out += "END " + std::to_string(match_count(rows));
    return out;
}

std::string handle_cat(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARGS";
    }
    if (!valid_category(args[0])) {
        return "ERR CAT";
    }
    return category_report(store, args[0]);
}

std::string handle_command(Store &store, History &hist, const std::vector<std::string> &tokens) {
    std::string cmd = tokens[0];
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (cmd == "ADD") {
        return do_add(store, hist, args);
    } else if (cmd == "UPD") {
        return do_update(store, hist, args);
    } else if (cmd == "VIEW") {
        return do_view(store, hist, args);
    } else if (cmd == "DEL") {
        return do_delete(store, hist, args);
    } else if (cmd == "UNDO") {
        if (!args.empty()) {
            return "ERR ARGS";
        }
        return undo_cmd(store, hist);
    } else if (cmd == "TOPN") {
        return handle_topn(store, args);
    } else if (cmd == "CAT") {
        return handle_cat(store, args);
    } else if (cmd == "RANGE") {
        return handle_range(store, args);
    } else if (cmd == "STATS") {
        if (!args.empty()) {
            return "ERR ARGS";
        }
        return global_report(store);
    }
    return "ERR CMD";
}

int run_stream() {
    Store store = new_store();
    History hist;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens;
        if (!tokenize(line, tokens)) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            if (tokens.size() > 1) {
                std::cout << "ERR ARGS\n";
                continue;
            }
            std::cout << "BYE\n";
            return 0;
        }
        std::cout << handle_command(store, hist, tokens) << "\n";
    }
    return 0;
}

int main(void) {
    return run_stream();
}
