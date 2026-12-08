#include "common.hpp"

#include <cctype>

using namespace std;
using namespace engine;

namespace {

Lines runFilter(OperationEngine &engine, const Pairs &pairs) {
    FilterQuery query = parseFilter(pairs);
    vector<Flow> matched = applyFilter(engine.registry.allFlows(), query);
    size_t shown = matched.size();
    if (query.hasLimit && static_cast<i64>(shown) > query.limit) {
        shown = static_cast<size_t>(query.limit);
    }
    Lines lines;
    for (size_t index = 0; index < shown; ++index) {
        lines.push_back(renderFlow(matched[index]));
    }
    ostringstream total;
    total << "TOTAL matched=" << matched.size() << " shown=" << shown;
    lines.push_back(total.str());
    return lines;
}

Lines runLeaderboard(OperationEngine &engine, const Pairs &pairs) {
    requireKeys(pairs, Lines{"k"});
    i64 limit = parseDecimal(pairs.at("k"), 1, 100);
    vector<Flow> ranked = leaderboard(engine.registry.allFlows(), limit);
    Lines lines;
    for (size_t index = 0; index < ranked.size(); ++index) {
        lines.push_back(renderRank(static_cast<int>(index + 1), ranked[index]));
    }
    ostringstream total;
    total << "TOTAL ranked=" << ranked.size();
    lines.push_back(total.str());
    return lines;
}

Lines handleLine(OperationEngine &engine, const string &line, bool &stop) {
    Lines tokens = splitTokens(line);
    stop = false;
    if (tokens.empty()) {
        return Lines{};
    }
    string name = tokens[0];
    for (char &ch : name) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    Lines arguments(tokens.begin() + 1, tokens.end());
    Pairs pairs = parsePairs(arguments);
    if (name == "EXIT" || name == "QUIT") {
        requireKeys(pairs, Lines{});
        stop = true;
        return Lines{};
    }
    if (name == "REGISTER") {
        return engine.registerFlow(pairs);
    }
    if (name == "UPDATE") {
        return engine.updateFlow(pairs);
    }
    if (name == "REMOVE") {
        return engine.removeFlow(pairs);
    }
    if (name == "ROLLBACK") {
        return engine.rollbackFlow(pairs);
    }
    if (name == "FILTER") {
        return runFilter(engine, pairs);
    }
    if (name == "LEADERBOARD") {
        return runLeaderboard(engine, pairs);
    }
    if (name == "REPORT") {
        requireKeys(pairs, Lines{});
        return Lines{renderReport(computeStats(engine.registry.allFlows()))};
    }
    throw LexError("UNKNOWN_CMD");
}

}  // namespace

int main() {
    ios::sync_with_stdio(false);
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        bool stop = false;
        Lines output;
        try {
            output = handleLine(engine, line, stop);
        } catch (const LexError &error) {
            cout << "ERR " << error.code << "\n";
            continue;
        }
        for (const string &text : output) {
            cout << text << "\n";
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
