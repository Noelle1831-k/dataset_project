#include "common.hpp"

using namespace std;
using namespace engine;

static vector<string> handleFilter(OperationEngine &engine, const Pairs &pairs) {
    FilterSpec spec = parseFilter(pairs);
    vector<Item> chosen = selectItems(engine.registry(), spec, engine.clock());
    return renderFilter(chosen, engine.clock());
}

static vector<string> handleLeaderboard(OperationEngine &engine, const Pairs &pairs) {
    pair<i64, string> request = parseLeaderboard(pairs);
    return buildLeaderboard(engine.registry(), request.first, request.second);
}

static vector<string> handleReport(OperationEngine &engine, const Pairs &pairs) {
    if (!pairs.data.empty()) throw ProtocolError{Code::Syntax};
    Summary summary;
    if (!evaluateMetrics(registrySnapshot(engine.registry()), engine.clock(), summary)) {
        throw ProtocolError{Code::Empty};
    }
    return {renderReport(summary)};
}

static vector<string> handleInspect(OperationEngine &engine, const Pairs &pairs) {
    pairs.require({"id"});
    pairs.rejectOthers({"id"});
    string id = decodeId(pairs.value("id"));
    const Item *item = registryFind(engine.registry(), id);
    if (item == nullptr) throw ProtocolError{Code::NotFound};
    return {"OK INSPECT " + describeItem(*item, engine.clock()) +
            " total=" + to_string(itemTotal(*item))};
}

static vector<string> dispatch(OperationEngine &engine, const string &word, const Pairs &pairs) {
    if (word == "REGISTER" || word == "UPDATE" || word == "REMOVE" ||
        word == "TICK" || word == "ROLLBACK") {
        return runOperation(engine, word, pairs);
    }
    if (word == "FILTER") return handleFilter(engine, pairs);
    if (word == "LEADERBOARD") return handleLeaderboard(engine, pairs);
    if (word == "REPORT") return handleReport(engine, pairs);
    if (word == "INSPECT") return handleInspect(engine, pairs);
    throw ProtocolError{Code::UnknownCmd};
}

static string upperWord(const string &raw) {
    string word = raw;
    for (char &ch : word) {
        if (ch >= 'a' && ch <= 'z') ch = static_cast<char>(ch - 'a' + 'A');
    }
    return word;
}

static bool knownWord(const string &word) {
    static const vector<string> names = {
        "REGISTER", "UPDATE", "REMOVE", "TICK", "ROLLBACK",
        "FILTER", "LEADERBOARD", "REPORT", "INSPECT"
    };
    for (const string &name : names) {
        if (name == word) return true;
    }
    return false;
}

int main() {
    ios::sync_with_stdio(true);
    OperationEngine engine;
    string line;
    vector<string> tokens;
    while (getline(cin, line)) {
        if (!tokenizeLine(line, tokens)) continue;
        string word = upperWord(tokens[0]);
        if (word == "EXIT" || word == "QUIT") break;
        if (!knownWord(word)) {
            cout << "ERR UNKNOWN_CMD\n";
            continue;
        }
        try {
            vector<string> rest(tokens.begin() + 1, tokens.end());
            Pairs pairs = parsePairs(rest);
            vector<string> rendered = dispatch(engine, word, pairs);
            for (const string &entry : rendered) cout << entry << '\n';
        } catch (const ProtocolError &failure) {
            cout << "ERR " << codeName(failure.code) << '\n';
        } catch (...) {
            cout << "ERR INTERNAL\n";
        }
    }
    cout.flush();
    return 0;
}
