#include "app.hpp"

std::string formatRow(const Condition &cond) {
    std::string row;
    row += std::to_string(cond.id);
    row += " " + cond.name;
    row += " " + std::to_string(cond.severity);
    row += " " + std::to_string(cond.duration);
    row += " " + cond.status;
    row += " " + std::to_string(cond.logs.size());
    return row;
}

Result handleList(Store &store, History &history, const std::vector<std::string> &tokens) {
    (void)history;
    if (tokens.size() > 2) {
        return makeErr("ARGS");
    }
    std::string mode = "ACTIVE";
    if (tokens.size() == 2) {
        bool valid = false;
        mode = parseFilter(tokens[1], valid);
        if (!valid) {
            return makeErr("ARGS");
        }
    }
    std::vector<Condition *> rows = storeSelected(store, mode);
    std::vector<std::string> lines;
    for (size_t i = 0; i < rows.size(); ++i) {
        lines.push_back(formatRow(*rows[i]));
    }
    lines.push_back("COUNT " + std::to_string(rows.size()));
    return makeOk(lines);
}

Result handleTrend(Store &store, History &history, const std::vector<std::string> &tokens) {
    (void)history;
    if (tokens.size() < 2 || tokens.size() > 3) {
        return makeErr("ARGS");
    }
    int cid = 0;
    if (!parsePositive(tokens[1], cid)) {
        return makeErr("ID");
    }
    Condition *cond = storeFind(store, cid);
    if (cond == NULL) {
        return makeErr("ID");
    }
    int window = 10;
    if (tokens.size() == 3) {
        if (!parseStrictInt(tokens[2], 1, 100, window)) {
            return makeErr("RANGE");
        }
    }
    size_t start = 0;
    if (static_cast<int>(cond->logs.size()) > window) {
        start = cond->logs.size() - static_cast<size_t>(window);
    }
    std::vector<int> series;
    size_t idx = start;
    while (idx < cond->logs.size()) {
        series.push_back(cond->logs[idx].severity);
        idx += 1;
    }
    std::vector<std::string> lines;
    int pos = 1;
    for (size_t i = 0; i < series.size(); ++i) {
        lines.push_back(std::to_string(pos) + " " + std::to_string(series[i]));
        pos += 1;
    }
    int delta = 0;
    std::string direction = "flat";
    if (!series.empty()) {
        delta = series[series.size() - 1] - series[0];
        if (delta > 0) {
            direction = "up";
        } else if (delta < 0) {
            direction = "down";
        }
    }
    lines.push_back("DELTA " + std::to_string(delta));
    lines.push_back("DIR " + direction);
    return makeOk(lines);
}
