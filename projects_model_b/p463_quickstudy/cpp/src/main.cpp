#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const vector<string> ADD_KEYS = {"id", "title", "category",
                                 "pages", "rating", "minutes"};
const vector<string> UPDATE_KEYS = {"id", "title", "category",
                                    "pages", "rating", "minutes"};
const vector<string> FILTER_KEYS = {"category", "term", "min_rating",
                                    "max_rating", "min_minutes",
                                    "max_minutes"};
const vector<string> ID_KEY = {"id"};
const vector<string> RANK_KEYS = {"k", "category"};
const vector<string> REPORT_KEYS = {"category"};

struct Span {
    const char *key;
    i64 low;
    i64 high;
};

const Span SPANS[] = {
    {"min_rating", RATING_MIN, RATING_MAX},
    {"max_rating", RATING_MIN, RATING_MAX},
    {"min_minutes", MINUTES_MIN, MINUTES_MAX},
    {"max_minutes", MINUTES_MIN, MINUTES_MAX},
};

vector<string> errorLine(Status status) {
    return {"ERR " + string(statusText(status))};
}

string upperText(const string &text) {
    string out = text;
    for (char &ch : out) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return out;
}

bool readOptional(const map<string, string> &pairs, const string &key,
                  i64 low, i64 high, bool &present, i64 &value) {
    present = false;
    auto it = pairs.find(key);
    if (it == pairs.end()) {
        return true;
    }
    i64 parsed = 0;
    if (!parseUint(it->second, parsed)) {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    present = true;
    value = parsed;
    return true;
}

vector<string> handleAdd(OperationEngine &engine,
                         const map<string, string> &pairs) {
    if (unknownKeys(pairs, ADD_KEYS)) {
        return errorLine(Status::BadArg);
    }
    for (const string &key : ADD_KEYS) {
        if (pairs.find(key) == pairs.end()) {
            return errorLine(Status::BadArg);
        }
    }
    if (!validId(pairs.at("id")) ||
        !validWord(pairs.at("title"), TITLE_MAX, true) ||
        !validWord(pairs.at("category"), CATEGORY_MAX, false)) {
        return errorLine(Status::BadArg);
    }
    i64 pages = 0;
    i64 rating = 0;
    i64 minutes = 0;
    if (!decodeUint(pairs, "pages", PAGES_MIN, PAGES_MAX, pages) ||
        !decodeUint(pairs, "rating", RATING_MIN, RATING_MAX, rating) ||
        !decodeUint(pairs, "minutes", MINUTES_MIN, MINUTES_MAX, minutes)) {
        return errorLine(Status::BadArg);
    }
    Summary summary;
    summary.sid = pairs.at("id");
    summary.title = pairs.at("title");
    summary.category = pairs.at("category");
    summary.pages = pages;
    summary.rating = rating;
    summary.minutes = minutes;
    Status code = applyAdd(engine, summary);
    if (code != Status::Ok) {
        return errorLine(code);
    }
    return {"OK added id=" + summary.sid};
}

vector<string> handleUpdate(OperationEngine &engine,
                            const map<string, string> &pairs) {
    if (unknownKeys(pairs, UPDATE_KEYS) ||
        pairs.find("id") == pairs.end()) {
        return errorLine(Status::BadArg);
    }
    if (!validId(pairs.at("id"))) {
        return errorLine(Status::BadArg);
    }
    Patch patch;
    auto it = pairs.find("title");
    if (it != pairs.end()) {
        if (!validWord(it->second, TITLE_MAX, true)) {
            return errorLine(Status::BadArg);
        }
        patch.has_title = true;
        patch.title = it->second;
    }
    it = pairs.find("category");
    if (it != pairs.end()) {
        if (!validWord(it->second, CATEGORY_MAX, false)) {
            return errorLine(Status::BadArg);
        }
        patch.has_category = true;
        patch.category = it->second;
    }
    i64 parsed = 0;
    if (pairs.count("pages") != 0) {
        if (!decodeUint(pairs, "pages", PAGES_MIN, PAGES_MAX, parsed)) {
            return errorLine(Status::BadArg);
        }
        patch.has_pages = true;
        patch.pages = parsed;
    }
    if (pairs.count("rating") != 0) {
        if (!decodeUint(pairs, "rating", RATING_MIN, RATING_MAX, parsed)) {
            return errorLine(Status::BadArg);
        }
        patch.has_rating = true;
        patch.rating = parsed;
    }
    if (pairs.count("minutes") != 0) {
        if (!decodeUint(pairs, "minutes", MINUTES_MIN, MINUTES_MAX, parsed)) {
            return errorLine(Status::BadArg);
        }
        patch.has_minutes = true;
        patch.minutes = parsed;
    }
    if (!patch.has_title && !patch.has_category && !patch.has_pages &&
        !patch.has_rating && !patch.has_minutes) {
        return errorLine(Status::BadArg);
    }
    Status code = applyUpdate(engine, pairs.at("id"), patch);
    if (code != Status::Ok) {
        return errorLine(code);
    }
    return {"OK updated id=" + pairs.at("id")};
}

vector<string> handleRemove(OperationEngine &engine,
                            const map<string, string> &pairs) {
    if (unknownKeys(pairs, ID_KEY) ||
        pairs.find("id") == pairs.end()) {
        return errorLine(Status::BadArg);
    }
    if (!validId(pairs.at("id"))) {
        return errorLine(Status::BadArg);
    }
    Status code = applyRemove(engine, pairs.at("id"));
    if (code != Status::Ok) {
        return errorLine(code);
    }
    return {"OK removed id=" + pairs.at("id")};
}

vector<string> handleRollback(OperationEngine &engine,
                              const map<string, string> &pairs) {
    if (!pairs.empty()) {
        return errorLine(Status::BadArg);
    }
    RollbackResult result = applyRollback(engine);
    if (result.status != Status::Ok) {
        return errorLine(result.status);
    }
    return {"OK rollback id=" + result.sid + " op=" + result.op};
}

vector<string> handleFilter(OperationEngine &engine,
                            const map<string, string> &pairs) {
    if (unknownKeys(pairs, FILTER_KEYS)) {
        return errorLine(Status::BadArg);
    }
    Criteria criteria;
    auto it = pairs.find("category");
    if (it != pairs.end()) {
        if (!validWord(it->second, CATEGORY_MAX, false)) {
            return errorLine(Status::BadArg);
        }
        criteria.has_category = true;
        criteria.category = it->second;
    }
    it = pairs.find("term");
    if (it != pairs.end()) {
        if (!validWord(it->second, 24, false)) {
            return errorLine(Status::BadArg);
        }
        criteria.has_term = true;
        criteria.term = it->second;
    }
    for (const Span &span : SPANS) {
        bool present = false;
        i64 value = 0;
        if (!readOptional(pairs, span.key, span.low, span.high,
                          present, value)) {
            return errorLine(Status::BadArg);
        }
        if (!present) {
            continue;
        }
        string key = span.key;
        if (key == "min_rating") {
            criteria.has_min_rating = true;
            criteria.min_rating = value;
        } else if (key == "max_rating") {
            criteria.has_max_rating = true;
            criteria.max_rating = value;
        } else if (key == "min_minutes") {
            criteria.has_min_minutes = true;
            criteria.min_minutes = value;
        } else {
            criteria.has_max_minutes = true;
            criteria.max_minutes = value;
        }
    }
    if (criteria.has_min_rating && criteria.has_max_rating &&
        criteria.min_rating > criteria.max_rating) {
        return errorLine(Status::BadArg);
    }
    if (criteria.has_min_minutes && criteria.has_max_minutes &&
        criteria.min_minutes > criteria.max_minutes) {
        return errorLine(Status::BadArg);
    }
    vector<Summary> rows = filterRecords(engine.registry.records(), criteria);
    vector<string> lines;
    for (const Summary &record : rows) {
        lines.push_back(formatRow(record));
    }
    lines.push_back("COUNT " + to_string(rows.size()));
    return lines;
}

vector<string> handleLeaderboard(OperationEngine &engine,
                                 const map<string, string> &pairs) {
    if (unknownKeys(pairs, RANK_KEYS) ||
        pairs.find("k") == pairs.end()) {
        return errorLine(Status::BadArg);
    }
    i64 limit = 0;
    if (!decodeUint(pairs, "k", 1, 100, limit)) {
        return errorLine(Status::BadArg);
    }
    vector<Summary> records = engine.registry.records();
    auto it = pairs.find("category");
    if (it != pairs.end()) {
        if (!validWord(it->second, CATEGORY_MAX, false)) {
            return errorLine(Status::BadArg);
        }
        Criteria criteria;
        criteria.has_category = true;
        criteria.category = it->second;
        records = filterRecords(records, criteria);
    }
    vector<Summary> top = leaderboard(records, static_cast<size_t>(limit));
    vector<string> lines;
    size_t position = 0;
    for (const Summary &record : top) {
        ++position;
        lines.push_back(formatRank(position, record));
    }
    lines.push_back("COUNT " + to_string(top.size()));
    return lines;
}

vector<string> handleReport(OperationEngine &engine,
                            const map<string, string> &pairs) {
    if (unknownKeys(pairs, REPORT_KEYS)) {
        return errorLine(Status::BadArg);
    }
    vector<Summary> records = engine.registry.records();
    auto it = pairs.find("category");
    if (it != pairs.end()) {
        if (!validWord(it->second, CATEGORY_MAX, false)) {
            return errorLine(Status::BadArg);
        }
        Criteria criteria;
        criteria.has_category = true;
        criteria.category = it->second;
        records = filterRecords(records, criteria);
    }
    return {formatReport(computeReport(records))};
}

bool dispatch(OperationEngine &engine, const string &line,
              vector<string> &out) {
    vector<string> words = splitWords(line);
    if (words.empty()) {
        return false;
    }
    string command = upperText(words[0]);
    if (command == "EXIT" || command == "QUIT") {
        return true;
    }
    vector<string> args(words.begin() + 1, words.end());
    map<string, string> pairs;
    if (!parsePairs(args, pairs)) {
        out = errorLine(Status::Syntax);
        return false;
    }
    if (command == "ADD") {
        out = handleAdd(engine, pairs);
    } else if (command == "UPDATE") {
        out = handleUpdate(engine, pairs);
    } else if (command == "REMOVE") {
        out = handleRemove(engine, pairs);
    } else if (command == "ROLLBACK") {
        out = handleRollback(engine, pairs);
    } else if (command == "FILTER") {
        out = handleFilter(engine, pairs);
    } else if (command == "LEADERBOARD") {
        out = handleLeaderboard(engine, pairs);
    } else if (command == "REPORT") {
        out = handleReport(engine, pairs);
    } else {
        out = errorLine(Status::BadCmd);
    }
    return false;
}

}  // namespace

int main(void) {
    OperationEngine engine;
    string raw;
    while (getline(cin, raw)) {
        vector<string> lines;
        bool stop = dispatch(engine, raw, lines);
        for (const string &line : lines) {
            cout << line << "\n";
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
