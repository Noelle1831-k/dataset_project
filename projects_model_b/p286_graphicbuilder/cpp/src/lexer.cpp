#include "common.hpp"
#include <cerrno>
#include <climits>
using namespace std;
using namespace engine;

vector<string> engine::tokenize(const string& line) {
    istringstream input(line);
    vector<string> tokens;
    string token;
    while (input >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool engine::parseIntStrict(const string& token, i64& value) {
    if (token.empty()) return false;
    errno = 0;
    char* end = nullptr;
    long long parsed = strtoll(token.c_str(), &end, 10);
    if (errno == ERANGE || end == token.c_str() || *end != '\0') return false;
    value = static_cast<i64>(parsed);
    return true;
}

Decoded engine::decodeLine(const string& line) {
    static const map<string, pair<int, int>> arity = {
        {"DEFINE", {5, 5}}, {"UPDATE", {3, 3}}, {"REMOVE", {1, 1}},
        {"ROLLBACK", {0, 1}}, {"FILTER", {1, 2}}, {"LEADERBOARD", {1, 1}},
        {"REPORT", {0, 0}}, {"INSPECT", {1, 1}}, {"EXIT", {0, 0}},
        {"QUIT", {0, 0}},
    };
    Decoded decoded;
    decoded.args = tokenize(line);
    if (decoded.args.empty()) return decoded;
    decoded.name = decoded.args.front();
    decoded.args.erase(decoded.args.begin());
    auto found = arity.find(decoded.name);
    if (found != arity.end()) {
        int count = static_cast<int>(decoded.args.size());
        if (count < found->second.first || count > found->second.second) {
            decoded.ok = false;
        }
    }
    return decoded;
}
