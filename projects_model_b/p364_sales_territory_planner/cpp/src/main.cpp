#include "common.hpp"
using namespace std;
using namespace engine;

static const vector<string> REGISTER_KEYS = {
    "id", "region", "segment", "product", "quota", "rep",
    "revenue", "customers", "share"};
static const vector<string> UPDATE_KEYS = {
    "id", "quota", "revenue", "customers", "share", "rep"};
static const vector<string> REMOVE_KEYS = {"id"};
static const vector<string> ROLLBACK_KEYS = {"n"};
static const vector<string> LEADERBOARD_KEYS = {
    "k", "region", "segment", "product", "min_score"};

static string buildLeaderboard(OperationEngine &engine, const PairTable &pairs) {
    const i64 limit = parseIntArg(pairs.get("k", "5"), 1, 100);
    LeaderboardFilter filter;
    if (pairs.has("region")) {
        filter.hasRegion = true;
        filter.region = normalizeCode(pairs.get("region", ""));
    }
    if (pairs.has("segment")) {
        filter.hasSegment = true;
        filter.segment = normalizeCode(pairs.get("segment", ""));
    }
    if (pairs.has("product")) {
        filter.hasProduct = true;
        filter.product = normalizeCode(pairs.get("product", ""));
    }
    if (pairs.has("min_score")) {
        filter.hasMinScore = true;
        filter.minScore = parseIntArg(pairs.get("min_score", ""), 0, 10000);
    }
    const vector<Territory> rows = rankEntities(engine.registry(), filter, limit);
    if (rows.empty()) throw ProtocolError("EMPTY");
    return renderLeaderboard(rows);
}

static bool route(OperationEngine &engine, const vector<string> &tokens,
                  string &response) {
    string verb = tokens[0];
    for (char &ch : verb) ch = static_cast<char>(toupper(ch));
    if (verb == "EXIT" || verb == "QUIT") {
        if (tokens.size() != 1) throw ProtocolError("SYNTAX");
        return false;
    }
    if (verb == "REGISTER") {
        response = engine.registerTerritory(parsePairs(
            vector<string>(tokens.begin() + 1, tokens.end()), REGISTER_KEYS));
    } else if (verb == "UPDATE") {
        response = engine.updateTerritory(parsePairs(
            vector<string>(tokens.begin() + 1, tokens.end()), UPDATE_KEYS));
    } else if (verb == "REMOVE") {
        response = engine.removeTerritory(parsePairs(
            vector<string>(tokens.begin() + 1, tokens.end()), REMOVE_KEYS));
    } else if (verb == "ROLLBACK") {
        response = engine.rollback(parsePairs(
            vector<string>(tokens.begin() + 1, tokens.end()), ROLLBACK_KEYS));
    } else if (verb == "LEADERBOARD") {
        response = buildLeaderboard(engine, parsePairs(
            vector<string>(tokens.begin() + 1, tokens.end()), LEADERBOARD_KEYS));
    } else if (verb == "REPORT") {
        if (tokens.size() != 1) throw ProtocolError("SYNTAX");
        response = formatReport(computeReport(engine.registry().entities(),
                                               engine.historyDepth()));
    } else {
        throw ProtocolError("SYNTAX");
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        const vector<string> tokens = tokenizeLine(line);
        if (tokens.empty()) continue;
        try {
            string response;
            if (!route(engine, tokens, response)) break;
            cout << response << '\n';
        } catch (const ProtocolError &error) {
            cout << "ERR " << error.code << '\n';
        }
    }
    return 0;
}
