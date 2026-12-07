#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const map<string, int> ARITY = {
    {"ADD", 7}, {"UPDATE", 5}, {"PROFILE", 6}, {"GEN", 3}, {"FILTER", 3},
    {"LOG", 5}, {"REPORT", 2}, {"LEADERBOARD", 2}, {"ROLLBACK", 2},
};

string upper_token(const string &text) {
    string upper;
    for (char ch : text) {
        upper.push_back(static_cast<char>(toupper(static_cast<unsigned char>(ch))));
    }
    return upper;
}

vector<string> dispatch(OperationEngine &engine, const string &verb,
                        const vector<string> &args) {
    if (verb == "ADD") {
        return engine.apply_add(args);
    }
    if (verb == "UPDATE") {
        return engine.apply_update(args);
    }
    if (verb == "PROFILE") {
        return engine.apply_profile(args);
    }
    if (verb == "GEN") {
        return engine.apply_gen(args);
    }
    if (verb == "FILTER") {
        return engine.apply_filter(args);
    }
    if (verb == "LOG") {
        return engine.apply_log(args);
    }
    if (verb == "REPORT") {
        return engine.apply_report(args);
    }
    if (verb == "LEADERBOARD") {
        return engine.apply_leaderboard(args);
    }
    if (verb == "ROLLBACK") {
        return engine.apply_rollback(args);
    }
    throw ProtocolError("UNKNOWN");
}

}  // namespace

int main() {
    ios::sync_with_stdio(false);
    Registry registry;
    Journal journal(registry);
    OperationEngine engine(registry, journal);
    string raw;
    while (getline(cin, raw)) {
        vector<string> tokens = lex_tokenize(raw);
        if (tokens.empty()) {
            continue;
        }
        string verb = upper_token(tokens[0]);
        if (verb == "EXIT" || verb == "QUIT") {
            break;
        }
        auto spec = ARITY.find(verb);
        if (spec == ARITY.end()) {
            cout << "ERR UNKNOWN" << "\n";
            continue;
        }
        if (static_cast<int>(tokens.size()) != spec->second) {
            cout << "ERR SYNTAX" << "\n";
            continue;
        }
        vector<string> args(tokens.begin() + 1, tokens.end());
        try {
            vector<string> lines = dispatch(engine, verb, args);
            for (const string &line : lines) {
                cout << line << "\n";
            }
        } catch (const ProtocolError &err) {
            cout << "ERR " << err.code << "\n";
        } catch (...) {
            cout << "ERR SYNTAX" << "\n";
        }
    }
    return 0;
}
