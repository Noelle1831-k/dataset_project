#include "app.hpp"

static std::vector<std::string> handle_init(Kingdom &k, const std::vector<std::string> &parts) {
    if (parts.size() != 4) {
        return std::vector<std::string>{"ERR SYNTAX"};
    }
    int gold = 0;
    int food = 0;
    int wood = 0;
    if (!parse_int(parts[1], 0, 1000000, gold)) {
        return std::vector<std::string>{"ERR ARG"};
    }
    if (!parse_int(parts[2], 0, 1000000, food)) {
        return std::vector<std::string>{"ERR ARG"};
    }
    if (!parse_int(parts[3], 0, 1000000, wood)) {
        return std::vector<std::string>{"ERR ARG"};
    }
    kingdom_reset(k, gold, food, wood);
    std::string line = "OK INIT gold=" + std::to_string(k.gold);
    line += " food=" + std::to_string(k.food);
    line += " wood=" + std::to_string(k.wood);
    line += " tick=" + std::to_string(k.tick);
    return std::vector<std::string>{line};
}

static std::vector<std::string> handle_build(Kingdom &k, History &h, const std::vector<std::string> &parts) {
    if (parts.size() != 3) {
        return std::vector<std::string>{"ERR SYNTAX"};
    }
    int kind = build_index(lower_token(parts[1]));
    if (kind < 0) {
        return std::vector<std::string>{"ERR ARG"};
    }
    int count = 0;
    if (!parse_int(parts[2], 1, 20, count)) {
        return std::vector<std::string>{"ERR ARG"};
    }
    return mutations_build(k, h, kind, count);
}

static std::vector<std::string> handle_train(Kingdom &k, History &h, const std::vector<std::string> &parts) {
    if (parts.size() != 3) {
        return std::vector<std::string>{"ERR SYNTAX"};
    }
    int unit = unit_index(lower_token(parts[1]));
    if (unit < 0) {
        return std::vector<std::string>{"ERR ARG"};
    }
    int count = 0;
    if (!parse_int(parts[2], 1, 50, count)) {
        return std::vector<std::string>{"ERR ARG"};
    }
    return mutations_train(k, h, unit, count);
}

static std::vector<std::string> handle_tick(Kingdom &k, History &h, const std::vector<std::string> &parts) {
    if (parts.size() != 2) {
        return std::vector<std::string>{"ERR SYNTAX"};
    }
    int ticks = 0;
    if (!parse_int(parts[1], 1, 500, ticks)) {
        return std::vector<std::string>{"ERR ARG"};
    }
    return mutations_tick(k, h, ticks);
}

static std::vector<std::string> handle_raid(Kingdom &k, History &h, const std::vector<std::string> &parts) {
    if (parts.size() != 2) {
        return std::vector<std::string>{"ERR SYNTAX"};
    }
    int target_id = 0;
    if (!parse_int(parts[1], 1, TARGET_COUNT, target_id)) {
        return std::vector<std::string>{"ERR ARG"};
    }
    return mutations_raid(k, h, target_id);
}

static std::vector<std::string> handle_undo(Kingdom &k, History &h, const std::vector<std::string> &parts) {
    if (parts.size() > 2) {
        return std::vector<std::string>{"ERR SYNTAX"};
    }
    int steps = 1;
    if (parts.size() == 2) {
        if (!parse_int(parts[1], 1, 64, steps)) {
            return std::vector<std::string>{"ERR ARG"};
        }
    }
    int restored = history_undo(h, k, steps);
    if (restored == 0) {
        return std::vector<std::string>{"ERR HISTORY"};
    }
    std::string line = "OK UNDO steps=" + std::to_string(restored);
    line += " tick=" + std::to_string(k.tick);
    return std::vector<std::string>{line};
}

static std::vector<std::string> handle_rank(Kingdom &k, const std::vector<std::string> &parts) {
    if (parts.size() > 2) {
        return std::vector<std::string>{"ERR SYNTAX"};
    }
    int limit = 3;
    if (parts.size() == 2) {
        if (!parse_int(parts[1], 1, TARGET_COUNT, limit)) {
            return std::vector<std::string>{"ERR ARG"};
        }
    }
    return ranking_rank(k, limit);
}

static bool dispatch(Kingdom &k, History &h, const std::vector<std::string> &parts,
                     std::vector<std::string> &out) {
    std::string command = parse_command(parts[0]);
    if (command.empty()) {
        out = std::vector<std::string>{"ERR SYNTAX"};
        return true;
    }
    if (command == "QUIT") {
        if (parts.size() != 1) {
            out = std::vector<std::string>{"ERR SYNTAX"};
            return true;
        }
        return false;
    }
    if (command == "INIT") {
        out = handle_init(k, parts);
        return true;
    }
    if (!k.initialized) {
        out = std::vector<std::string>{"ERR STATE"};
        return true;
    }
    if (command == "BUILD") {
        out = handle_build(k, h, parts);
    } else if (command == "TRAIN") {
        out = handle_train(k, h, parts);
    } else if (command == "TICK") {
        out = handle_tick(k, h, parts);
    } else if (command == "RAID") {
        out = handle_raid(k, h, parts);
    } else if (command == "UNDO") {
        out = handle_undo(k, h, parts);
    } else if (command == "QUERY") {
        out = query_dispatch(k, parts);
    } else if (command == "RANK") {
        out = handle_rank(k, parts);
    } else {
        if (parts.size() != 1) {
            out = std::vector<std::string>{"ERR SYNTAX"};
        } else {
            out = analytics_stats(k);
        }
    }
    return true;
}

int main() {
    Kingdom kingdom;
    History undo_log;
    kingdom_init(kingdom);
    std::string raw;
    while (std::getline(std::cin, raw)) {
        std::string line = trim(raw);
        if (line.empty()) {
            continue;
        }
        std::vector<std::string> parts = tokenize(line);
        std::vector<std::string> out;
        bool keep_going = dispatch(kingdom, undo_log, parts, out);
        for (std::size_t index = 0; index < out.size(); index += 1) {
            std::cout << out[index] << "\n";
        }
        if (!keep_going) {
            break;
        }
    }
    return 0;
}
