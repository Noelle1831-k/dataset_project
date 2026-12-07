#include "app.hpp"

static const char *ERR_ARGS = "ERR ARGS";

static std::string upperWord(const std::string &word) {
    std::string out = word;
    for (std::size_t i = 0; i < out.size(); i += 1) {
        out[i] = (char)std::toupper((unsigned char)out[i]);
    }
    return out;
}

static std::vector<std::string> handleAdd(const std::vector<std::string> &tokens,
                                          Store &store, History &history) {
    if (tokens.size() != 6) {
        return {ERR_ARGS};
    }
    ParseResult id = parseId(tokens[1]);
    if (!id.code.empty()) {
        return {"ERR " + id.code};
    }
    if (!validAthlete(tokens[2])) {
        return {ERR_ARGS};
    }
    ParseResult sport = parseSport(tokens[3]);
    if (!sport.code.empty()) {
        return {"ERR " + sport.code};
    }
    ParseResult score = parseScore(tokens[4]);
    if (!score.code.empty()) {
        return {"ERR " + score.code};
    }
    ParseResult frames = parseFrames(tokens[5]);
    if (!frames.code.empty()) {
        return {"ERR " + frames.code};
    }
    return {addRecord(store, history, id.value, tokens[2], sportAt(sport.value),
                      score.value, frames.value)};
}

static std::vector<std::string> handleUpdate(const std::vector<std::string> &tokens,
                                             Store &store, History &history) {
    if (tokens.size() != 4) {
        return {ERR_ARGS};
    }
    ParseResult id = parseId(tokens[1]);
    if (!id.code.empty()) {
        return {"ERR " + id.code};
    }
    ParseResult score = parseScore(tokens[2]);
    if (!score.code.empty()) {
        return {"ERR " + score.code};
    }
    ParseResult frames = parseFrames(tokens[3]);
    if (!frames.code.empty()) {
        return {"ERR " + frames.code};
    }
    return {updateRecord(store, history, id.value, score.value, frames.value)};
}

static std::vector<std::string> handleDel(const std::vector<std::string> &tokens,
                                          Store &store, History &history) {
    if (tokens.size() != 2) {
        return {ERR_ARGS};
    }
    ParseResult id = parseId(tokens[1]);
    if (!id.code.empty()) {
        return {"ERR " + id.code};
    }
    return {deleteRecord(store, history, id.value)};
}

static std::vector<std::string> handleQuery(const std::vector<std::string> &tokens,
                                            Store &store) {
    if (tokens.size() != 4) {
        return {ERR_ARGS};
    }
    ParseResult sport = parseSport(tokens[1]);
    if (!sport.code.empty()) {
        return {"ERR " + sport.code};
    }
    ParseResult lo = parseScore(tokens[2]);
    if (!lo.code.empty()) {
        return {"ERR " + lo.code};
    }
    ParseResult hi = parseScore(tokens[3]);
    if (!hi.code.empty()) {
        return {"ERR " + hi.code};
    }
    if (lo.value > hi.value) {
        return {"ERR RANGE"};
    }
    return formatListing(scanRange(store, sportAt(sport.value), lo.value, hi.value));
}

static std::vector<std::string> handleRank(const std::vector<std::string> &tokens,
                                           Store &store) {
    if (tokens.size() < 2 || tokens.size() > 3) {
        return {ERR_ARGS};
    }
    int k = 0;
    if (!parseIntegerRaw(tokens[1], k)) {
        return {"ERR SYNTAX"};
    }
    if (k < 1 || k > MAX_RECORDS) {
        return {"ERR RANGE"};
    }
    bool filterSport = tokens.size() == 3;
    std::string sport = "";
    if (filterSport) {
        ParseResult parsed = parseSport(tokens[2]);
        if (!parsed.code.empty()) {
            return {"ERR " + parsed.code};
        }
        sport = sportAt(parsed.value);
    }
    return formatRanking(topK(store, k, sport, filterSport));
}

static std::vector<std::string> handleStats(const std::vector<std::string> &tokens,
                                            Store &store) {
    if (tokens.size() > 2) {
        return {ERR_ARGS};
    }
    std::vector<Record> records;
    if (tokens.size() == 2) {
        ParseResult sport = parseSport(tokens[1]);
        if (!sport.code.empty()) {
            return {"ERR " + sport.code};
        }
        records = store.bySport(sportAt(sport.value));
    } else {
        records = store.allRecords();
    }
    return {formatStats(summarize(records))};
}

static std::vector<std::string> handleDrill(const std::vector<std::string> &tokens,
                                            Store &store) {
    if (tokens.size() != 3) {
        return {ERR_ARGS};
    }
    ParseResult sport = parseSport(tokens[1]);
    if (!sport.code.empty()) {
        return {"ERR " + sport.code};
    }
    ParseResult budget = parseBudget(tokens[2]);
    if (!budget.code.empty()) {
        return {"ERR " + budget.code};
    }
    DrillPlan plan = planDrill(store.bySport(sportAt(sport.value)), budget.value);
    return {formatDrill(plan)};
}

static std::vector<std::string> handle(const std::vector<std::string> &tokens,
                                       Store &store, History &history) {
    std::string cmd = upperWord(tokens[0]);
    if (cmd == "ADD") {
        return handleAdd(tokens, store, history);
    }
    if (cmd == "UPDATE") {
        return handleUpdate(tokens, store, history);
    }
    if (cmd == "DEL") {
        return handleDel(tokens, store, history);
    }
    if (cmd == "UNDO") {
        if (tokens.size() != 1) {
            return {ERR_ARGS};
        }
        return {history.undo(store)};
    }
    if (cmd == "QUERY") {
        return handleQuery(tokens, store);
    }
    if (cmd == "RANK") {
        return handleRank(tokens, store);
    }
    if (cmd == "STATS") {
        return handleStats(tokens, store);
    }
    if (cmd == "DRILL") {
        return handleDrill(tokens, store);
    }
    return {"ERR UNKNOWN_CMD"};
}

int main() {
    std::ios::sync_with_stdio(false);
    Store store;
    History history;
    std::vector<std::string> out;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (upperWord(tokens[0]) == "QUIT") {
            break;
        }
        std::vector<std::string> rows = handle(tokens, store, history);
        for (std::size_t i = 0; i < rows.size(); i += 1) {
            out.push_back(rows[i]);
        }
    }
    for (std::size_t i = 0; i < out.size(); i += 1) {
        std::cout << out[i] << "\n";
    }
    return 0;
}
