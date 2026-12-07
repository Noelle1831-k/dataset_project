#include "app.hpp"

#include <iostream>

static std::string resolve_field(const std::string &token) {
    if (token == "score") {
        return "score";
    }
    return normalize_field(token);
}

static std::vector<std::string> cmd_list(const Store &store, const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (args.empty() || args.size() > 2) {
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    int min_score = 0;
    if (!parse_bounded(args[0], 0, SCORE_SPAN, min_score)) {
        lines.push_back("ERR BAD_ARG");
        return lines;
    }
    int limit = MAX_MODULES;
    if (args.size() == 2) {
        if (!parse_bounded(args[1], 1, MAX_MODULES, limit)) {
            lines.push_back("ERR BAD_ARG");
            return lines;
        }
    }
    std::vector<const Item *> chosen = filter_by_score(store_all(store), min_score);
    chosen = rank_items(chosen, limit);
    lines.push_back("LIST " + std::to_string(chosen.size()));
    for (std::size_t index = 0; index < chosen.size(); index += 1) {
        lines.push_back(format_mod(*chosen[index]));
    }
    return lines;
}

static std::vector<std::string> cmd_rank(const Store &store, const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (args.size() != 1) {
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    int limit = 0;
    if (!parse_bounded(args[0], 1, MAX_MODULES, limit)) {
        lines.push_back("ERR BAD_ARG");
        return lines;
    }
    std::vector<const Item *> chosen = rank_items(store_all(store), limit);
    lines.push_back("RANK " + std::to_string(chosen.size()));
    for (std::size_t index = 0; index < chosen.size(); index += 1) {
        int position = static_cast<int>(index) + 1;
        lines.push_back(rank_line(position, *chosen[index]));
    }
    return lines;
}

static std::vector<std::string> cmd_stats(const Store &store, const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (args.size() != 1) {
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    std::string field = resolve_field(args[0]);
    if (field.empty() || !numeric_field(field)) {
        lines.push_back("ERR BAD_ARG");
        return lines;
    }
    lines.push_back(format_stats(field, store_all(store)));
    return lines;
}

static std::vector<std::string> cmd_scan(const Store &store, const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (args.size() != 3) {
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    std::string field = resolve_field(args[0]);
    if (field.empty() || !numeric_field(field)) {
        lines.push_back("ERR BAD_ARG");
        return lines;
    }
    int low = 0;
    int high = 0;
    if (!parse_bounded(args[1], 0, SCORE_SPAN, low)) {
        lines.push_back("ERR BAD_ARG");
        return lines;
    }
    if (!parse_bounded(args[2], 0, SCORE_SPAN, high)) {
        lines.push_back("ERR BAD_ARG");
        return lines;
    }
    if (low > high) {
        lines.push_back("ERR BAD_ARG");
        return lines;
    }
    std::vector<const Item *> hits = scan_range(store_all(store), field, low, high);
    lines.push_back("SCAN " + std::to_string(hits.size()));
    for (std::size_t index = 0; index < hits.size(); index += 1) {
        lines.push_back(format_mod(*hits[index]));
    }
    return lines;
}

static std::vector<std::string> cmd_recommend(const Store &store, const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (args.size() != 1) {
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    if (!valid_ident(args[0])) {
        lines.push_back("ERR BAD_ARG");
        return lines;
    }
    const Item *item = store_get(store, args[0]);
    if (item == NULL) {
        lines.push_back("ERR NO_ENTITY");
        return lines;
    }
    std::vector<std::pair<std::string, int> > tips = recommendations(*item);
    lines.push_back("RECOMMEND " + args[0] + " " + std::to_string(tips.size()));
    for (std::size_t index = 0; index < tips.size(); index += 1) {
        lines.push_back("- " + tips[index].first + " gain=" + std::to_string(tips[index].second));
    }
    return lines;
}

static std::vector<std::string> dispatch(Store &store, Mutator &mutator,
                                         const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    std::string cmd = upper_copy(tokens[0]);
    std::vector<std::string> args;
    for (std::size_t index = 1; index < tokens.size(); index += 1) {
        args.push_back(tokens[index]);
    }
    if (cmd == "ADD") {
        out.push_back(do_add(mutator, args));
    } else if (cmd == "UPDATE") {
        out.push_back(do_update(mutator, args));
    } else if (cmd == "DEL" || cmd == "REMOVE") {
        out.push_back(do_delete(mutator, args));
    } else if (cmd == "UNDO") {
        out.push_back(do_undo(mutator, args));
    } else if (cmd == "SHOW") {
        if (args.size() != 1) {
            out.push_back("ERR SYNTAX");
        } else {
            const Item *item = store_get(store, args[0]);
            if (item == NULL) {
                out.push_back("ERR NO_ENTITY");
            } else {
                out.push_back(format_mod(*item));
            }
        }
    } else if (cmd == "LIST") {
        return cmd_list(store, args);
    } else if (cmd == "RANK") {
        return cmd_rank(store, args);
    } else if (cmd == "STATS") {
        return cmd_stats(store, args);
    } else if (cmd == "SCAN") {
        return cmd_scan(store, args);
    } else if (cmd == "RECOMMEND") {
        return cmd_recommend(store, args);
    } else if (cmd == "REPORT") {
        if (args.empty()) {
            out.push_back(format_report(store_all(store)));
        } else {
            out.push_back("ERR SYNTAX");
        }
    } else {
        out.push_back("ERR SYNTAX");
    }
    return out;
}

int main() {
    Store store;
    History history;
    Mutator mutator;
    mutator.store = &store;
    mutator.history = &history;
    std::string line;
    while (std::getline(std::cin, line)) {
        if (is_blank(line)) {
            continue;
        }
        std::vector<std::string> tokens = split_fields(line);
        if (tokens.empty()) {
            continue;
        }
        if (upper_copy(tokens[0]) == "QUIT") {
            break;
        }
        std::vector<std::string> out = dispatch(store, mutator, tokens);
        for (std::size_t index = 0; index < out.size(); index += 1) {
            std::cout << out[index] << "\n";
        }
    }
    return 0;
}
