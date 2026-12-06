#include "app.hpp"

static std::vector<std::string> handleList(const TaskStore &store, const std::vector<std::string> &args) {
    std::vector<std::string> out;
    if (args.size() != 2) {
        out.push_back("ERR ARG");
        return out;
    }
    int start = 0;
    int end = 0;
    if (!parseIntStrict(args[0], start) || !parseIntStrict(args[1], end)) {
        out.push_back("ERR PARSE");
        return out;
    }
    if (!checkWindow(start, end)) {
        out.push_back("ERR RANGE");
        return out;
    }
    std::vector<Task> rows = listWindow(store, start, end);
    char head[64];
    std::snprintf(head, sizeof(head), "LIST %d", static_cast<int>(rows.size()));
    out.push_back(std::string(head));
    for (size_t i = 0; i < rows.size(); i += 1) {
        out.push_back("TASK " + rows[i].id + " " + rows[i].title + " " +
                      std::to_string(rows[i].priority) + " " + std::to_string(rows[i].start) +
                      " " + std::to_string(endOf(rows[i])));
    }
    return out;
}

static std::vector<std::string> handleRank(const TaskStore &store, const std::vector<std::string> &args) {
    std::vector<std::string> out;
    if (args.size() != 1) {
        out.push_back("ERR ARG");
        return out;
    }
    int k = 0;
    if (!parseIntStrict(args[0], k)) {
        out.push_back("ERR PARSE");
        return out;
    }
    if (k < 1 || k > 1000) {
        out.push_back("ERR RANGE");
        return out;
    }
    std::vector<Task> rows = rankTopk(store, k);
    char head[64];
    std::snprintf(head, sizeof(head), "RANK %d", static_cast<int>(rows.size()));
    out.push_back(std::string(head));
    for (size_t i = 0; i < rows.size(); i += 1) {
        out.push_back("TOP " + std::to_string(static_cast<int>(i) + 1) + " " + rows[i].id +
                      " " + std::to_string(taskScore(rows[i])));
    }
    return out;
}

static std::vector<std::string> handlePlan(const TaskStore &store, const std::vector<std::string> &args) {
    std::vector<std::string> out;
    if (args.size() != 2) {
        out.push_back("ERR ARG");
        return out;
    }
    int start = 0;
    int end = 0;
    if (!parseIntStrict(args[0], start) || !parseIntStrict(args[1], end)) {
        out.push_back("ERR PARSE");
        return out;
    }
    if (!checkWindow(start, end)) {
        out.push_back("ERR RANGE");
        return out;
    }
    PlanResult result = planWindow(store, start, end);
    std::string ids;
    for (size_t i = 0; i < result.chosen.size(); i += 1) {
        if (i > 0) {
            ids += ",";
        }
        ids += result.chosen[i].id;
    }
    out.push_back("PLAN " + std::to_string(result.total) + " " +
                  std::to_string(static_cast<int>(result.chosen.size())) + " " + ids);
    return out;
}

static std::vector<std::string> dispatchCmd(TaskStore &store, HistoryStack &hist,
                                            const std::string &cmd, const std::vector<std::string> &args) {
    if (cmd == "ADD") {
        return doAdd(store, hist, args);
    }
    if (cmd == "UPDATE") {
        return doUpdate(store, hist, args);
    }
    if (cmd == "DEL") {
        return doDelete(store, hist, args);
    }
    if (cmd == "UNDO") {
        return doUndo(store, hist);
    }
    if (cmd == "LIST") {
        return handleList(store, args);
    }
    if (cmd == "RANK") {
        return handleRank(store, args);
    }
    if (cmd == "CONFLICT") {
        std::vector<std::pair<std::string, std::string> > pairs = conflictPairs(store);
        std::vector<std::string> out;
        out.push_back("CONFLICT " + std::to_string(static_cast<int>(pairs.size())));
        for (size_t i = 0; i < pairs.size(); i += 1) {
            out.push_back("PAIR " + pairs[i].first + " " + pairs[i].second);
        }
        return out;
    }
    if (cmd == "STATS") {
        return statsLine(store);
    }
    if (cmd == "PLAN") {
        return handlePlan(store, args);
    }
    std::vector<std::string> out;
    out.push_back("ERR CMD");
    return out;
}

std::vector<std::string> runEngine(const std::string &text) {
    TaskStore store;
    HistoryStack hist;
    std::vector<std::string> out;
    size_t pos = 0;
    while (pos <= text.size()) {
        size_t nl = text.find('\n', pos);
        std::string raw;
        if (nl == std::string::npos) {
            raw = text.substr(pos);
            pos = text.size() + 1;
        } else {
            raw = text.substr(pos, nl - pos);
            pos = nl + 1;
        }
        std::vector<std::string> toks;
        std::string cmd = tokenizeLine(raw, toks);
        if (toks.empty()) {
            if (pos > text.size()) {
                break;
            }
            continue;
        }
        if (toks[0] == "QUIT") {
            break;
        }
        std::vector<std::string> args(toks.begin() + 1, toks.end());
        std::vector<std::string> produced = dispatchCmd(store, hist, toks[0], args);
        for (size_t i = 0; i < produced.size(); i += 1) {
            out.push_back(produced[i]);
        }
        if (pos > text.size()) {
            break;
        }
    }
    return out;
}

int main(void) {
    std::string text;
    std::string line;
    while (std::getline(std::cin, line)) {
        text += line;
        text += "\n";
    }
    std::vector<std::string> out = runEngine(text);
    for (size_t i = 0; i < out.size(); i += 1) {
        std::cout << out[i] << "\n";
    }
    return 0;
}
