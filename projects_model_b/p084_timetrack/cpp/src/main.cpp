#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

vector<string> handleQuery(const vector<string> &tokens, const Registry &registry) {
    set<string> allowed = {"category", "min", "max", "sort", "order", "limit"};
    auto options = parseOptions(vector<string>(tokens.begin() + 1, tokens.end()), allowed);
    bool hasCategory = options.find("category") != options.end();
    string category;
    if (hasCategory) {
        category = decodeCategory(options.at("category"));
    }
    string lowText = options.find("min") == options.end() ? "0" : options.at("min");
    string highText = options.find("max") == options.end()
        ? to_string(MAX_PERIOD) : options.at("max");
    i64 low = decodeInt(lowText, 0, MAX_PERIOD);
    i64 high = decodeInt(highText, 0, MAX_PERIOD);
    if (low > high) {
        return {statusLine(Status::Range)};
    }
    string field = options.find("sort") == options.end() ? "id" : options.at("sort");
    if (field != "id" && field != "minutes" && field != "category") {
        return {statusLine(Status::BadArg)};
    }
    string order = options.find("order") == options.end() ? "asc" : options.at("order");
    if (order != "asc" && order != "desc") {
        return {statusLine(Status::BadArg)};
    }
    string limitText = options.find("limit") == options.end()
        ? to_string(MAX_LIMIT) : options.at("limit");
    size_t limit = static_cast<size_t>(decodeInt(limitText, 0, MAX_LIMIT));
    const string *categoryPtr = hasCategory ? &category : nullptr;
    QueryResult result = runQuery(registry.entries(), categoryPtr, low, high,
                                  field, order, limit);
    return renderQuery(result.matched, result.rows);
}

vector<string> handleReport(const vector<string> &tokens, const Registry &registry) {
    if (tokens.size() > 2) {
        return {statusLine(Status::Syntax)};
    }
    bool hasCategory = tokens.size() == 2;
    string category;
    if (hasCategory) {
        set<string> allowed = {"category"};
        auto options = parseOptions(vector<string>(tokens.begin() + 1, tokens.end()), allowed);
        category = decodeCategory(options.at("category"));
    }
    vector<Activity> entries = registry.entries();
    if (hasCategory) {
        vector<Activity> filtered;
        for (const Activity &activity : entries) {
            if (activity.category == category) {
                filtered.push_back(activity);
            }
        }
        entries = filtered;
    }
    return {renderReport(computeReport(entries))};
}

vector<string> route(const vector<string> &tokens, OperationEngine &engine,
                     Registry &registry, bool &stop) {
    const string &command = tokens.front();
    stop = false;
    if (command == "EXIT" || command == "QUIT") {
        if (tokens.size() != 1) {
            return {statusLine(Status::Syntax)};
        }
        stop = true;
        return {};
    }
    try {
        if (command == "ADD") {
            requireArity(tokens, 4);
            string ident = decodeIdent(tokens[1]);
            string category = decodeCategory(tokens[2]);
            i64 minutes = decodeInt(tokens[3], MIN_MINUTES, MAX_MINUTES);
            return engine.add(ident, category, minutes);
        }
        if (command == "UPDATE") {
            requireArity(tokens, 3);
            string ident = decodeIdent(tokens[1]);
            i64 minutes = decodeInt(tokens[2], MIN_MINUTES, MAX_MINUTES);
            return engine.update(ident, minutes);
        }
        if (command == "REMOVE") {
            requireArity(tokens, 2);
            return engine.remove(decodeIdent(tokens[1]));
        }
        if (command == "QUERY") {
            return handleQuery(tokens, registry);
        }
        if (command == "REPORT") {
            return handleReport(tokens, registry);
        }
        if (command == "LEADERBOARD") {
            requireArity(tokens, 2);
            size_t limit = static_cast<size_t>(decodeInt(tokens[1], 1, MAX_ROLLBACK));
            return renderBoard(rankCategories(registry.entries(), limit));
        }
        if (command == "ROLLBACK") {
            requireArity(tokens, 2);
            size_t steps = static_cast<size_t>(decodeInt(tokens[1], 0, MAX_ROLLBACK));
            return engine.rollback(steps);
        }
        return {statusLine(Status::Unknown)};
    } catch (const LexError &error) {
        return {statusLine(error.status())};
    }
}

}  // namespace

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Registry registry;
    Journal journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = splitTokens(line);
        if (tokens.empty()) {
            continue;
        }
        bool stop = false;
        vector<string> lines = route(tokens, engine, registry, stop);
        for (const string &output : lines) {
            cout << output << '\n';
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
