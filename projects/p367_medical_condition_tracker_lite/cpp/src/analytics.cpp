#include "app.hpp"

Result handleStats(Store &store, History &history, const std::vector<std::string> &tokens) {
    (void)history;
    if (tokens.size() > 2) {
        return makeErr("ARGS");
    }
    std::string mode = "ALL";
    if (tokens.size() == 2) {
        bool valid = false;
        mode = parseFilter(tokens[1], valid);
        if (!valid) {
            return makeErr("FILTER");
        }
    }
    std::vector<Condition *> rows = storeSelected(store, mode);
    std::vector<std::string> lines;
    if (rows.empty()) {
        lines.push_back("TOTAL 0");
        lines.push_back("ACTIVE 0");
        lines.push_back("RESOLVED 0");
        lines.push_back("LOGS 0");
        lines.push_back("SEV_SUM 0");
        lines.push_back("SEV_MAX 0");
        lines.push_back("SEV_MIN 0");
        lines.push_back("SEV_MEAN 0");
        lines.push_back("DUR_SUM 0");
        lines.push_back("DUR_MEAN 0");
        lines.push_back("TOP - -");
        return makeOk(lines);
    }
    int total = static_cast<int>(rows.size());
    int active = 0;
    int resolved = 0;
    int logs = 0;
    int sevSum = 0;
    int sevMax = 0;
    int sevMin = 10;
    int durSum = 0;
    for (size_t i = 0; i < rows.size(); ++i) {
        Condition &cond = *rows[i];
        if (cond.status == "ACTIVE") {
            active += 1;
        } else {
            resolved += 1;
        }
        logs += static_cast<int>(cond.logs.size());
        sevSum += cond.severity;
        durSum += cond.duration;
        if (cond.severity > sevMax) {
            sevMax = cond.severity;
        }
        if (cond.severity < sevMin) {
            sevMin = cond.severity;
        }
    }
    int sevMean = sevSum / total;
    int durMean = durSum / total;
    Condition *top = bestCondition(rows);
    lines.push_back("TOTAL " + std::to_string(total));
    lines.push_back("ACTIVE " + std::to_string(active));
    lines.push_back("RESOLVED " + std::to_string(resolved));
    lines.push_back("LOGS " + std::to_string(logs));
    lines.push_back("SEV_SUM " + std::to_string(sevSum));
    lines.push_back("SEV_MAX " + std::to_string(sevMax));
    lines.push_back("SEV_MIN " + std::to_string(sevMin));
    lines.push_back("SEV_MEAN " + std::to_string(sevMean));
    lines.push_back("DUR_SUM " + std::to_string(durSum));
    lines.push_back("DUR_MEAN " + std::to_string(durMean));
    lines.push_back("TOP " + std::to_string(top->id) + " " + top->name);
    return makeOk(lines);
}
