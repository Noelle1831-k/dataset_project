#include "app.hpp"

int rankCompare(const Condition &a, const Condition &b) {
    if (a.severity != b.severity) {
        if (a.severity > b.severity) {
            return -1;
        }
        return 1;
    }
    if (a.duration != b.duration) {
        if (a.duration > b.duration) {
            return -1;
        }
        return 1;
    }
    if (a.id < b.id) {
        return -1;
    }
    if (a.id > b.id) {
        return 1;
    }
    return 0;
}

Result handleRank(Store &store, History &history, const std::vector<std::string> &tokens) {
    (void)history;
    if (tokens.size() < 2 || tokens.size() > 3) {
        return makeErr("ARGS");
    }
    int k = 0;
    if (!parseStrictInt(tokens[1], 1, 1000, k)) {
        return makeErr("RANGE");
    }
    std::string mode = "ALL";
    if (tokens.size() == 3) {
        bool valid = false;
        mode = parseFilter(tokens[2], valid);
        if (!valid) {
            return makeErr("FILTER");
        }
    }
    std::vector<Condition *> rows = storeSelected(store, mode);
    std::sort(rows.begin(), rows.end(), [](Condition *a, Condition *b) {
        return rankCompare(*a, *b) < 0;
    });
    std::vector<std::string> lines;
    int emitted = 0;
    for (size_t i = 0; i < rows.size(); ++i) {
        if (emitted >= k) {
            break;
        }
        emitted += 1;
        const Condition &cond = *rows[i];
        std::string row = std::to_string(emitted);
        row += " " + std::to_string(cond.id);
        row += " " + cond.name;
        row += " " + std::to_string(cond.severity);
        row += " " + std::to_string(cond.duration);
        lines.push_back(row);
    }
    lines.push_back("COUNT " + std::to_string(emitted));
    return makeOk(lines);
}

Condition *bestCondition(std::vector<Condition *> &rows) {
    Condition *best = NULL;
    for (size_t i = 0; i < rows.size(); ++i) {
        Condition *cond = rows[i];
        if (best == NULL) {
            best = cond;
            continue;
        }
        if (rankCompare(*cond, *best) < 0) {
            best = cond;
        }
    }
    return best;
}
